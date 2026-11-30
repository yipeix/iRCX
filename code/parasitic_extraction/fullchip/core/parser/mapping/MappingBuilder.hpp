// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file MappingBuilder.hpp
 * @brief RCX design-to-process layer mapping reader.
 */
#pragma once

#include <string>
#include <unordered_map>

namespace ircx {
namespace parser {

class MappingBuilder {
 public:
  MappingBuilder() = default;
  ~MappingBuilder() = default;

  const std::unordered_map<std::string, std::string>& get_design_to_process_layer_names() const {
    return design_to_process_layer_names_;
  }
  const std::unordered_map<std::string, std::string>& get_process_to_design_layer_names() const {
    return process_to_design_layer_names_;
  }

  void clear();
  bool read(const std::string& mappingPath);

 private:
  std::unordered_map<std::string, std::string> design_to_process_layer_names_;
  std::unordered_map<std::string, std::string> process_to_design_layer_names_;
};

}  // namespace parser
}  // namespace ircx
