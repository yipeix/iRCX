// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu
#pragma once
#include <charconv>
#include <cstddef>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <string_view>

namespace ircx::detail {
inline bool explicitCrossingCoupling()
{
  static const bool enabled = [] {
    const char* mode = std::getenv("IRCX_CROSS_COUPLING");
    if (!mode || std::string_view(mode) == "ground") return false;
    if (std::string_view(mode) == "explicit") return true;
    throw std::invalid_argument("IRCX_CROSS_COUPLING must be ground or explicit");
  }();
  return enabled;
}

inline std::size_t crossingLayerOption(const char* name)
{
  const char* raw = std::getenv(name);
  if (!raw || !*raw) return 0;
  const std::string_view text(raw);
  std::size_t value = 0;
  const auto result = std::from_chars(text.data(), text.data() + text.size(), value);
  if (result.ec != std::errc{} || result.ptr != text.data() + text.size() || value > 6)
    throw std::invalid_argument(std::string(name) + " must be an integer in [0,6]");
  return value;
}

// Number of farther crossing layers enumerated per side beyond the nearest
// covering conductor.  0 (the default) keeps the historical single-layer
// behaviour bit for bit.
inline std::size_t crossLayerPairs()
{
  static const std::size_t limit = crossingLayerOption("IRCX_CROSS_LAYER_PAIRS");
  return limit;
}
// Experimental gate for the multi-table path, based on the difference between
// numbered lower/upper environment layers, not master-to-partner distance.
// 0 disables the gate: CROSS_COUPLING alone then selects ground or explicit CC.
// Grid fallback retains its existing explicit/ground policy independently.
inline std::size_t farCrossLayers()
{
  static const std::size_t limit = crossingLayerOption("IRCX_CROSS_FAR_LAYERS");
  return limit;
}
}  // namespace ircx::detail
