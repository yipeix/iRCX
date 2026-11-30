// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file MetalDensity.hh
 * @brief iRCX module implementation detail.
 */
#pragma once

#include "TopoPool.hh"

namespace ircx {

class MetalDensity {
 public:
  MetalDensity() = default;
  ~MetalDensity() = default;

  void set_topo_pool(const TopoPool* v) { topo_pool_ = v; }

  void clear() {
    topo_pool_ = nullptr;
    polyset_map_.clear();
  }

  // Build the per-layer polygon set from all edges (regular + special).
  // Special-net edges are stored in a dedicated get_special_edge_pool() in TopoPool.
  void build() {
    polyset_map_.clear();

    // regular net edges
    for (const auto& edge : topo_pool_->get_edge_pool()) {
      polyset_map_[edge.get_layer_id()] += edge.get_shape();
    }

    // special net edges (power/ground)
    for (const auto& edge : topo_pool_->get_special_edge_pool()) {
      polyset_map_[edge.get_layer_id()] += edge.get_shape();
    }
  }

  F64 calcDensity(Size layer, const GtlRectI& box) const {
    const auto it = polyset_map_.find(layer);
    if (it == polyset_map_.end()) return 0.0;

    return static_cast<F64>(gtl::area(it->second & box)) / static_cast<F64>(gtl::area(box));
  }

  MetalDensity(const MetalDensity&) = delete;
  MetalDensity(MetalDensity&&) = delete;
  auto operator=(const MetalDensity&) -> MetalDensity& = delete;
  auto operator=(MetalDensity&&) -> MetalDensity& = delete;

 private:
  const TopoPool* topo_pool_{nullptr};
  std::map<Size, GtlPolySetI> polyset_map_;
};

}  // namespace ircx
