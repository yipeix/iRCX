// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file WidthModel.hh
 * @brief iRCX module implementation detail.
 */
#pragma once

#include <span>
#include <vector>

#include "LayerTable.hh"
#include "NetEtchProfile.hh"
#include "ProcessCorner.hpp"
#include "RCXData.hh"
#include "TopoPool.hh"
#include "log/Log.hh"

namespace ircx {

class WidthModel {
 public:
  WidthModel() = default;
  ~WidthModel() = default;

  void set_topo_pool(const TopoPool* v) { topo_pool_ = v; }
  void set_layer_table(const LayerTable* v) { layer_table_ = v; }
  void set_corner_data(const std::vector<RCXData::CornerData>* v) { corner_data_ = v; }

  void applyWidthVariation(Size corner_idx, Size net_idx, NetEtchProfile& etch_profile) const {
    const auto& corner = *(*corner_data_)[corner_idx].process_corner;
    const auto get_net_edges = topo_pool_->get_net_edges(net_idx);
    const Size edge_count = get_net_edges.size();

    for (Size edge_idx = 0; edge_idx < edge_count; ++edge_idx) {
      const TopoEdge& edge = get_net_edges[edge_idx];
      if (edge.is_via()) {
        continue;
      }

      const Size process_layer_id = layer_table_->designToProcessId(edge.get_layer_id());
      auto* conductor_layer = corner.get_layers().findConductorLayer(process_layer_id);
      if (!conductor_layer) {
        continue;
      }

      std::span<EdgeEtchInterval> edge_etch_intervals = etch_profile.edgeIntervals(edge_idx);
      for (EdgeEtchInterval& etch_interval : edge_etch_intervals) {
        // TODO: 还不完善，只考虑了 vws 这种情况，甚至没考虑是否 CAPACITIVE_ONLY.
        for (const auto& etch_table : conductor_layer->get_etch_vws_list()) {
          // Low-side etch interval: lo_spacing is edge-to-edge in microns.
          Micron low_side_etch = 0;
          auto low_side_etch_opt =
              etch_table.query_etch(etch_interval.width, etch_interval.lo_spacing);
          if (low_side_etch_opt) low_side_etch = low_side_etch_opt.value();

          // High-side etch interval.
          Micron high_side_etch = 0;
          auto high_side_etch_opt =
              etch_table.query_etch(etch_interval.width, etch_interval.hi_spacing);
          if (high_side_etch_opt) high_side_etch = high_side_etch_opt.value();

          // Positive etch interval shrinks the conductor: center shifts, width decreases.
          const Micron etched_width = etch_interval.width - low_side_etch - high_side_etch;
          if (etched_width <= 0.0) {
            LOG_WARNING_EVERY_N(1000)
                << "width variation skipped etch that would collapse wire width; corner_idx="
                << corner_idx << ", net_idx=" << net_idx << ", edge_idx=" << edge_idx
                << ", width=" << etch_interval.width << ", low_side_etch=" << low_side_etch
                << ", high_side_etch=" << high_side_etch << ".";
            continue;
          }
          etch_interval.center += 0.5 * low_side_etch - 0.5 * high_side_etch;
          etch_interval.width = etched_width;
        }
      }
    }
  }

 private:
  const TopoPool* topo_pool_{nullptr};
  const LayerTable* layer_table_{nullptr};
  const std::vector<RCXData::CornerData>* corner_data_{nullptr};
};

}  // namespace ircx
