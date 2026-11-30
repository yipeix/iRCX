// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file itfrCallBacks.hpp
 * @brief Legacy ITF parser data structure implementation detail.
 */
#pragma once

#include "itfrReader.hpp"

namespace itf {

class itfrCallBacks {
 public:
  // function
  static void reset();
  static void clear();

  // members
  itfrStringCbFnType technology_cb = nullptr;
  itfrStringCbFnType process_foundry_cb = nullptr;
  itfrDoubleCbFnType process_node_cb = nullptr;
  itfrStringCbFnType process_type_cb = nullptr;
  itfrDoubleCbFnType process_version_cb = nullptr;
  itfrStringCbFnType process_corner_cb = nullptr;
  itfrStringCbFnType reference_direction_cb = nullptr;
  itfrDoubleCbFnType global_temperature_cb = nullptr;
  itfrDoubleCbFnType background_er_cb = nullptr;
  itfrDoubleCbFnType half_node_scale_factor_cb = nullptr;
  itfrIntegerCbFnType use_si_density_cb = nullptr;
  itfrDoubleCbFnType drop_factor_lateral_spacing_cb = nullptr;
  itfrConductorCbFnType conductor_cb = nullptr;
  itfrDielectricCbFnType dielectric_cb = nullptr;
  itfrViaCbFnType via_cb = nullptr;
};

extern itfrCallBacks* itfCallbacks;

}  // namespace itf
