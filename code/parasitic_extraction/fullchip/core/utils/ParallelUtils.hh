// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file ParallelUtils.hh
 * @brief Shared OpenMP thread-count helpers for iRCX tools.
 */
#pragma once

#include <omp.h>

#include <algorithm>
#include <limits>

#include "Types.hh"

namespace ircx {
namespace parallel {

inline auto cappedWorkItems(Size work_items) -> int {
  constexpr auto max_int = static_cast<Size>(std::numeric_limits<int>::max());
  return work_items > max_int ? std::numeric_limits<int>::max() : static_cast<int>(work_items);
}

inline auto threadCount(Size work_items, int requested_threads) -> int {
  if (work_items == 0) {
    return 1;
  }

  int threads = requested_threads > 0 ? requested_threads : 1;
  threads = std::min(threads, omp_get_max_threads());
  return std::min(threads, cappedWorkItems(work_items));
}

inline auto threadCount(Size work_items) -> int {
  return threadCount(work_items, omp_get_max_threads());
}

inline auto requestedThreadCount(Size work_items, int requested_threads) -> int {
  if (work_items == 0) {
    return 1;
  }

  const int threads = requested_threads > 0 ? requested_threads : 1;
  return std::min(threads, cappedWorkItems(work_items));
}

}  // namespace parallel
}  // namespace ircx
