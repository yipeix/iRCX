#include <cassert>
#include <filesystem>
#include <iostream>

#include "FinitePatternTable.hpp"

int main(int argc, char** argv) {
  assert(argc == 2);
  const std::string path = argv[1];
  {
    std::ofstream f(path);
    f << "IRCX_FINITE_TABLE_V1\n8 3\nM1 .05 .05 .05 .2 .3 0\nM2 .05 .05 .05 .4 .5 0\nM3 .05 .05 "
         ".05 .6 .7 0\n3\n";
    f << "M1 SUBSTRATE - 1000 50 1 2 -175 -125 75 125 175 225 | M2 1000 -15 35\t.8 .6 .4 .2 .03\n";
    f << "M1 SUBSTRATE - 1000 50 0 0 | M2 1000 -25 25\t.8 .03\n";
    f << "M1 SUBSTRATE - 1000 50 0 0 | M2 1000 175 225\t.9 .01\nEND\n";
  }
  finitecap::Library lib(path);
  auto a = lib.query("M1 SUBSTRATE - 1000 50 1 2 -175 -125 75 125 175 225 | M2 1000 -15 35");
  const std::vector<double> want{.8, .6, .4, .2, .03};
  assert(a.caps == want);
  auto b = lib.query("M1 SUBSTRATE - 1000 50 2 1 -125 -75 -225 -175 125 175 | M2 1000 -35 15");
  const std::vector<double> mirror{.8, .4, .2, .6, .03};
  assert(b.caps == mirror);
  auto c = lib.query("M1 SUBSTRATE - 1000 50 0 0 | M2 1000 75 125");
  assert(c.status == finitecap::Status::ok && c.caps.size() == 2);
  assert(c.caps[0] >= .8 && c.caps[0] <= .9 && c.caps[1] >= .01 && c.caps[1] <= .03);
  auto d = lib.query("M1 SUBSTRATE - 1000 50 0 0 | M2 1000 -125 -75");
  assert(d.caps == c.caps);
  assert(lib.query("M1 SUBSTRATE M2 1000 50 0 0 | M2 1000 -25 25").status ==
         finitecap::Status::domain_fallback);
  assert(lib.query("M1 SUBSTRATE - 1000 50 0 0 | M3 1000 -25 25").status ==
         finitecap::Status::domain_fallback);
  assert(lib.query("M1 SUBSTRATE - 1000 50 0 0 | M2 1000 9000 9050").status ==
         finitecap::Status::domain_fallback);
  assert(lib.query("M1 SUBSTRATE - 1000 50 0 0 | M2 0 -25 25").status ==
         finitecap::Status::geometry_fallback);
  std::filesystem::remove(path);
  std::cout << "finite table tests passed\n";
}
