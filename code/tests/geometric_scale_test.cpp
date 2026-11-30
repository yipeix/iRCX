#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>

#include "GeometricCouplingScale.hpp"

// Independent one-dimensional midpoint quadrature of the positive kernel.
long double reference(long double wa, long double wb, long double d, long double h) {
  if (wa > wb) std::swap(wa, wb);
  constexpr int n = 200000;
  long double sum = 0;
  for (int i = 0; i < n; ++i) {
    const auto x = wa * ((i + .5L) / n - .5L), a = (d - wb / 2 - x) / h, b = (d + wb / 2 - x) / h;
    sum += std::atan2(wb / h, 1 + a * b);
  }
  return sum * wa / (n * std::acos(-1.L) * h);
}
void check(double wa, double wb, double d, double h) {
  const double a = finitecap::geometricCouplingScale(wa, wb, d, h);
  const double b = finitecap::geometricCouplingScale(wb, wa, -d, h);
  const auto r = reference(wa, wb, d, h);
  assert(std::isfinite(a) && a > 0);
  assert(std::abs(a - b) <= 1e-12 * a);
  assert(std::abs(a - r) <= 1e-8 * r);
}
int main() {
  for (double a : {.0225, .05, .4, 2., 8.})
    for (double b : {.0225, .05, .4, 2., 8.})
      for (double h : {.085, .5, 2.})
        for (double d : {0., .03, .4, 8., 16.}) check(a, b, d, h);
  check(1e-10, 3e-10, 8., .085);
  check(1e-140, 3e-140, 8., .085);
  check(.05, 1e8, .2, .085);
  const double plane = finitecap::geometricCouplingScale(.05, 1e8, .2, .085);
  assert(std::abs(plane / (.05 / .085) - 1) < 1e-8);
  const double original = finitecap::geometricCouplingScale(.05, .2, .3, .1);
  const double rescaled = finitecap::geometricCouplingScale(50, 200, 300, 100);
  assert(std::abs(original - rescaled) < 1e-14 * original);
  for (double w : {0., -1.}) {
    bool caught = false;
    try {
      finitecap::geometricCouplingScale(w, .1, 0., .1);
    } catch (const std::invalid_argument&) {
      caught = true;
    }
    assert(caught);
  }
  std::cout << "geometric scale checks passed\n";
}
