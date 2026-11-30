// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file itfrSettings.hpp
 * @brief Legacy ITF parser data structure implementation detail.
 */
#pragma once

namespace itf {

typedef void* itfiUserData;

class itfrSettings {
 public:
  // function
  static void reset();
  static void clear();

  // members
  itfiUserData user_data = nullptr;
};

extern itfrSettings* itfSettings;

}  // namespace itf
