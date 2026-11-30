// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu
/**
 * @file Environment.cc
 * @brief iRCX module implementation detail.
 */
#include "Environment.hh"


#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <vector>
#include "SearchTracks.hh"
#include "ExactCrossCoverage.hh"
#include "CrossConductorIndex.hh"
#include "PixelConductorIndex.hh"
#include "CrossingCoupling.hh"

#include "IntervalEngine.hh"
#include "IntervalUtils.hh"
#include "LayoutData.hh"
#include "NetEnvironment.hh"
#include "ParallelUtils.hh"
#include "TopoPool.hh"
#include "log/Log.hh"

namespace ircx {

namespace {

struct Axis
{
  Dbu origin{0};
  Dbu count{0};
  Dbu step{0};
};

auto ceilDivPositive(Dbu value,
                     Dbu divisor) -> Dbu
{
  if (value <= 0 || divisor <= 0) {
    return 0;
  }
  return static_cast<Dbu>((static_cast<I64>(value) + divisor - 1) / divisor);
}

auto coverAxis(Dbu origin,
               Dbu count,
               Dbu step,
               Dbu lo,
               Dbu hi) -> Axis
{
  if (step <= 0) {
    return {origin, count, step};
  }

  I64 axis_origin = origin;
  I64 axis_count = count;
  const I64 axis_step = step;

  if (axis_origin > lo) {
    const I64 shift = (axis_origin - lo + axis_step - 1) / axis_step;
    axis_origin -= shift * axis_step;
    axis_count += shift;
  }

  const I64 covered_hi = axis_origin + axis_step * axis_count;
  if (covered_hi <= hi) {
    axis_count += (static_cast<I64>(hi) - covered_hi) / axis_step + 1;
  }

  return {static_cast<Dbu>(axis_origin), static_cast<Dbu>(axis_count), step};
}

auto initTrackForDirection(Track& track,
                           const RoutingLayer::TrackInfo& ti,
                           const GtlRectI& rect,
                           Dbu bucket_dlt,
                           bool is_horz) -> bool
{
  const Dbu die_x0 = geom::minX(rect);
  const Dbu die_y0 = geom::minY(rect);
  const Dbu die_x1 = geom::maxX(rect);
  const Dbu die_y1 = geom::maxY(rect);
  const Dbu die_dx = geom::deltaX(rect);
  const Dbu die_dy = geom::deltaY(rect);

  const Dbu track_ori = is_horz ? ti.y0 : ti.x0;
  const Dbu track_num = is_horz ? ti.ny : ti.nx;
  const Dbu track_dlt = is_horz ? ti.dy : ti.dx;
  const Dbu axis_lo = is_horz ? die_y0 : die_x0;
  const Dbu axis_hi = is_horz ? die_y1 : die_x1;
  const Axis track_axis = coverAxis(track_ori, track_num, track_dlt, axis_lo, axis_hi);

  track.set_track_origin(track_axis.origin);
  track.set_track_count(track_axis.count);
  track.set_track_step(track_axis.step);
  track.set_bucket_origin(is_horz ? die_x0 : die_y0);
  track.set_bucket_count(ceilDivPositive(is_horz ? die_dx : die_dy, bucket_dlt));
  track.set_bucket_step(bucket_dlt);
  return track.initTrack();
}

}  // namespace

void Environment::reset()
{
  layout_data_ = nullptr;
  topo_pool_ = nullptr;
  crossing_layer_geometry_.clear();
  layer_to_pixel_prefer_dir_.clear();
  layer_to_pixel_nonprefer_dir_.clear();
  layer_to_track_prefer_dir_.clear();
  layer_to_track_nonprefer_dir_.clear();
  layer_to_search_track_num_.clear();
}

bool Environment::buildTracks()
{
  if (!layout_data_) {
    LOG_ERROR << "build environment tracks failed: LayoutData not initialized.";
    return false;
  }
  if (!topo_pool_) {
    LOG_ERROR << "build environment tracks failed: TopoPool not initialized.";
    return false;
  }

  const std::map<Size, RoutingLayer>& routing_layers = layout_data_->routing_layers;

  const GtlRectI& rect = layout_data_->die_shape;
  Dbu bucket_dlt = static_cast<Dbu>(bucket_size_um_ * layout_data_->dbu_per_micron);

  layer_to_track_prefer_dir_.clear();
  layer_to_track_nonprefer_dir_.clear();

  // init
  for (const auto& [lid, layer] : routing_layers) {
    const RoutingLayer::TrackInfo& ti = layer.get_track_info();

    Track prefer_track;
    if (!initTrackForDirection(prefer_track, ti, rect, bucket_dlt, layer.is_prefer_horz())) {
      LOG_ERROR << "build environment tracks failed on layer " << lid;
      return false;
    }
    layer_to_track_prefer_dir_[lid] = std::move(prefer_track);

    Track nonprefer_track;
    if (!initTrackForDirection(nonprefer_track, ti, rect, bucket_dlt, !layer.is_prefer_horz())) {
      LOG_ERROR << "build environment non-preferred tracks failed on layer " << lid;
      return false;
    }
    layer_to_track_nonprefer_dir_[lid] = std::move(nonprefer_track);
  }

  auto add_track_edge = [&](const TopoEdge& edge) {
    if (edge.is_via()) {
      return;
    }

    const Size lid = edge.get_layer_id();
    const bool layer_is_horz = routing_layers.at(lid).is_prefer_horz();
    auto& track_map = edge.is_horz() == layer_is_horz
                          ? layer_to_track_prefer_dir_
                          : layer_to_track_nonprefer_dir_;
    track_map.at(lid).addEdge(edge);
  };

  // build: regular edges
  const std::vector<TopoEdge>& edge_pool = topo_pool_->get_edge_pool();
  for (const TopoEdge& edge : edge_pool) {
    add_track_edge(edge);
  }

  // build: special-net edges (power/ground context)
  for (const TopoEdge& edge : topo_pool_->get_special_edge_pool()) {
    add_track_edge(edge);
  }

  return true;
}

bool Environment::buildPixels()
{
  if (!layout_data_) {
    LOG_ERROR << "build environment pixels failed: LayoutData not initialized.";
    return false;
  }
  if (!topo_pool_) {
    LOG_ERROR << "build environment pixels failed: TopoPool not initialized.";
    return false;
  }

  const std::map<Size, RoutingLayer>& routing_layers = layout_data_->routing_layers;

  const GtlRectI& rect = layout_data_->die_shape;
  Dbu die_x0 = geom::minX(rect);
  Dbu die_y0 = geom::minY(rect);
  Dbu die_x1 = geom::maxX(rect);
  Dbu die_y1 = geom::maxY(rect);

  layer_to_pixel_prefer_dir_.clear();
  layer_to_pixel_nonprefer_dir_.clear();

  // init
  for (const auto& [lid, layer] : routing_layers) {
    const RoutingLayer::TrackInfo& ti = layer.get_track_info();
    Pixel pixel;

    Dbu x0 = ti.x0;
    Dbu y0 = ti.y0;
    Dbu nx = ti.nx;
    Dbu ny = ti.ny;
    Dbu dx = ti.dx;
    Dbu dy = ti.dy;
    // if (layer.is_prefer_horz()) {
    //   dx = layer.get_layer_width();
    // } else {
    //   dy = layer.get_layer_width();
    // }

    const auto x_axis = coverAxis(x0, nx, dx, die_x0, die_x1);
    const auto y_axis = coverAxis(y0, ny, dy, die_y0, die_y1);

    pixel.set_x0(x_axis.origin);
    pixel.set_nx(x_axis.count);
    pixel.set_dx(x_axis.step);
    
    pixel.set_y0(y_axis.origin);
    pixel.set_ny(y_axis.count);
    pixel.set_dy(y_axis.step);

    if (!pixel.initPixel()) {
      LOG_ERROR << "build environment pixels failed on layer " << lid;
      return false;
    }
    layer_to_pixel_prefer_dir_[lid] = pixel;
    layer_to_pixel_nonprefer_dir_[lid] = std::move(pixel);
  }

  auto add_pixel_edge = [&](const TopoEdge& edge) {
    if (edge.is_via()) {
      return;
    }

    Size lid = edge.get_layer_id();
    bool layer_is_horz = routing_layers.at(lid).is_prefer_horz();

    if (edge.is_horz() == layer_is_horz) {
      layer_to_pixel_prefer_dir_.at(lid).addEdge(edge);
    } else {
      layer_to_pixel_nonprefer_dir_.at(lid).addEdge(edge);
    }
  };

  // build: regular edges
  for (const TopoEdge& edge : topo_pool_->get_edge_pool()) {
    add_pixel_edge(edge);
  }

  // build: special-net edges (power/ground context)
  for (const TopoEdge& edge : topo_pool_->get_special_edge_pool()) {
    add_pixel_edge(edge);
  }

  return true;
}

void Environment::buildSearchTrackNumMap()
{
  const std::map<Size, RoutingLayer>& routing_layers = layout_data_->routing_layers;

  layer_to_search_track_num_.clear();

  const auto tracks=searchTracks(std::getenv("IRCX_SEARCH_TRACKS"));
  LOG_INFO << "lateral environment search tracks=" << tracks;
  for (const auto& [lid, layer] : routing_layers) {
    // Dbu window_size = static_cast<Dbu>(window_size_um_ * layout_data_->dbu_per_micron);
    // layer_to_search_track_num_[lid] = window_size / layer_to_track_[lid].get_track_step();
    layer_to_search_track_num_[lid] = tracks;
  }
}

bool Environment::buildNetEnvironments(std::vector<NetEnvironment>& net_environments)
{
  if (!layout_data_) {
    LOG_ERROR << "build environment failed: LayoutData not initialized.";
    return false;
  }
  if (!topo_pool_) {
    LOG_ERROR << "build environment failed: TopoPool not initialized.";
    return false;
  }

  using Clock = std::chrono::steady_clock;
  const auto index_begin = Clock::now();
  const bool explicit_cross = detail::explicitCrossingCoupling();
  const char* cross_mode=std::getenv("IRCX_CROSS_CONTEXT");
  const bool exact_cross=cross_mode && std::string(cross_mode)=="exact";
  if(cross_mode && std::string(cross_mode)!="pixel" && !exact_cross)
    throw std::invalid_argument("unknown IRCX_CROSS_CONTEXT");
  const char* extension=std::getenv("IRCX_CROSS_EXTENSION");
  const bool half_width=extension && std::string_view(extension)=="half_width";
  const bool half_target_width=extension && std::string_view(extension)=="half_target_width";
  const bool process_edge=detail::processCrossExtensionRequested();
  const bool process_fringe=extension && std::string_view(extension)=="process_fringe";
  const bool extending=half_width || half_target_width || process_edge;
  if(extension && std::string_view(extension)!="none" && !extending)
    throw std::invalid_argument("unknown IRCX_CROSS_EXTENSION");
  if(extending && !exact_cross)
    throw std::invalid_argument("crossing extension requires exact intervals");
  if(process_edge && explicit_cross)
    throw std::invalid_argument("process_edge extension requires ground assembly");
  std::map<std::pair<Size,Size>,Dbu> process_margins;
  if(process_edge) {
    if(crossing_layer_geometry_.empty())
      throw std::invalid_argument("process_edge requires mapped layer geometry");
    for(const auto& [lid,layer]:layout_data_->routing_layers) {
      if(!crossing_layer_geometry_.contains(lid))
        throw std::invalid_argument("process_edge requires mapped layer geometry for every routing layer");
      detail::validateCrossingLayer(crossing_layer_geometry_.at(lid));
    }
    for(const auto& [target,target_layer]:layout_data_->routing_layers) {
      for(const auto& [crossing,crossing_layer]:layout_data_->routing_layers) {
        if(target==crossing || std::max(target,crossing)-std::min(target,crossing)>cross_layer_)continue;
        const auto margin=detail::crossingFringeDbu(crossing_layer_geometry_.at(target),
            crossing_layer_geometry_.at(crossing),layout_data_->dbu_per_micron);
        process_margins.emplace(std::make_pair(target,crossing),static_cast<Dbu>(margin));
        LOG_INFO << "crossing process margin: target=" << target << " crossing=" << crossing
                 << " extension_dbu=" << margin;
      }
    }
  }
  if (!buildTracks() || (!exact_cross && !buildPixels())) {
    return false;
  }
  LOG_INFO << "environment candidate search mode: routing index";
  buildSearchTrackNumMap();

  Size net_num = layout_data_->get_regular_net_count();
  LOG_INFO << "environment workload: nets=" << net_num
           << " regular_edges=" << topo_pool_->get_edge_pool().size()
           << " special_edges=" << topo_pool_->get_special_edge_pool().size();
  net_environments.clear();
  net_environments.resize(net_num);

  const std::map<Size, RoutingLayer>& routing_layers = layout_data_->routing_layers;
  const Size min_lid = routing_layers.empty() ? 0 : routing_layers.begin()->first;
  const Size max_lid = routing_layers.empty() ? 0 : routing_layers.rbegin()->first;

  std::map<std::pair<Size,bool>,detail::CrossConductorIndex> crossing_indices;
  std::map<std::pair<Size,bool>,detail::PixelConductorIndex> pixel_owners;
  if (explicit_cross && exact_cross) {
    auto add = [&](const TopoEdge& edge) {
      if(edge.is_via())return;
      auto [it,inserted]=crossing_indices.try_emplace(std::make_pair(edge.get_layer_id(),edge.is_horz()));
      if(inserted)it->second.setHalfWidthExpansion(half_width);
      it->second.add(edge);
    };
    for (const auto& edge : topo_pool_->get_edge_pool()) add(edge);
    for (const auto& edge : topo_pool_->get_special_edge_pool()) add(edge);
    for (auto& [key,index] : crossing_indices) index.build();
  } else if(explicit_cross) {
    auto add=[&](const TopoEdge& edge) {
      if(edge.is_via())return;
      const Size lid=edge.get_layer_id();
      auto [it,inserted]=pixel_owners.try_emplace(std::make_pair(lid,edge.is_horz()));
      if(inserted) {
        const auto& pixels=edge.is_horz()==routing_layers.at(lid).is_prefer_horz()
            ?layer_to_pixel_prefer_dir_:layer_to_pixel_nonprefer_dir_;
        it->second.setGrid(pixels.at(lid));
      }
      it->second.add(edge);
    };
    for(const auto& edge:topo_pool_->get_edge_pool())add(edge);
    for(const auto& edge:topo_pool_->get_special_edge_pool())add(edge);
    for(auto& [key,index]:pixel_owners)index.build();
  }
  std::map<Size,detail::ExactCrossCoverage> exact_horz,exact_vert;
  if(exact_cross && !explicit_cross) {
    auto add=[&](const TopoEdge& edge) {
      if(edge.is_via())return;
      const auto rect=detail::crossContextRect(edge,half_width);
      const Dbu x0=geom::minX(rect),x1=geom::maxX(rect);
      const Dbu y0=geom::minY(rect),y1=geom::maxY(rect);
      if(edge.is_horz())exact_horz[edge.get_layer_id()].add(y0,y1,x0,x1);
      else exact_vert[edge.get_layer_id()].add(x0,x1,y0,y1);
    };
    for(const auto& edge:topo_pool_->get_edge_pool())add(edge);
    for(const auto& edge:topo_pool_->get_special_edge_pool())add(edge);
    for(auto& [layer,index]:exact_horz)index.build();
    for(auto& [layer,index]:exact_vert)index.build();
  }
  LOG_INFO << "cross-layer context: " << (exact_cross?"exact physical intervals":"pixel intervals");
  LOG_INFO << "crossing capacitance assembly: " << (explicit_cross ? "explicit conductor pairs" : "ground");
  if(half_width)LOG_INFO << "crossing interval extension: half crossing conductor width per side";
  if(half_target_width)LOG_INFO << "crossing interval extension: half target conductor width per side";
  if(process_edge)LOG_INFO << "crossing interval extension: " << (process_fringe
      ?"process minimum width with tapered neighboring fringes"
      :"process minimum width bounded by half layer gap per side");
  const auto index_end = Clock::now();

  auto widen_segment = [](const LineSegmentI& seg, Dbu ext) {
    LineSegmentI out = seg;
    out.lo -= ext;
    out.hi += ext;
    return out;
  };

  auto clip_cross_segments = [](const std::vector<CrossOverlapSub>& full, Dbu a0, Dbu a1) {
    return ircx::interval::clip(
        full,
        a0,
        a1,
        [](const CrossOverlapSub& lhs, const CrossOverlapSub& rhs) {
          return lhs.blw_layer == rhs.blw_layer && lhs.abv_layer == rhs.abv_layer &&
                 lhs.blw_edge == rhs.blw_edge && lhs.abv_edge == rhs.abv_edge &&
                 lhs.blw_fragments == rhs.blw_fragments && lhs.abv_fragments == rhs.abv_fragments &&
                 lhs.far_pairs == rhs.far_pairs && lhs.stack_pairs == rhs.stack_pairs;
        });
  };

  // Shielding priority: a conductor owns only the part of the master's width
  // that every nearer conductor on the same side leaves uncovered, multiplied by
  // the share of the width that this conductor itself spans.  A nearer conductor
  // covering the whole width therefore removes every farther one completely,
  // which is what keeps the enumeration from counting the same capacitance
  // twice.
  auto covered_width_fraction = [](const TopoEdge* edge, Dbu flo, Dbu fhi) -> F64 {
    if (edge == nullptr || fhi <= flo) {
      return 0.0;
    }
    const Dbu lo = std::max(flo, edge->get_lo());
    const Dbu hi = std::min(fhi, edge->get_hi());
    if (!(lo < hi)) {
      return 0.0;
    }
    return static_cast<F64>(hi - lo) / static_cast<F64>(fhi - flo);
  };

  // `pairs` is grouped by side and ordered by increasing layer distance: a run
  // of below layers (distinguished by abv_layer == above_marker) then a run of
  // above layers.  nearer_below/nearer_above are the already-counted primary
  // conductors those runs sit behind.
  auto apply_shielding = [&](std::vector<CrossLayerPair>& pairs,
                             const TopoEdge* nearer_below,
                             const TopoEdge* nearer_above,
                             Size above_marker,
                             Dbu flo,
                             Dbu fhi) {
    F64 below_uncovered = 1.0;
    F64 above_uncovered = 1.0;
    for (CrossLayerPair& pair : pairs) {
      if (pair.abv_layer == above_marker) {
        pair.weight = covered_width_fraction(pair.blw_edge, flo, fhi) * below_uncovered;
        below_uncovered *= 1.0 - covered_width_fraction(pair.blw_edge, flo, fhi);
        nearer_below = pair.blw_edge;
      } else {
        pair.weight = covered_width_fraction(pair.abv_edge, flo, fhi) * above_uncovered;
        above_uncovered *= 1.0 - covered_width_fraction(pair.abv_edge, flo, fhi);
        nearer_above = pair.abv_edge;
      }
    }
    (void) nearer_below;
    (void) nearer_above;
    pairs.erase(
        std::remove_if(pairs.begin(), pairs.end(),
                       [](const CrossLayerPair& pair) { return !(pair.weight > 0.0); }),
        pairs.end());
  };

  // `parallel` false collects the conductor set orthogonal to full_seg (the
  // historical crossing context).  `parallel` true collects the
  // same-orientation set instead: conductors that run along the master, whose
  // face-to-face overlap the lateral query never sees.
  auto collect_cross_side = [&](const LineSegmentI& full_seg, Size base_lid, bool search_up,
                                Dbu target_half_width, bool parallel) {
    std::vector<PixelOverlapMerge::LayerPixelOverlaps> bufs;
    if (parallel && (exact_cross || detail::crossLayerPairs() == 0)) {
      return bufs;
    }

    for (Size delta = 1; delta <= cross_layer_; ++delta) {
      Size cand_lid = 0;

      if (search_up) {
        if (base_lid > max_lid || max_lid - base_lid < delta) {
          break;
        }
        cand_lid = base_lid + delta;
      } else {
        if (base_lid < min_lid || base_lid - min_lid < delta) {
          break;
        }
        cand_lid = base_lid - delta;
      }

      auto it_layer = routing_layers.find(cand_lid);
      if (it_layer == routing_layers.end()) {
        continue;
      }

      // Per layer, the prefer grid holds the conductors that run along the
      // layer's preferred direction and the nonprefer grid the perpendicular
      // ones.  A crossing (perpendicular) partner therefore lives on the prefer
      // grid when the layer's preference differs from the master and on the
      // nonprefer grid when it matches; a parallel partner is the opposite.
      const bool same_direction = it_layer->second.is_prefer_horz() == full_seg.is_horz;
      const auto& pixel_map = (same_direction == parallel)
              ? layer_to_pixel_prefer_dir_
              : layer_to_pixel_nonprefer_dir_;

      auto it_pixel = pixel_map.find(cand_lid);
      if (!exact_cross && it_pixel == pixel_map.end()) {
        continue;
      }

      std::vector<PixelOverlap> segs;
      if (!parallel && explicit_cross && exact_cross) {
        const auto found = crossing_indices.find({cand_lid,!full_seg.is_horz});
        if (found != crossing_indices.end()) segs = found->second.overlap(full_seg,target_half_width);
      } else if(!parallel && exact_cross) {
        const auto& indices=full_seg.is_horz?exact_vert:exact_horz;
        const auto it=indices.find(cand_lid);
        const Dbu margin=process_edge?process_margins.at({base_lid,cand_lid}):target_half_width;
        if(it!=indices.end()) {
          const auto coverage=process_fringe
              ?it->second.queryFringe(full_seg.lo,full_seg.hi,full_seg.coord,margin)
              :it->second.query(full_seg.lo,full_seg.hi,full_seg.coord,margin);
          for(const auto& span:coverage)segs.push_back({static_cast<Dbu>(span.first),static_cast<Dbu>(span.second)});
        }
      } else segs=it_pixel->second.overlap(full_seg);
      if (segs.empty()) {
        continue;
      }

      // Smaller layer deltas have higher priority in PixelOverlapMerge.
      PixelOverlapMerge::LayerPixelOverlaps in;
      in.layer = cand_lid;
      in.segs = std::move(segs);
      bufs.push_back(std::move(in));
    }

    return bufs;
  };

  const int net_threads = parallel::threadCount(net_num);
  const auto query_begin = Clock::now();
#pragma omp parallel for schedule(dynamic) num_threads(net_threads)
  for (Size nid = 0; nid < net_num; nid++) {
    TrackOverlapMerge track_merger;
    PixelOverlapMerge pixel_merger;
    NetEnvironment& environment = net_environments[nid];
    environment.clear();

    for (const TopoEdge& edge : topo_pool_->get_net_edges(nid)) {
      if (edge.is_via()) {
        environment.appendEdgeIntervals({});  // placeholder to keep index aligned with TopoPool
        continue;
      }

      const Size lid = edge.get_layer_id();
      const LineSegmentI query_seg = widen_segment(edge.get_line_segment(), 0);
      const auto& shape=edge.get_shape();
      const I64 target_width=edge.is_horz()?I64(geom::maxY(shape))-geom::minY(shape)
                                            :I64(geom::maxX(shape))-geom::minX(shape);
      const Dbu target_half_width=half_target_width?static_cast<Dbu>(target_width/2):0;

      std::vector<TrackOverlap> track_ov_up;
      std::vector<TrackOverlap> track_ov_dn;
      const bool layer_is_horz = routing_layers.at(lid).is_prefer_horz();
      const auto& track_map = edge.is_horz() == layer_is_horz
                                  ? layer_to_track_prefer_dir_
                                  : layer_to_track_nonprefer_dir_;
      if (const auto track_it = track_map.find(lid); track_it != track_map.end()) {
        track_ov_up =
            track_it->second.overlap(query_seg, layer_to_search_track_num_[lid], nullptr);
        track_ov_dn =
            track_it->second.overlap(query_seg, -layer_to_search_track_num_[lid], nullptr);
      }

      std::vector<EdgeEnvironmentInterval> out;
      track_merger.compute(query_seg.lo, query_seg.hi, track_ov_dn, track_ov_up, out);

      const auto dn_inputs = collect_cross_side(query_seg, lid, /*search_up=*/false,
                                                target_half_width, /*parallel=*/false);
      const auto up_inputs = collect_cross_side(query_seg, lid, /*search_up=*/true,
                                                target_half_width, /*parallel=*/false);

      std::vector<CrossOverlapSub> cross_full;
      pixel_merger.compute(query_seg.lo, query_seg.hi, dn_inputs, up_inputs, cross_full,
                           /*parallel=*/false);

      const auto& master_shape = edge.get_shape();
      const Dbu flo = edge.is_horz() ? geom::minY(master_shape) : geom::minX(master_shape);
      const Dbu fhi = edge.is_horz() ? geom::maxY(master_shape) : geom::maxX(master_shape);

      for (CrossOverlapSub& cross : cross_full) {
        if (!cross.far_pairs.empty()) {
          apply_shielding(cross.far_pairs, cross.blw_edge, cross.abv_edge,
                          cross.abv_layer, flo, fhi);
        }
      }

      // Parallel (face-to-face) neighbours on farther layers.  These are the
      // runs the orthogonal query never collects, and their capacitance belongs
      // to inter-net coupling, so they are carried separately from the lateral
      // crossing context.
      if (detail::crossLayerPairs() > 0) {
        const auto dn_par = collect_cross_side(query_seg, lid, /*search_up=*/false,
                                               target_half_width, /*parallel=*/true);
        const auto up_par = collect_cross_side(query_seg, lid, /*search_up=*/true,
                                               target_half_width, /*parallel=*/true);
        if (!dn_par.empty() || !up_par.empty()) {
          std::vector<CrossOverlapSub> stack_full;
          pixel_merger.compute(query_seg.lo, query_seg.hi, dn_par, up_par, stack_full,
                               /*parallel=*/true);
          for (CrossOverlapSub& stack : stack_full) {
            // Below partners sit behind each other starting from the nearest;
            // above partners likewise, so shielding runs per side.
            std::vector<CrossLayerPair> below, above;
            for (const CrossLayerPair& pair : stack.stack_pairs) {
              (pair.abv_layer == 0 ? below : above).push_back(pair);
            }
            apply_shielding(below, nullptr, nullptr, 0, flo, fhi);
            apply_shielding(above, nullptr, nullptr, static_cast<Size>(-1), flo, fhi);
            for (CrossLayerPair& pair : below) {
              cross_full.push_back(CrossOverlapSub{stack.a0, stack.a1, 0, pair.blw_layer,
                                                   nullptr, pair.blw_edge, {}, {}, {},
                                                   {std::move(pair)}});
            }
            for (CrossLayerPair& pair : above) {
              cross_full.push_back(CrossOverlapSub{stack.a0, stack.a1, pair.abv_layer, 0,
                                                   pair.abv_edge, nullptr, {}, {}, {},
                                                   {std::move(pair)}});
            }
          }
        }
      }

      if(explicit_cross && !exact_cross) {
        const auto& r=edge.get_shape();
        const Dbu flo=edge.is_horz()?geom::minY(r):geom::minX(r);
        const Dbu fhi=edge.is_horz()?geom::maxY(r):geom::maxX(r);
        for(auto& cross:cross_full) {
          auto span=query_seg;span.lo=cross.a0;span.hi=cross.a1;
          auto attach=[&](Size layer,const TopoEdge*& primary,CrossFragments& fragments) {
            if(!layer)return;
            auto owners=pixel_owners.at({layer,!edge.is_horz()}).owners(span,flo,fhi);
            primary=owners.edge;fragments=std::move(owners.fragments);
          };
          attach(cross.blw_layer,cross.blw_edge,cross.blw_fragments);
          attach(cross.abv_layer,cross.abv_edge,cross.abv_fragments);
        }
      } else if (explicit_cross) {
        const auto& r=edge.get_shape();
        const Dbu flo=edge.is_horz()?geom::minY(r):geom::minX(r);
        const Dbu fhi=edge.is_horz()?geom::maxY(r):geom::maxX(r);
        using OwnerSpan=detail::CrossConductorIndex::OwnerSpan;
        std::vector<CrossOverlapSub> owned;
        owned.reserve(cross_full.size());
        for(const auto& cross:cross_full){
          auto covers_width=[&](const TopoEdge* p){return !p || (p->get_lo()<=flo && p->get_hi()>=fhi);};
          if(!extending && covers_width(cross.blw_edge) && covers_width(cross.abv_edge)){
            owned.push_back(cross);
            continue;
          }
          auto owners=[&](Size layer,const TopoEdge* primary){
            // Most crossing conductors cover the whole master width. Keep
            // that case allocation-free apart from the short return vector.
            if(!primary || (!extending && primary->get_lo()<=flo && primary->get_hi()>=fhi))
              return std::vector<OwnerSpan>{{cross.a0,cross.a1,primary,{}}};
            auto span=query_seg;span.lo=cross.a0;span.hi=cross.a1;
            return crossing_indices.at({layer,!edge.is_horz()}).owners(span,flo,fhi,target_half_width);
          };
          const auto below=owners(cross.blw_layer,cross.blw_edge);
          const auto above=owners(cross.abv_layer,cross.abv_edge);
          std::size_t i=0,j=0;
          while(i<below.size() && j<above.size()){
            const Dbu lo=std::max(below[i].a0,above[j].a0),hi=std::min(below[i].a1,above[j].a1);
            if(lo<hi){
              auto sub=cross;sub.a0=lo;sub.a1=hi;
              sub.blw_edge=below[i].edge;sub.blw_fragments=below[i].fragments;
              sub.abv_edge=above[j].edge;sub.abv_fragments=above[j].fragments;
              owned.push_back(std::move(sub));
            }
            const Dbu end=std::min(below[i].a1,above[j].a1);
            if(below[i].a1==end)++i;
            if(above[j].a1==end)++j;
          }
        }
        cross_full=std::move(owned);
      }

      for (EdgeEnvironmentInterval& interval : out) {
        interval.cross_segs = clip_cross_segments(cross_full, interval.a0, interval.a1);
      }

      environment.appendEdgeIntervals(std::move(out));
    }
  }
  const auto query_end = Clock::now();

  const auto index_seconds = std::chrono::duration<double>(index_end - index_begin).count();
  const auto query_seconds = std::chrono::duration<double>(query_end - query_begin).count();
  LOG_INFO << "environment timing: index_build=" << index_seconds
           << "s query=" << query_seconds << "s";

  return true;
}

} // namespace ircx
