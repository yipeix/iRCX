// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file itfrData.cpp
 * @brief Legacy ITF parser data structure implementation detail.
 */
#include "itfrData.hpp"

#include <memory>

namespace itf {
namespace {

std::unique_ptr<itfrData> itfDataOwner;

}  // namespace

itfrData* itfData = nullptr;

itfrData::itfrData()
    : itf_file(),
      log_file(nullptr),

      process_name(),
      process_foundry(),
      process_node(0),
      process_type(),
      process_version(0),
      process_corner(),
      reference_direction(),
      global_temperature(25.f),
      background_er(1.f),
      half_node_scale_factor(1.f),
      drop_factor_lateral_spacing(.5f),

      dielectric(),
      conductor(),
      via(),

      use_si_density(0),
      has_open_log_file(0),
      has_global_temperature(0),
      has_background_er(0),
      has_half_node_scale_factor(0),
      has_use_si_density(0),
      has_drop_factor_lateral_spacing(0) {}

itfrData::~itfrData() {
  log_file = nullptr;  // not release here
}

void itfrData::reset() {
  itfDataOwner = std::make_unique<itfrData>();
  itfData = itfDataOwner.get();
}

void itfrData::clear() {
  itfDataOwner.reset();
  itfData = nullptr;
}

void itfrData::initRead() {}

}  // namespace itf
