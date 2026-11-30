#pragma once
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace finitecap {
// A dimensionless geometry normalizer, not a capacitance formula. It is the
// positive double integral of 1/[pi*(h*h+(x-y)*(x-y))] over two wire widths.
// Field-solved coefficients retain their units after dividing/multiplying by it.
inline double geometricCouplingScale(double wa, double wb, double offset, double h) {
  if (!std::isfinite(wa) || !std::isfinite(wb) || !std::isfinite(offset) || !std::isfinite(h) ||
      wa <= 0 || wb <= 0 || h <= 0)
    throw std::invalid_argument("invalid finite coupling geometry");
  const long double a = std::min(wa, wb) / static_cast<long double>(h);
  const long double b = std::max(wa, wb) / static_cast<long double>(h);
  const long double d = std::abs(static_cast<long double>(offset) / h), pi = std::acos(-1.L);
  auto primitive = [](long double t) { return t * std::atan(t) - .5L * std::log1p(t * t); };
  const long double f1 = primitive(d + (a + b) / 2), f2 = primitive(d + (b - a) / 2);
  const long double f3 = primitive(d + (a - b) / 2), f4 = primitive(d - (a + b) / 2);
  long double value = (f1 - f2 - f3 + f4) / pi;
  const long double magnitude = (std::abs(f1) + std::abs(f2) + std::abs(f3) + std::abs(f4)) / pi;
  if (value <= 1e-8L * magnitude) {
    // Cancellation occurs when the integrated width is small relative to the
    // separation or the other width. Positive Gauss quadrature of the shorter
    // interval avoids subtracting nearly equal primitives in these cases.
    constexpr long double x[] = {.18343464249564980494L, .52553240991632898582L,
                                 .79666647741362673959L, .96028985649753623168L};
    constexpr long double w[] = {.36268378337836198297L, .31370664587788728734L,
                                 .22238103445337447054L, .10122853629037625915L};
    value = 0;
    for (int i = 0; i < 4; ++i)
      for (int sign : {-1, 1}) {
        const long double c = d - sign * x[i] * a / 2;
        value += w[i] * std::atan2(b, 1 + (c - b / 2) * (c + b / 2));
      }
    value *= a / (2 * pi);
  }
  const double result = static_cast<double>(value);
  if (!std::isfinite(result) || result <= 0)
    throw std::runtime_error("finite coupling scale outside numerical range");
  return result;
}
}  // namespace finitecap
