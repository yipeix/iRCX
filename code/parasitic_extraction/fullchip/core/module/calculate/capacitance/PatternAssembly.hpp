#pragma once
namespace study {
inline double couplingWeight(bool consistent, int occupied_sides, bool special) {
  return consistent ? (special ? 1.0 : 0.5) : (occupied_sides == 2 ? 0.5 : 1.0);
}
inline double groundWeight(bool consistent, int occupied_sides, int same_sides) {
  if (consistent || occupied_sides == 0) return 1.0;
  return 1.0 - 0.5 * same_sides / occupied_sides;
}
}  // namespace study
