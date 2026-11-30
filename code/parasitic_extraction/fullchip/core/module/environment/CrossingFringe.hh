// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu
#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <stdexcept>
#include <string_view>

namespace ircx::detail {

struct CrossingLayerGeometry {
  double minimum_width_um;
  double bottom_um;
  double top_um;
  bool operator==(const CrossingLayerGeometry&) const = default;
};

inline bool processCrossExtensionRequested() {
  const char* mode=std::getenv("IRCX_CROSS_EXTENSION");
  return mode && (std::string_view(mode)=="process_edge" || std::string_view(mode)=="process_fringe");
}

inline void validateCrossingLayer(const CrossingLayerGeometry& layer) {
  if(!std::isfinite(layer.minimum_width_um) || layer.minimum_width_um<=0 ||
     !std::isfinite(layer.bottom_um) || !std::isfinite(layer.top_um) ||
     layer.top_um<=layer.bottom_um)
    throw std::invalid_argument("invalid crossing process layer geometry");
}

// Experimental effective-interval model; the physical metal is not widened.
// The process WMIN sets an edge scale; half the surface gap bounds it in
// closely spaced layers. No target-layout or reference-capacitance fitting.
inline std::int64_t crossingFringeDbu(const CrossingLayerGeometry& target,
                                    const CrossingLayerGeometry& crossing,
                                    std::int64_t dbu_per_micron) {
  validateCrossingLayer(target);
  validateCrossingLayer(crossing);
  if(dbu_per_micron<=0)
    throw std::invalid_argument("crossing extension requires positive DBU scale");
  const double gap=std::max(crossing.bottom_um-target.top_um,
                            target.bottom_um-crossing.top_um);
  if(!std::isfinite(gap) || gap<=0)
    throw std::invalid_argument("crossing layers require a positive surface gap");
  const double margin=std::min(crossing.minimum_width_um,gap*.5)*dbu_per_micron;
  if(!std::isfinite(margin) || margin>std::numeric_limits<std::int32_t>::max())
    throw std::invalid_argument("crossing extension exceeds DBU range");
  return std::llround(margin);
}

} // namespace ircx::detail
