#pragma once

#include <vector>

namespace fdm {
constexpr double EPS0 = 8.854e-3;
class DielectricLayer {
 public:
  DielectricLayer() : _z0(0.), _z1(0.), _er(0.) {}
  DielectricLayer(double z0, double z1, double er) : _z0(z0), _z1(z1), _er(er) {}
  DielectricLayer(const DielectricLayer&) = default;
  ~DielectricLayer() = default;
  // setter
  void setZ0(double z0) { _z0 = z0; }
  void setZ1(double z1) { _z1 = z1; }
  void setEr(double er) { _er = er; }
  // getter
  double getZ0() { return _z0; }
  double getZ1() { return _z1; }
  double getEr() { return _er; }
  // operator compare
  bool operator<(const DielectricLayer& other) const {
    return _z0 != other._z0 ? _z0 < other._z0 : _z1 < other._z1;
  }
  bool operator>(const DielectricLayer& other) const { return other < *this; }
  bool operator<=(const DielectricLayer& other) const { return !(other < *this); }
  bool operator>=(const DielectricLayer& other) const { return !(*this < other); }
  bool operator==(const DielectricLayer& other) const {
    return _z0 == other._z0 && _z1 == other._z1 && _er == other._er;
  }
  bool operator!=(const DielectricLayer& other) const { return !(*this == other); }
  // operator copy
  DielectricLayer& operator=(const DielectricLayer& other) {
    _z0 = other._z0;
    _z1 = other._z1;
    _er = other._er;
    return *this;
  }

 private:
  double _z0;
  double _z1;
  double _er;
};  // DielectricLayer class

using DielectricLayers = std::vector<DielectricLayer>;
}  // namespace fdm