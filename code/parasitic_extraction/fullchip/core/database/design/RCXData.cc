// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file RCXData.cc
 * @brief Global iRCX data container implementation.
 */
#include "RCXData.hh"

#include <algorithm>
#include <utility>

namespace ircx {

RCXData::CornerData::CornerData() = default;
RCXData::CornerData::~CornerData() = default;
RCXData::CornerData::CornerData(CornerData&&) = default;
RCXData::CornerData& RCXData::CornerData::operator=(CornerData&&) = default;

F64 RCXData::CornerData::get_half_node_scale_factor() const {
  return process_corner.has_value() ? process_corner->get_half_node_scale_factor() : 1.0;
}

RCXData::~RCXData() = default;

void RCXData::reset() {
  layout_.clear();
  spef_context_.clear();
  layer_table_.clear();
  corners_.clear();
  mapping_builder_.clear();
  topo_pool_.clear();
  rc_table_.clear();
  net_env_pools_.clear();
  corner_net_etch_pools_.clear();
  process_layers_registered_ = false;
}

void RCXData::set_db_data(LayoutData layout_data, const LayerTable& design_layer_table,
                          SpefContext spef_context) {
  layout_ = std::move(layout_data);
  layer_table_.copyDesignLayersFrom(design_layer_table);
  spef_context_ = std::move(spef_context);
  topo_pool_.clear();
  rc_table_.clear();
  net_env_pools_.clear();
  corner_net_etch_pools_.clear();
}

bool RCXData::has_corner(const std::string& corner_name) const {
  return std::any_of(corners_.begin(), corners_.end(),
                     [&](const CornerData& corner) { return corner.name == corner_name; });
}

F64 RCXData::get_half_node_scale_factor(Size corner_idx) const {
  return corner_idx < corners_.size() ? corners_[corner_idx].get_half_node_scale_factor() : 1.0;
}

}  // namespace ircx
