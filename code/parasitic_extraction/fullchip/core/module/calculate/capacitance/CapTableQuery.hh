// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file CapTableQuery.hh
 * @brief iRCX module implementation detail.
 */
#pragma once

#include "CapTable.hpp"
#include "Types.hh"

namespace ircx {

class CapTableQuery {
 public:
  CapTableQuery(const parser::CapTable& cap_table, const std::string& layer_name, Micron width)
      : cap_table_(cap_table), layer_name_(layer_name), width_(width) {}

  auto nearCap(const std::string& below_layer, const std::string& above_layer,
               Micron spacing) const -> parser::CapacitanceResult;
  auto farthestCap(const std::string& below_layer,
                   const std::string& above_layer) const -> parser::CapacitanceResult;

  const std::string& layerName() const { return layer_name_; }
  Micron width() const { return width_; }

 private:
  const parser::CapTable& cap_table_;
  const std::string& layer_name_;
  Micron width_;
};

}  // namespace ircx
