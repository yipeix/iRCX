#pragma once

#include <vector>

namespace fdm {
class Conductor {
 public:
  Conductor() : _xl(0), _yl(0), _zl(0), _xr(0), _yr(0), _zr(0) {}
  Conductor(double xl, double zl, double xr, double zr)
      : _xl(xl), _yl(0), _zl(zl), _xr(xr), _yr(0), _zr(zr) {}  // 2D
  Conductor(double xl, double yl, double zl, double xr, double yr, double zr)
      : _xl(xl), _yl(yl), _zl(zl), _xr(xr), _yr(yr), _zr(zr) {}  // 3D
  Conductor(const Conductor&) = default;
  ~Conductor() = default;
  //
  void setXl(double xl) { _xl = xl; }
  void setYl(double yl) { _yl = yl; }
  void setZl(double zl) { _zl = zl; }
  void setXr(double xr) { _xr = xr; }
  void setYr(double yr) { _yr = yr; }
  void setZr(double zr) { _zr = zr; }
  double getXl() const { return _xl; }
  double getYl() const { return _yl; }
  double getZl() const { return _zl; }
  double getXr() const { return _xr; }
  double getYr() const { return _yr; }
  double getZr() const { return _zr; }
  // operator copy
  Conductor& operator=(const Conductor& other) {
    _xl = other._xl;
    _yl = other._yl;
    _zl = other._zl;
    _xr = other._xr;
    _yr = other._yr;
    _zr = other._zr;
    return *this;
  }

 private:
  double _xl;
  double _yl;
  double _zl;
  double _xr;
  double _yr;
  double _zr;
};  // Conductor class

using Conductors = std::vector<Conductor>;
}  // namespace fdm