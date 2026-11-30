// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu
#pragma once
#include <chrono>
#include <string>
#include <utility>

#include "log/Log.hh"

namespace ircx {
class StageLog {
 public:
  explicit StageLog(std::string stage)
      : stage_(std::move(stage)), start_(std::chrono::steady_clock::now()) {
    LOG_INFO << stage_ << " begin";
  }
  ~StageLog() {
    LOG_INFO << stage_ << " end: " << (success_ ? "success" : "failed") << "; "
             << std::chrono::duration<double>(std::chrono::steady_clock::now() - start_).count()
             << " s";
  }
  void set_success(bool value = true) { success_ = value; }

 private:
  std::string stage_;
  std::chrono::steady_clock::time_point start_;
  bool success_{false};
};
struct StageLogOptions {
  bool profile{false};
};
template <typename Func>
bool runStage(std::string stage, Func&& function, StageLogOptions = {}) {
  StageLog log(std::move(stage));
  const bool result = std::forward<Func>(function)();
  log.set_success(result);
  return result;
}
}  // namespace ircx
