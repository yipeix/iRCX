#pragma once
#include <cmath>
#include <stdexcept>
#include <vector>

#include "FDMConductor.hpp"

namespace study {
struct Coefficients {
  double ground, left, right;
};

inline fdm::Conductors geometry(double width, double left, double right, double neighbor_width,
                                double min_spacing, double bottom, double top, double dummy_ratio) {
  if (!(width > 0 && neighbor_width > 0 && min_spacing > 0 && top > bottom))
    throw std::invalid_argument("invalid conductor geometry");
  fdm::Conductors wires;
  wires.emplace_back(-width / 2, bottom, width / 2, top);
  if (left >= 0)
    wires.emplace_back(-width / 2 - left - neighbor_width, bottom, -width / 2 - left, top);
  if (right >= 0)
    wires.emplace_back(width / 2 + right, bottom, width / 2 + right + neighbor_width, top);
  if (dummy_ratio >= 0) {
    if (left >= 0) {
      double edge = -width / 2 - left - neighbor_width - min_spacing * dummy_ratio;
      wires.emplace_back(edge - neighbor_width, bottom, edge, top);
    }
    if (right >= 0) {
      double edge = width / 2 + right + neighbor_width + min_spacing * dummy_ratio;
      wires.emplace_back(edge, bottom, edge + neighbor_width, top);
    }
  }
  return wires;
}

inline Coefficients coefficients(const std::vector<double>& row, bool left, bool right) {
  if (row.size() < 1 + static_cast<unsigned>(left) + static_cast<unsigned>(right))
    throw std::invalid_argument("incomplete Maxwell row");
  for (double v : row)
    if (!std::isfinite(v)) throw std::runtime_error("nonfinite Maxwell coefficient");
  Coefficients c{row[0], 0., 0.};
  unsigned i = 1;
  if (left) {
    c.left = -row[i];
    c.ground += row[i++];
  }
  if (right) {
    c.right = -row[i];
    c.ground += row[i];
  }
  if (c.ground < -1e-8 || c.left < -1e-8 || c.right < -1e-8)
    throw std::runtime_error("nonphysical reduced capacitances");
  return c;
}
}  // namespace study
