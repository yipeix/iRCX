// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file NetEtchProfile.hh
 * @brief Per-net process variation intervals for extraction.
 */
#pragma once

#include <span>
#include <utility>
#include <vector>

#include "GroupPool.hh"
#include "Types.hh"

namespace ircx {

struct EdgeEtchInterval {
  Micron a0{0};  // interval start along the edge
  Micron a1{0};  // interval end along the edge

  Micron center{0};
  Micron width{0};

  Micron lo_spacing{kMaxMicron};
  Micron hi_spacing{kMaxMicron};

  Micron thickness{0};
  Micron height{0};
};

class NetEtchProfile {
 public:
  NetEtchProfile() = default;
  ~NetEtchProfile() = default;

  void appendEdgeIntervals(std::vector<EdgeEtchInterval> intervals) {
    edge_interval_groups_.append(std::move(intervals));
  }

  std::span<const EdgeEtchInterval> edgeIntervals(Size edge_idx) const {
    return edge_interval_groups_.items(edge_idx);
  }

  std::span<EdgeEtchInterval> edgeIntervals(Size edge_idx) {
    return edge_interval_groups_.items(edge_idx);
  }

  void clear() { edge_interval_groups_.clear(); }

 private:
  GroupPool<EdgeEtchInterval> edge_interval_groups_;
};

}  // namespace ircx
