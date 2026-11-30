// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file Setup.hh
 * @brief iRCX setup flow entry points.
 */
#pragma once

#include "Types.hh"

namespace ircx {

class Setup {
 public:
  Setup() = delete;

  static auto initialize(const std::string& config) -> bool;
  static auto readCorner(const std::string& corner_name, F64 temperature, const char* itf_file,
                         const char* captab_file) -> bool;
  static auto readCorner(const std::string& corner_name, const char* itf_file,
                         const char* captab_file) -> bool;
  static auto readMapping(const char* mapping_file) -> bool;
};

}  // namespace ircx
