// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file itfrSettings.cpp
 * @brief Legacy ITF parser data structure implementation detail.
 */
#include "itfrSettings.hpp"

#include <memory>

namespace itf {
namespace {

std::unique_ptr<itfrSettings> itfSettingsOwner;

}  // namespace

itfrSettings* itfSettings = nullptr;

void itfrSettings::reset() {
  itfSettingsOwner = std::make_unique<itfrSettings>();
  itfSettings = itfSettingsOwner.get();
}

void itfrSettings::clear() {
  itfSettingsOwner.reset();
  itfSettings = nullptr;
}

}  // namespace itf
