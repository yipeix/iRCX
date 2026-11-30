// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file ItfBuilder.hpp
 * @brief ITF builder facade.
 */
#pragma once

#include <optional>
#include <vector>

#include "ProcessCorner.hpp"
#include "Types.hh"

namespace ircx {

class ItfBuilder {
 public:
  ItfBuilder() = default;
  ~ItfBuilder() = default;

  ProcessCorner* get_last_process_corner();
  const ProcessCorner* get_last_process_corner() const;

  std::vector<ProcessCorner> takeProcessCorners();
  std::optional<ProcessCorner> takeLastProcessCorner();

  bool build(const std::string&);

  const ProcessCorner* findProcessCorner(const std::string&) const;

 private:
  void addProcessCorner(ProcessCorner);

  std::vector<ProcessCorner> _process_corners;
};

}  // namespace ircx
