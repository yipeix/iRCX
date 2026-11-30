// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file ViaResistanceModel.hh
 * @brief iRCX module implementation detail.
 */
#pragma once

#include "Types.hh"

namespace ircx {

class LayerVia;
class ProcessCorner;
class TopoEdge;

class ViaResistanceModel {
 public:
  static auto calc(const TopoEdge& edge, const ProcessCorner& corner, const LayerVia& layer,
                   Micron micron_per_dbu, F64 operating_temperature) -> F64;
};

}  // namespace ircx
