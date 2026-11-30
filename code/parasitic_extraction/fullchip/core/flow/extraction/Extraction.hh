// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file Extraction.hh
 * @brief iRCX extraction flow entry points.
 */
#pragma once

#include "Types.hh"

namespace ircx {

class Extraction {
 public:
  Extraction() = delete;

  static auto run() -> bool;
  static auto runFromTopology() -> bool;

 private:
  static auto buildTopology() -> bool;
  static auto buildEnvironment() -> bool;
  static auto buildProcessVariation() -> bool;
  static auto calculateParasitics() -> bool;
};

}  // namespace ircx
