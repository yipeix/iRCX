#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>

#include "Solver2D.hpp"
int main(int argc, char** argv) {
  try {
    if (argc != 2) throw std::runtime_error("geometry input required");
    std::ifstream in(argv[1]);
    if (!in) throw std::runtime_error("geometry input unavailable");
    size_t nd, nc;
    in >> nd;
    fdm::DielectricLayers ds;
    for (size_t i = 0; i < nd; ++i) {
      double a, b, e;
      in >> a >> b >> e;
      if (!(a < b && e > 0)) throw std::runtime_error("invalid dielectric");
      ds.emplace_back(a, b, e);
    }
    in >> nc;
    fdm::Conductors cs;
    for (size_t i = 0; i < nc; ++i) {
      double a, b, c, d;
      in >> a >> b >> c >> d;
      if (!(a < c && b < d)) throw std::runtime_error("invalid conductor");
      cs.emplace_back(a, b, c, d);
    }
    if (!in) throw std::runtime_error("incomplete input");
    field::Solver::set_dielectric_layer_list(ds);
    field::Solver solver;
    solver.set_conductor_list(cs);
    auto t = std::chrono::steady_clock::now();
    auto caps = solver.run();
    double elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - t).count();
    std::cout << std::setprecision(17) << "{\"solver_wall_s\":" << elapsed
              << ",\"maxwell_ff_per_um\":[";
    for (size_t i = 0; i < caps.size(); ++i) {
      if (i) std::cout << ',';
      std::cout << caps[i];
    }
    std::cout << "]}\n";
  } catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}
