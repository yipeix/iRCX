// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu
/**
 * @file NetEnvironment.hh
 * @brief Per-net neighboring geometry environment intervals.
 */
#pragma once

#include <span>
#include <memory>
#include <utility>
#include <vector>

#include "GroupPool.hh"
#include "Types.hh"

namespace ircx {

inline constexpr F32 kDefaultWindowUm = 2;
inline constexpr F32 kDefaultBucketUm = 5;

class TopoEdge;

struct CrossPartner {
  const TopoEdge* edge;
  F64 fraction;
  // Equal bounds mean a constant fraction (physical-interval mode). Pixel
  // owners carry bounds so identity changes never split coefficient lookups.
  Dbu a0{0}, a1{0};
};
using CrossFragments = std::shared_ptr<const std::vector<CrossPartner>>;

// One additional crossing-layer pair for a span beyond the nearest covering
// conductor on each side.  The nearest pair owns the whole span; a farther
// layer only owns the share of the master width that every nearer conductor
// leaves uncovered, so a nearer layer that shields the target width removes the
// farther layer entirely and no capacitance is counted twice.
struct CrossLayerPair {
  Size abv_layer{0};  // absolute layer; 0 = none
  Size blw_layer{0};  // absolute layer; 0 = SUBSTRATE
  const TopoEdge* abv_edge{nullptr};
  const TopoEdge* blw_edge{nullptr};
  F64 weight{0.0};    // unshielded width fraction, filled during assembly
  bool operator==(const CrossLayerPair&) const = default;
};

struct CrossOverlapSub {
  Dbu a0{0};
  Dbu a1{0};
  Size abv_layer{0};  // absolute layer; 0 = none
  Size blw_layer{0};  // absolute layer; 0 = SUBSTRATE
  const TopoEdge* abv_edge{nullptr};  // stable in the queried topology pool
  const TopoEdge* blw_edge{nullptr};
  // Usually one owner. Allocate only for multiple owners across the master's
  // width or along a pixel interval; clipped intervals share the list.
  CrossFragments abv_fragments;
  CrossFragments blw_fragments;
  // Farther layer pairs (nearest-below x farther-above and vice versa). Empty
  // unless IRCX_CROSS_LAYER_PAIRS enables enumeration.
  std::vector<CrossLayerPair> far_pairs;
  // Parallel (face-to-face) conductor pairs on other layers: the same-orientation
  // neighbour set that the lateral query never looks at.  These always leave the
  // master as inter-net coupling; weights carry the shielding-priority share.
  std::vector<CrossLayerPair> stack_pairs;
};

struct DiagCoupSub {
  Dbu a0{0};
  Dbu a1{0};
  const TopoEdge* neighbor{nullptr};
  Dbu dist{0};         // center-to-center, fixed direction, dbu
  I16 layer_delta{0};  // target layer = this_edge.layer + layer_delta
};

struct EdgeEnvironmentInterval {
  Dbu a0{0};
  Dbu a1{0};

  Dbu lo_spacing{kMaxDbu};  // center-to-center; kMaxDbu = no neighbor
  Dbu hi_spacing{kMaxDbu};

  const TopoEdge* lo_adjacent{nullptr};
  const TopoEdge* hi_adjacent{nullptr};

  std::vector<CrossOverlapSub> cross_segs;
  std::vector<DiagCoupSub> diag_segs;
};

class NetEnvironment
{
 public:
  NetEnvironment() = default;
  ~NetEnvironment() = default;

  void appendEdgeIntervals(std::vector<EdgeEnvironmentInterval> intervals)
  {
    edge_interval_groups_.append(std::move(intervals));
  }

  std::span<const EdgeEnvironmentInterval> edgeIntervals(Size edge_idx) const
  {
    return edge_interval_groups_.items(edge_idx);
  }

  void clear()
  {
    edge_interval_groups_.clear();
  }

 private:
  GroupPool<EdgeEnvironmentInterval> edge_interval_groups_;
};

}  // namespace ircx
