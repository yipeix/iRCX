// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>

#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <string>

#include "Solver2D.hpp"

extern char** environ;

namespace field {
namespace {
fdm::DielectricLayers dielectric_layers;

std::string required_env(const char* name) {
  const char* value = std::getenv(name);
  if (value == nullptr || *value == '\0') {
    throw std::runtime_error(std::string("No 2-D field solver configured: set ") + name +
                             " or use run.sh");
  }
  return value;
}

class RequestDirectory {
 public:
  RequestDirectory() {
    auto pattern = (std::filesystem::temp_directory_path() / "captab-request-XXXXXX").string();
    if (::mkdtemp(pattern.data()) == nullptr) {
      throw std::runtime_error("cannot create solver request directory");
    }
    path = pattern;
  }
  ~RequestDirectory() {
    std::error_code error;
    std::filesystem::remove_all(path, error);
  }
  RequestDirectory(const RequestDirectory&) = delete;
  RequestDirectory& operator=(const RequestDirectory&) = delete;
  std::filesystem::path path;
};
}  // namespace

void Solver::set_dielectric_layer_list(const fdm::DielectricLayers& layers) {
  static_cast<void>(required_env("CAPTAB_SOLVER_CONFIG"));
  dielectric_layers = layers;
}

void Solver::set_conductor_list(const fdm::Conductors& conductors) {
  conductors_ = conductors;
  observed_count_ = conductors.size();
}

void Solver::set_observed_count(std::size_t count) {
  if (count == 0 || count > conductors_.size()) {
    throw std::runtime_error("observed conductor count is outside the section");
  }
  observed_count_ = count;
}

std::vector<double> Solver::run() const {
  const auto config = required_env("CAPTAB_SOLVER_CONFIG");
  const auto adapter = required_env("CAPTAB_SOLVER_ADAPTER");
  const char* configured_python = std::getenv("CAPTAB_PYTHON");
  const std::string python = configured_python == nullptr ? "python3" : configured_python;
  RequestDirectory temporary;
  const auto request = (temporary.path / "request.json").string();
  const auto response = (temporary.path / "response.txt").string();
  {
    std::ofstream stream(request);
    stream << std::setprecision(17) << "{\"schema\":1,\"length_unit\":\"um\",\"dielectrics\":[";
    for (std::size_t i = 0; i < dielectric_layers.size(); ++i) {
      auto layer = dielectric_layers[i];
      if (i != 0) stream << ',';
      stream << '[' << layer.getZ0() << ',' << layer.getZ1() << ',' << layer.getEr() << ']';
    }
    stream << "],\"conductors\":[";
    for (std::size_t i = 0; i < conductors_.size(); ++i) {
      const auto& conductor = conductors_[i];
      if (i != 0) stream << ',';
      stream << '[' << conductor.getXl() << ',' << conductor.getZl() << ',' << conductor.getXr()
             << ',' << conductor.getZr() << ']';
    }
    stream << "],\"observed_count\":" << observed_count_ << "}\n";
    if (!stream) throw std::runtime_error("cannot write solver request");
  }
  std::vector<std::string> arguments{python,    "-B",    adapter,    "--config", config,
                                     "--input", request, "--output", response};
  std::vector<char*> argv;
  for (auto& argument : arguments) argv.push_back(argument.data());
  argv.push_back(nullptr);
  pid_t child = 0;
  if (posix_spawnp(&child, python.c_str(), nullptr, nullptr, argv.data(), environ) != 0) {
    throw std::runtime_error("cannot start the external solver adapter");
  }
  int status = 0;
  pid_t waited = 0;
  do {
    waited = waitpid(child, &status, 0);
  } while (waited < 0 && errno == EINTR);
  if (waited < 0 || !WIFEXITED(status) || WEXITSTATUS(status) != 0) {
    throw std::runtime_error("external solver failed; inspect retained case logs");
  }
  std::ifstream stream(response);
  std::vector<double> result;
  for (double value = 0; stream >> value;) {
    if (!std::isfinite(value)) throw std::runtime_error("nonfinite solver coefficient");
    result.push_back(value);
  }
  if (!stream.eof() || result.size() != observed_count_) {
    throw std::runtime_error("invalid external solver response length or format");
  }
  return result;
}
}  // namespace field
