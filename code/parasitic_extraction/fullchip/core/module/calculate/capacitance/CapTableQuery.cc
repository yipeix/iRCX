// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file CapTableQuery.cc
 * @brief iRCX module implementation detail.
 */
#include "CapTableQuery.hh"

#include <algorithm>

namespace ircx {

auto CapTableQuery::nearCap(const std::string& below_layer, const std::string& above_layer,
                            Micron spacing) const -> parser::CapacitanceResult {
  const Micron lookup_dist = std::max<Micron>(spacing, 0.0);
  if (above_layer.empty()) {
    return cap_table_.queryTwoLayerCap(layer_name_, below_layer, lookup_dist);
  }
  return cap_table_.queryThreeLayerCap(layer_name_, below_layer, above_layer, lookup_dist);
}

auto CapTableQuery::farthestCap(const std::string& below_layer,
                                const std::string& above_layer) const -> parser::CapacitanceResult {
  if (above_layer.empty()) {
    return cap_table_.queryTwoLayerFarthestCap(layer_name_, below_layer);
  }
  return cap_table_.queryThreeLayerFarthestCap(layer_name_, below_layer, above_layer);
}

}  // namespace ircx
