// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file MappingBuilder.cpp
 * @brief RCX layer mapping reader implementation.
 */
#include "MappingBuilder.hpp"

#include <fstream>
#include <sstream>

#include "log/Log.hh"

namespace ircx {
namespace parser {

void MappingBuilder::clear() {
  design_to_process_layer_names_.clear();
  process_to_design_layer_names_.clear();
}

bool MappingBuilder::read(const std::string& mappingPath) {
  clear();

  std::ifstream mappingFile(mappingPath);
  if (!mappingFile.is_open()) {
    LOG_ERROR << "Failed to open RCX mapping file: " << mappingPath;
    return false;
  }

  std::string line;
  while (std::getline(mappingFile, line)) {
    std::string designLayerName;
    std::string processLayerName;
    if (std::istringstream(line) >> designLayerName >> processLayerName) {
      design_to_process_layer_names_[designLayerName] = processLayerName;
      process_to_design_layer_names_[processLayerName] = designLayerName;
    }
  }

  return true;
}

}  // namespace parser
}  // namespace ircx
