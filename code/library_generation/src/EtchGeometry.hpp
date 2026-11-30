#pragma once
#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <tuple>

#include "FDMConductor.hpp"
namespace study {
template <class Lookup>
void etchStep(fdm::Conductors& wires, Lookup lookup) {
  std::vector<std::size_t> order(wires.size());
  std::iota(order.begin(), order.end(), 0);
  std::sort(order.begin(), order.end(),
            [&](auto a, auto b) { return wires[a].getXl() < wires[b].getXl(); });
  auto next = wires;
  for (std::size_t i = 0; i < order.size(); ++i) {
    const auto& w = wires[order[i]];
    const double l =
        i ? w.getXl() - wires[order[i - 1]].getXr() : std::numeric_limits<double>::infinity();
    const double r = i + 1 < order.size() ? wires[order[i + 1]].getXl() - w.getXr()
                                          : std::numeric_limits<double>::infinity();
    const double width = w.getXr() - w.getXl();
    const double xl = w.getXl() + lookup(width, l), xr = w.getXr() - lookup(width, r);
    if (!std::isfinite(xl) || !std::isfinite(xr) || xr <= xl)
      throw std::runtime_error("etch collapses conductor");
    next[order[i]].setXl(xl);
    next[order[i]].setXr(xr);
  }
  for (std::size_t i = 1; i < order.size(); ++i)
    if (next[order[i]].getXl() <= next[order[i - 1]].getXr())
      throw std::runtime_error("etch shorts conductors");
  wires = std::move(next);
}
template <class Table>
double tableEtch(const Table& table, double width, double spacing) {
  const auto& w = table.get_rows();
  const auto& s = table.get_cols();
  if (w.empty() || s.empty()) throw std::runtime_error("empty etch table");
  auto bound = [](const auto& axis, double x) {
    auto h = std::lower_bound(axis.begin(), axis.end(), x);
    std::size_t hi = h == axis.end() ? axis.size() - 1 : h - axis.begin();
    std::size_t lo = (hi == 0 || x >= axis.back()) ? hi : hi - 1;
    double t = lo == hi ? 0. : (x - axis[lo]) / (axis[hi] - axis[lo]);
    return std::tuple{lo, hi, t};
  };
  auto [w0, w1, tw] = bound(w, width);
  auto [s0, s1, ts] = bound(s, spacing);
  auto at = [&](auto i, auto j) {
    auto v = table.query(i, j);
    if (!v) throw std::runtime_error("incomplete etch table");
    return double(*v);
  };
  return std::lerp(std::lerp(at(w0, s0), at(w0, s1), ts), std::lerp(at(w1, s0), at(w1, s1), ts),
                   tw);
}
}  // namespace study
