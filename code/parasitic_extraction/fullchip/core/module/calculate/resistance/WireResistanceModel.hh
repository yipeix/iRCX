// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file WireResistanceModel.hh
 * @brief iRCX module implementation detail.
 */
#pragma once

#include <span>

#include "NetEtchProfile.hh"
#include "Types.hh"

namespace ircx {

class LayerConductor;
class ProcessCorner;

class WireResistanceModel {
 public:
  static auto calc(LineSegment<Micron> segment,
                   std::span<const EdgeEtchInterval> edge_etch_intervals,
                   const ProcessCorner& corner, const LayerConductor& layer,
                   F64 operating_temperature) -> F64;
};

}  // namespace ircx
