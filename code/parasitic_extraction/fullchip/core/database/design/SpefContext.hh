// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file SpefContext.hh
 * @brief SPEF name-map and cell metadata.
 */
#pragma once

#include <map>
#include <string>
#include <vector>

#include "Types.hh"

namespace ircx {

// SpefContext
//
// SPEF output metadata: compressed name tables and instance-to-cell mapping.
// Previously stored inside Database; now a standalone value type populated
// by the layout adapter.
//
struct SpefContext {
  void clear() {
    net_names.clear();
    port_names.clear();
    port_io.clear();
    instance_names.clear();
    instance_to_cell.clear();
  }

  // Ordered lists for SPEF *NAME_MAP output.
  // Index 0 = first entry; SPEF IDs start at *1.
  std::vector<std::string> net_names;
  std::vector<std::string> port_names;
  std::vector<char> port_io;
  std::vector<std::string> instance_names;

  // instance name → cell name (for *CELL entries)
  std::map<std::string, std::string> instance_to_cell;
};

}  // namespace ircx
