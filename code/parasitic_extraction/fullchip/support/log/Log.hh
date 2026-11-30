// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu
#pragma once
#include <atomic>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <syncstream>
#include <utility>

namespace ircx::logging {
class Message {
 public:
  explicit Message(const char* level, bool fatal = false) : fatal_(fatal) {
    text_ << level << ": ";
  }
  ~Message() {
    std::osyncstream(std::cerr) << text_.str() << '\n';
    if (fatal_) std::abort();
  }
  template <typename T>
  Message& operator<<(T&& value) {
    text_ << std::forward<T>(value);
    return *this;
  }
  Message& operator<<(std::ostream& (*value)(std::ostream&)) {
    value(text_);
    return *this;
  }

 private:
  std::ostringstream text_;
  bool fatal_;
};
}  // namespace ircx::logging
#define LOG_INFO ::ircx::logging::Message("info")
#define LOG_WARNING ::ircx::logging::Message("warning")
#define LOG_ERROR ::ircx::logging::Message("error")
#define LOG_ERROR_IF(condition) \
  if (!(condition)) {           \
  } else                        \
    LOG_ERROR
#define LOG_FATAL_IF(condition) \
  if (!(condition)) {           \
  } else                        \
    ::ircx::logging::Message("fatal", true)
#define LOG_WARNING_EVERY_N(n)                      \
  if (!([] {                                        \
        static std::atomic<unsigned long> count{0}; \
        return count.fetch_add(1) % (n) == 0;       \
      }())) {                                       \
  } else                                            \
    LOG_WARNING
