// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file Report.cc
 * @brief iRCX report flow implementation.
 */
#include "Report.hh"

#include "PathUtils.hh"
#include "RCXConfig.hh"
#include "RCXData.hh"
#include "SpefDumper.hh"
#include "log/Log.hh"

namespace ircx {

auto Report::dumpSpef() -> bool {
  const std::string& output_dir = RCX_CONFIG_INST.get_output_dir();
  if (!path::ensureDir(output_dir, "output_dir")) {
    return false;
  }

  RCXData& data = RCX_DATA_INST;
  const auto& corner_data = data.get_corner_data();
  if (corner_data.empty()) {
    LOG_ERROR << "report spef failed: process corners not loaded.";
    return false;
  }

  SpefDumper dumper;
  dumper.set_spef_context(&data.get_spef_context());
  dumper.set_layout_data(&data.get_layout());
  dumper.set_topo_pool(&data.get_topo_pool());
  dumper.set_rc_table(&data.get_rc_table());
  dumper.set_corner_data(&corner_data);
  dumper.set_layer_table(&data.get_layer_table());
  if (!dumper.dump(output_dir)) {
    return false;
  }

  return true;
}

}  // namespace ircx
