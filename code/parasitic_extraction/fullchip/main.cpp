// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu
#include <omp.h>

#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>

#include "Extraction.hh"
#include "LayoutReader.hpp"
#include "RCXConfig.hh"
#include "RCXData.hh"
#include "Report.hh"
#include "Setup.hh"

int main(int argc, char** argv) {
  try {
    if (argc == 2 && std::string(argv[1]) == "--help") {
      std::cout << "Usage: ircx_extract --config CONFIG.json --layout LAYOUT.jsonl\n";
      return 0;
    }
    std::filesystem::path config, layout;
    for (int i = 1; i < argc; i += 2) {
      if (i + 1 == argc) throw std::runtime_error("missing argument value");
      const std::string key = argv[i];
      if (key == "--config")
        config = argv[i + 1];
      else if (key == "--layout")
        layout = argv[i + 1];
      else
        throw std::runtime_error("unknown argument: " + key);
    }
    if (config.empty() || layout.empty())
      throw std::runtime_error("--config and --layout are required");
    const char* mode = std::getenv("IRCX_MULTI_MODE");
    if (!mode || std::string(mode) != "prebuilt")
      throw std::runtime_error("IRCX_MULTI_MODE=prebuilt is required");
    for (const char* key : {"IRCX_PATTERN_TABLE", "IRCX_PATTERN_GRID"}) {
      const char* path = std::getenv(key);
      if (!path || !std::filesystem::is_regular_file(path))
        throw std::runtime_error(std::string("missing table: ") + key);
    }
    ircx::RCXData::getInst().reset();
    if (!ircx::Setup::initialize(config.string()))
      throw std::runtime_error("process initialization failed");
    ircx::readLayout(layout);
    omp_set_num_threads(ircx::RCXConfig::getInst().get_thread_count());
    if (!ircx::Extraction::run()) throw std::runtime_error("extraction failed");
    if (!ircx::Report::dumpSpef()) throw std::runtime_error("SPEF output failed");
    std::cout << "Extraction completed\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << "extraction: " << error.what() << '\n';
    return 1;
  }
}
