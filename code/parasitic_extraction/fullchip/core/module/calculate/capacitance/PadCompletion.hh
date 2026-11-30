#pragma once
#include <algorithm>
#include <array>
#include <fstream>
#include <limits>

#include "LayoutData.hh"
#include "TopoPool.hh"
namespace study {
struct PadStats {
  long long edges = 0, added_dbu = 0, added_area_dbu2 = 0, same_net_cross_area_dbu2 = 0;
};
inline long long unionArea(const std::vector<ircx::GtlRectI>& boxes) {
  using namespace ircx;
  std::vector<int> xs;
  for (const auto& r : boxes) {
    xs.push_back(geom::minX(r));
    xs.push_back(geom::maxX(r));
  }
  std::sort(xs.begin(), xs.end());
  xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
  long long out = 0;
  for (std::size_t i = 1; i < xs.size(); ++i) {
    std::vector<std::pair<int, int>> ys;
    for (const auto& r : boxes)
      if (geom::minX(r) < xs[i] && geom::maxX(r) > xs[i - 1])
        ys.emplace_back(geom::minY(r), geom::maxY(r));
    std::sort(ys.begin(), ys.end());
    long long length = 0;
    int end = std::numeric_limits<int>::min();
    for (auto [a, b] : ys) {
      if (b > end) {
        length += b - std::max(a, end);
        end = b;
      }
    }
    out += static_cast<long long>(xs[i] - xs[i - 1]) * length;
  }
  return out;
}
inline PadStats completePads(const ircx::LayoutData& layout, ircx::TopoPool& pool,
                             bool avoid_connected_cross = false) {
  using namespace ircx;
  PadStats stats;
  for (Size net = 0; net < layout.net_vec.size(); ++net) {
    auto edges = pool.get_net_edges(net);
    std::vector<GtlRectI> original, candidates;
    for (const auto& e : edges) {
      original.push_back(e.get_shape());
      candidates.push_back(e.get_shape());
    }
    const auto& wires = layout.net_vec[net];
    std::map<Size, std::vector<GtlRectI>> all_metal;
    for (const auto& s : wires.segments) all_metal[s.layer_id].push_back(s.rect);
    for (const auto& patch : wires.patches) all_metal[patch.layer_id].push_back(patch.rect);
    for (const auto& v : wires.vias) {
      if (v.layer_rect_btm.first != kMaxSize)
        all_metal[v.layer_rect_btm.first].push_back(v.layer_rect_btm.second);
      if (v.layer_rect_top.first != kMaxSize)
        all_metal[v.layer_rect_top.first].push_back(v.layer_rect_top.second);
    }
    for (const auto& pin : wires.pins)
      for (const auto& lr : pin.layer_id_rects)
        if (layout.routing_layers.count(lr.first)) all_metal[lr.first].push_back(lr.second);

    auto extent = [](const GtlRectI& r, bool h) {
      return std::array<int, 4>{
          h ? geom::minX(r) : geom::minY(r), h ? geom::maxX(r) : geom::maxY(r),
          h ? geom::minY(r) : geom::minX(r), h ? geom::maxY(r) : geom::maxX(r)};
    };
    auto rect = [](int a, int b, int x, int y, bool h) {
      return h ? geom::makeRect<GtlRectI>(a, x, b, y) : geom::makeRect<GtlRectI>(x, a, y, b);
    };
    for (std::size_t i = 0; i < edges.size(); ++i) {
      const auto& e = edges[i];
      if (e.is_via()) continue;
      bool h = e.is_horz();
      auto [a, b, x, y] = extent(original[i], h);
      bool changed;
      do {
        changed = false;
        for (const auto& v : wires.vias)
          for (const auto& lr : {v.layer_rect_btm, v.layer_rect_top}) {
            if (lr.first != e.get_layer_id()) continue;
            auto [c, d, u, vv] = extent(lr.second, h);
            if (u != x || vv != y || d < a || c > b) continue;
            const auto na = std::min(a, c), nb = std::max(b, d);
            changed |= na != a || nb != b;
            a = na;
            b = nb;
          }
      } while (changed);
      candidates[i] = rect(a, b, x, y, h);
    }
    // Check every proposed extension against the complete candidate set. Using a
    // superset of the eventually retained shapes makes rejection conservative.
    for (std::size_t i = 0; i < edges.size(); ++i) {
      auto& e = edges[i];
      if (e.is_via()) continue;
      bool h = e.is_horz();
      auto [a, b, x, y] = extent(candidates[i], h);
      auto [oa, ob, ox, oy] = extent(original[i], h);
      for (std::size_t j = 0; j < edges.size(); ++j) {
        if (i == j || edges[j].is_via() || edges[j].get_layer_id() != e.get_layer_id()) continue;
        auto [c, d, u, v] = extent(candidates[j], h);
        if (std::max(x, u) >= std::min(y, v)) continue;
        if (edges[j].is_horz() == h && x == u && y == v) continue;
        if (std::max(a, c) < std::min(oa, d)) a = std::min(oa, std::max(a, d));
        if (std::max(ob, c) < std::min(b, d)) b = std::max(ob, std::min(b, c));
      }
      if (avoid_connected_cross)
        for (const auto& [other, metal] : all_metal)
          if (other != e.get_layer_id())
            for (const auto& q : metal) {
              auto [c, d, u, v] = extent(q, h);
              if (std::max(x, u) >= std::min(y, v)) continue;
              if (std::max(a, c) < std::min(oa, d)) a = std::min(oa, std::max(a, d));
              if (std::max(ob, c) < std::min(b, d)) b = std::max(ob, std::min(b, c));
            }
      if (a == oa && b == ob) continue;
      ++stats.edges;
      stats.added_dbu += (oa - a) + (b - ob);
      e.set_shape(rect(a, b, x, y, h));
    }
    // Count physical union changes, never raw per-edge extension areas.
    std::map<Size, std::vector<GtlRectI>> old_by_layer, new_by_layer;
    for (std::size_t i = 0; i < edges.size(); ++i)
      if (!edges[i].is_via()) {
        old_by_layer[edges[i].get_layer_id()].push_back(original[i]);
        new_by_layer[edges[i].get_layer_id()].push_back(edges[i].get_shape());
      }
    for (const auto& [layer, new_boxes] : new_by_layer) {
      const auto& old_boxes = old_by_layer.at(layer);
      stats.added_area_dbu2 += unionArea(new_boxes) - unionArea(old_boxes);
      auto projected = [&](const auto& boxes) {
        std::vector<GtlRectI> hits;
        for (const auto& [other, metal] : all_metal)
          if (other != layer)
            for (const auto& q : metal)
              for (const auto& r : boxes) {
                int ax = std::max(geom::minX(r), geom::minX(q)),
                    bx = std::min(geom::maxX(r), geom::maxX(q)),
                    ay = std::max(geom::minY(r), geom::minY(q)),
                    by = std::min(geom::maxY(r), geom::maxY(q));
                if (ax < bx && ay < by) hits.push_back(geom::makeRect<GtlRectI>(ax, ay, bx, by));
              }
        return unionArea(hits);
      };
      stats.same_net_cross_area_dbu2 += projected(new_boxes) - projected(old_boxes);
    }
  }
  return stats;
}
}  // namespace study
