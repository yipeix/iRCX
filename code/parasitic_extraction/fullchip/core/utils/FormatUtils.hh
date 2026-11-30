// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file FormatUtils.hh
 * @brief Numeric and XML formatting helpers.
 */
#pragma once

#include <cmath>
#include <iomanip>
#include <sstream>

#include "Types.hh"

namespace ircx {
namespace format {

inline auto fixed(F64 value, int precision = 3, std::string_view non_finite = "NA") -> std::string {
  if (!std::isfinite(value)) {
    return std::string{non_finite};
  }
  std::ostringstream oss;
  oss << std::fixed << std::setprecision(precision) << value;
  return oss.str();
}

inline auto percent(F64 value, int precision = 3,
                    std::string_view non_finite = "NA") -> std::string {
  if (!std::isfinite(value)) {
    return std::string{non_finite};
  }
  return fixed(value, precision, non_finite) + "%";
}

inline auto significant(F64 value, int digits = 3) -> std::string {
  if (!std::isfinite(value)) {
    return "NA";
  }
  std::ostringstream oss;
  oss << std::setprecision(digits) << value;
  return oss.str();
}

inline auto unitSymbol(std::string_view unit_name) -> std::string_view {
  const auto space = unit_name.rfind(' ');
  if (space == std::string_view::npos || space + 1 >= unit_name.size()) {
    return unit_name;
  }
  return unit_name.substr(space + 1);
}

inline auto withUnit(F64 value, std::string_view unit_name, int digits = 3) -> std::string {
  std::string result = significant(value, digits);
  if (!unit_name.empty()) {
    result += " ";
    result += unit_name;
  }
  return result;
}

inline auto escapeXml(std::string_view text) -> std::string {
  std::string escaped;
  escaped.reserve(text.size());
  for (char ch : text) {
    switch (ch) {
      case '&':
        escaped += "&amp;";
        break;
      case '<':
        escaped += "&lt;";
        break;
      case '>':
        escaped += "&gt;";
        break;
      case '"':
        escaped += "&quot;";
        break;
      case '\'':
        escaped += "&apos;";
        break;
      default:
        escaped.push_back(ch);
        break;
    }
  }
  return escaped;
}

}  // namespace format
}  // namespace ircx
