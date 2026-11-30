// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file Report.hh
 * @brief iRCX report flow entry point.
 */
#pragma once

namespace ircx {

class Report {
 public:
  Report() = delete;

  static auto dumpSpef() -> bool;
};

}  // namespace ircx
