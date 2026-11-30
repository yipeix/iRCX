#pragma once

#include <algorithm>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <tuple>
#include <vector>

#include "LayoutData.hh"
#include "RCTable.hh"
#include "TopoPool.hh"

namespace study {

struct PatchTopology {
  ircx::TopoPool topology;
  // Capacitance geometry index -> original electrical edge index.
  std::vector<ircx::Size> owners;
  std::int64_t added_area_dbu2{0};
  ircx::Size changed_layers{0};
  ircx::Size patches{0};
};

inline PatchTopology patchTopology(const ircx::LayoutData& layout, const ircx::TopoPool& original) {
  using namespace ircx;
  PatchTopology out;
  out.topology.reserve(layout.net_vec.size(), original.get_node_pool().size(),
                       original.get_edge_pool().size());
  out.owners.reserve(original.get_edge_pool().size());
  for (Size net = 0; net < layout.net_vec.size(); ++net) {
    const auto edges = original.get_net_edges(net);
    const auto nodes = original.get_net_nodes(net);
    const auto offset = original.get_net_edge_range(net).first;
    std::map<Size, std::vector<GtlRectI>> patches;
    for (const auto& p : layout.net_vec[net].patches) {
      if (geom::deltaX(p.rect) <= 0 || geom::deltaY(p.rect) <= 0)
        throw std::runtime_error("nonpositive RECT metal");
      patches[p.layer_id].push_back(p.rect);
      ++out.patches;
    }
    std::map<Size, std::vector<GtlRectI>> replacements;
    for (const auto& [layer, rects] : patches) {
      GtlPolySetI metal;
      std::int64_t horizontal = 0, vertical = 0;
      for (const auto& e : edges)
        if (!e.is_via() && e.get_layer_id() == layer) {
          metal.insert(e.get_shape());
          (e.is_horz() ? horizontal : vertical) += std::int64_t(e.get_width()) * e.get_length();
        }
      const auto before = gtl::area(metal);
      for (const auto& r : rects) metal.insert(r);
      const auto after = gtl::area(metal);
      if (after == before) continue;  // Preserve baseline segmentation for covered patches.
      out.added_area_dbu2 += after - before;
      ++out.changed_layers;
      bool horizontal_slice = horizontal >= vertical;
      if (horizontal + vertical == 0)
        horizontal_slice = layout.routing_layers.at(layer).is_prefer_horz();
      auto& pieces = replacements[layer];
      metal.get_rectangles(pieces, horizontal_slice ? gtl::HORIZONTAL : gtl::VERTICAL);
      std::sort(pieces.begin(), pieces.end(), [](const auto& a, const auto& b) {
        return std::make_tuple(geom::minX(a), geom::minY(a), geom::maxX(a), geom::maxY(a)) <
               std::make_tuple(geom::minX(b), geom::minY(b), geom::maxX(b), geom::maxY(b));
      });
    }
    std::vector<TopoEdge> result;
    // Choose a valid original wire edge. Its endpoints retain the electrical graph;
    // the assignment does not claim sub-edge nodal capacitance accuracy.
    auto append_piece = [&](Size layer, const GtlRectI& r) {
      Size owner = kMaxSize;
      using Score = std::tuple<bool, std::int64_t, std::int64_t>;
      Score best{false, -1, std::numeric_limits<std::int64_t>::min()};
      for (Size i = 0; i < edges.size(); ++i) {
        const auto& e = edges[i];
        if (e.is_via() || e.get_u() == kMaxSize || e.get_v() == kMaxSize) continue;
        const auto& q = e.get_shape();
        const std::int64_t overlap_x = std::max(
            0, std::min(geom::maxX(r), geom::maxX(q)) - std::max(geom::minX(r), geom::minX(q)));
        const std::int64_t overlap_y = std::max(
            0, std::min(geom::maxY(r), geom::maxY(q)) - std::max(geom::minY(r), geom::minY(q)));
        const std::int64_t dx =
            std::max({std::int64_t(0), std::int64_t(geom::minX(r)) - geom::maxX(q),
                      std::int64_t(geom::minX(q)) - geom::maxX(r)});
        const std::int64_t dy =
            std::max({std::int64_t(0), std::int64_t(geom::minY(r)) - geom::maxY(q),
                      std::int64_t(geom::minY(q)) - geom::maxY(r)});
        const Score score{e.get_layer_id() == layer, overlap_x * overlap_y, -dx - dy};
        if (owner == kMaxSize || score > best) {
          owner = i;
          best = score;
        }
      }
      if (owner == kMaxSize)
        throw std::runtime_error("RECT metal has no electrical wire owner on net " +
                                 std::to_string(net));
      TopoEdge e(net);
      e.set_layer_id(layer);
      e.set_shape(r);
      e.set_u(edges[owner].get_u());
      e.set_v(edges[owner].get_v());
      result.push_back(e);
      out.owners.push_back(offset + owner);
    };
    for (Size i = 0; i < edges.size(); ++i) {
      const auto& e = edges[i];
      if (!e.is_via() && replacements.count(e.get_layer_id())) continue;
      result.push_back(e);
      out.owners.push_back(offset + i);
    }
    for (const auto& [layer, pieces] : replacements)
      for (const auto& r : pieces) append_piece(layer, r);
    out.topology.addNet(std::vector<TopoNode>(nodes.begin(), nodes.end()), std::move(result));
  }
  out.topology.addSpecialEdges(original.get_special_edge_pool());
  return out;
}

inline void transferPatchCapacitance(const ircx::RCTable& source,
                                     const ircx::TopoPool& cap_topology,
                                     const std::vector<ircx::Size>& owners,
                                     const ircx::TopoPool& original, ircx::RCTable& destination) {
  using namespace ircx;
  if (owners.size() != cap_topology.get_edge_pool().size() ||
      source.get_corner_num() != destination.get_corner_num() ||
      source.get_net_num() != destination.get_net_num())
    throw std::runtime_error("capacitance ownership dimensions mismatch");
  for (Size i = 0; i < owners.size(); ++i) {
    if (owners[i] >= original.get_edge_pool().size())
      throw std::runtime_error("invalid capacitance owner");
    const auto& e = cap_topology.get_edge(i);
    const auto& o = original.get_edge(owners[i]);
    if (e.get_net_id() != o.get_net_id())
      throw std::runtime_error("capacitance owner on different net");
    for (Size c = 0; c < source.get_corner_num(); ++c)
      destination.get_corner_net_gcap_pool({c, o.get_net_id()})[o.get_id()] +=
          source.get_corner_net_gcap_pool({c, e.get_net_id()})[e.get_id()];
  }
  // Geometry pairs have already been reconciled in source. Sum distinct pieces;
  // re-running reciprocal assembly after owner mapping would lose capacitance.
  for (const auto& [pair, values] : source.get_merged_ccap())
    for (Size c = 0; c < values.size(); ++c)
      destination.addMergedCcap(owners.at(pair.first), owners.at(pair.second), c, values[c]);
}
}  // namespace study
