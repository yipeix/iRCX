// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file ResistanceCalc.cc
 * @brief iRCX module implementation detail.
 */
#include "ResistanceCalc.hh"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <stdexcept>
#include <string>

#include "LayerTable.hh"
#include "LayoutData.hh"
#include "NetEtchProfile.hh"
#include "ParallelUtils.hh"
#include "ProcessCorner.hpp"
#include "RCTable.hh"
#include "TopoPool.hh"
#include "ViaResistanceModel.hh"
#include "WireResistanceModel.hh"
#include "log/Log.hh"

namespace ircx {

void ResistanceCalc::set_layout_data(const LayoutData* v) {
  layout_data_ = v;
  micron_per_dbu_ = unit::toMicron(1, v->dbu_per_micron);
}

bool ResistanceCalc::ProcessLayerResolver::build(const LayerTable& layer_table,
                                                 const ProcessCorner& corner,
                                                 const TopoPool& topo_pool,
                                                 const std::string& corner_name) {
  conductors_.clear();
  vias_.clear();
  const ProcessLayerStack& process_layers = corner.get_layers();

  for (const TopoEdge& edge : topo_pool.get_edge_pool()) {
    const Size design_layer_id = edge.get_layer_id();

    std::string design_layer_name;
    std::string process_layer_name;
    Size process_layer_id = kMaxSize;
    try {
      design_layer_name = layer_table.designName(design_layer_id);
      process_layer_id = layer_table.designToProcessId(design_layer_id);
      process_layer_name = layer_table.processName(process_layer_id);
    } catch (const std::out_of_range&) {
      LOG_ERROR << "calculate resistance failed: layer mapping missing, corner=" << corner_name
                << ", design_layer_id=" << design_layer_id << ".";
      return false;
    }

    if (edge.is_via()) {
      if (vias_.contains(design_layer_id)) {
        continue;
      }

      const LayerVia* via_layer = process_layers.findViaLayer(process_layer_id);
      if (via_layer == nullptr) {
        LOG_ERROR << "calculate resistance failed: via layer not found, corner=" << corner_name
                  << ", design_layer_id=" << design_layer_id
                  << ", design_layer=" << design_layer_name
                  << ", process_layer_id=" << process_layer_id
                  << ", process_layer=" << process_layer_name << ".";
        return false;
      }
      vias_.emplace(design_layer_id, via_layer);
      continue;
    }

    if (conductors_.contains(design_layer_id)) {
      continue;
    }

    const LayerConductor* conductor_layer = process_layers.findConductorLayer(process_layer_id);
    if (conductor_layer == nullptr) {
      LOG_ERROR << "calculate resistance failed: conductor layer not found, corner=" << corner_name
                << ", design_layer_id=" << design_layer_id << ", design_layer=" << design_layer_name
                << ", process_layer_id=" << process_layer_id
                << ", process_layer=" << process_layer_name << ".";
      return false;
    }
    conductors_.emplace(design_layer_id, conductor_layer);
  }

  return true;
}

const LayerConductor* ResistanceCalc::ProcessLayerResolver::conductor(Size design_layer_id) const {
  const auto it = conductors_.find(design_layer_id);
  return it == conductors_.end() ? nullptr : it->second;
}

const LayerVia* ResistanceCalc::ProcessLayerResolver::via(Size design_layer_id) const {
  const auto it = vias_.find(design_layer_id);
  return it == vias_.end() ? nullptr : it->second;
}

bool ResistanceCalc::validateInputs() const {
  if (layout_data_ == nullptr) {
    LOG_ERROR << "calculate resistance failed: LayoutData not initialized.";
    return false;
  }
  if (topo_pool_ == nullptr) {
    LOG_ERROR << "calculate resistance failed: TopoPool not initialized.";
    return false;
  }
  if (layer_table_ == nullptr) {
    LOG_ERROR << "calculate resistance failed: LayerTable not initialized.";
    return false;
  }
  if (corner_net_etch_pools_ == nullptr) {
    LOG_ERROR << "calculate resistance failed: etch profiles not set.";
    return false;
  }
  if (rc_table_ == nullptr) {
    LOG_ERROR << "calculate resistance failed: RC table not set.";
    return false;
  }
  if (corner_data_ == nullptr || corner_data_->empty()) {
    LOG_ERROR << "calculate resistance failed: process corners not set.";
    return false;
  }
  for (const auto& corner : *corner_data_) {
    if (!corner.process_corner) {
      LOG_ERROR << "calculate resistance failed: null process corner " << corner.name << ".";
      return false;
    }
  }
  if (corner_net_etch_pools_->get_corner_num() != corner_data_->size() ||
      corner_net_etch_pools_->get_net_num() != layout_data_->get_regular_net_count()) {
    LOG_ERROR << "calculate resistance failed: etch profile dimensions mismatch.";
    return false;
  }

  return true;
}

bool ResistanceCalc::buildCornerViews(std::vector<CornerCalcView>& views) const {
  views.clear();
  views.reserve(corner_data_->size());

  for (Size corner_idx = 0; corner_idx < corner_data_->size(); ++corner_idx) {
    const auto& corner_data = (*corner_data_)[corner_idx];

    CornerCalcView view;
    view.idx = corner_idx;
    view.data = &corner_data;
    view.process_corner = &corner_data.process_corner.value();
    view.temperature = corner_data.temperature;
    if (!view.layers.build(*layer_table_, *view.process_corner, *topo_pool_, corner_data.name)) {
      return false;
    }

    views.push_back(std::move(view));
  }

  return true;
}

bool ResistanceCalc::calc() {
  // Validate before entering an OpenMP region.
  if (corner_data_ != nullptr) {
    for (const auto& corner : *corner_data_) {
      if (!corner.process_corner) continue;
      const auto scale = corner.process_corner->get_half_node_scale_factor();
      if (!std::isfinite(scale) || scale <= 0.0)
        throw std::runtime_error("invalid resistance HALF_NODE_SCALE_FACTOR");
    }
  }
  if (!validateInputs()) {
    return false;
  }

  std::vector<CornerCalcView> corner_views;
  if (!buildCornerViews(corner_views)) {
    return false;
  }

  for (const CornerCalcView& corner : corner_views) {
    calcCorner(corner);
  }

  return true;
}

void ResistanceCalc::calcCorner(const CornerCalcView& corner) const {
  const Size regular_net_count = layout_data_->get_regular_net_count();
  const int net_threads = parallel::threadCount(regular_net_count);

#pragma omp parallel for schedule(dynamic) num_threads(net_threads)
  for (Size net_idx = 0; net_idx < regular_net_count; ++net_idx) {
    calcNet(corner, net_idx);
  }
}

void ResistanceCalc::calcNet(const CornerCalcView& corner, Size net_idx) const {
  const CornerNetId corner_net_id{corner.idx, net_idx};
  const auto get_net_edges = topo_pool_->get_net_edges(net_idx);
  auto edge_resistances = rc_table_->get_corner_net_res_pool(corner_net_id);
  const NetEtchProfile& etch_profile = corner_net_etch_pools_->at(corner_net_id);

  for (Size edge_idx = 0; edge_idx < get_net_edges.size(); ++edge_idx) {
    edge_resistances[edge_idx] =
        calcEdgeResistance(corner, net_idx, edge_idx, get_net_edges[edge_idx], etch_profile);
  }
}

F64 ResistanceCalc::calcEdgeResistance(const CornerCalcView& corner, Size net_idx, Size edge_idx,
                                       const TopoEdge& edge,
                                       const NetEtchProfile& etch_profile) const {
  if (edge.is_via()) {
    return calcViaResistance(corner, edge);
  }

  const auto edge_etch_intervals = etch_profile.edgeIntervals(edge_idx);
  if (edge_etch_intervals.empty()) {
    LOG_ERROR << "calculate resistance warning: no etch intervals, corner=" << corner.data->name
              << ", net_idx=" << net_idx << ", edge_idx=" << edge_idx << ".";
    return 0.0;
  }

  return calcConductorResistance(corner, edge, edge_etch_intervals);
}

F64 ResistanceCalc::calcViaResistance(const CornerCalcView& corner, const TopoEdge& edge) const {
  const LayerVia* via_layer = corner.layers.via(edge.get_layer_id());
  if (via_layer == nullptr) {
    LOG_ERROR << "calculate resistance failed: via layer not bound, corner=" << corner.data->name
              << ", design_layer_id=" << edge.get_layer_id() << ".";
    return 0.0;
  }

  return ViaResistanceModel::calc(edge, *corner.process_corner, *via_layer, micron_per_dbu_,
                                  corner.temperature);
}

F64 ResistanceCalc::calcConductorResistance(
    const CornerCalcView& corner, const TopoEdge& edge,
    std::span<const EdgeEtchInterval> edge_etch_intervals) const {
  const LayerConductor* conductor_layer = corner.layers.conductor(edge.get_layer_id());
  if (conductor_layer == nullptr) {
    LOG_ERROR << "calculate resistance failed: conductor layer not bound, corner="
              << corner.data->name << ", design_layer_id=" << edge.get_layer_id() << ".";
    return 0.0;
  }

  auto segment = edgeSegment(edge);
  const auto scale = corner.process_corner->get_half_node_scale_factor();
  if (scale != 1.0) {
    std::vector<EdgeEtchInterval> physical(edge_etch_intervals.begin(), edge_etch_intervals.end());
    for (auto& interval : physical) {
      interval.a0 *= scale;
      interval.a1 *= scale;
      interval.center = edge.get_coord() * micron_per_dbu_ * scale;
      interval.width = edge.get_width() * micron_per_dbu_ * scale;
      if (interval.lo_spacing != kMaxMicron) interval.lo_spacing *= scale;
      if (interval.hi_spacing != kMaxMicron) interval.hi_spacing *= scale;
      // Re-evaluate the original ordered etch tables using physical dimensions.
      // Table values are already physical; capacitance profiles stay immutable.
      for (const auto& table : conductor_layer->get_etch_vws_list()) {
        const auto lo = table.query_etch(interval.width, interval.lo_spacing).value_or(0.0);
        const auto hi = table.query_etch(interval.width, interval.hi_spacing).value_or(0.0);
        const auto width = interval.width - lo - hi;
        if (width <= 0.0) {
          LOG_WARNING_EVERY_N(1000)
              << "resistance skipped etch that would collapse wire width; width=" << interval.width
              << ", low_side_etch=" << lo << ", high_side_etch=" << hi;
          continue;
        }
        interval.width = width;
        interval.center += (lo - hi) * 0.5;
      }
    }
    segment.lo *= scale;
    segment.hi *= scale;
    segment.coord *= scale;
    return WireResistanceModel::calc(segment, physical, *corner.process_corner, *conductor_layer,
                                     corner.temperature);
  }
  return WireResistanceModel::calc(segment, edge_etch_intervals, *corner.process_corner,
                                   *conductor_layer, corner.temperature);
}

LineSegment<Micron> ResistanceCalc::edgeSegment(const TopoEdge& edge) const {
  const TopoNode& u_node = topo_pool_->get_node(edge.get_u());
  const TopoNode& v_node = topo_pool_->get_node(edge.get_v());

  LineSegment<Micron> segment;
  segment.is_horz = edge.is_horz();
  segment.coord = edge.get_coord() * micron_per_dbu_;
  if (edge.is_horz()) {
    segment.lo = geom::x(u_node.get_point()) * micron_per_dbu_;
    segment.hi = geom::x(v_node.get_point()) * micron_per_dbu_;
  } else {
    segment.lo = geom::y(u_node.get_point()) * micron_per_dbu_;
    segment.hi = geom::y(v_node.get_point()) * micron_per_dbu_;
  }
  if (segment.hi < segment.lo) {
    std::swap(segment.lo, segment.hi);
  }
  return segment;
}

}  // namespace ircx
