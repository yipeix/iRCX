#pragma once

// Public call boundary only. No discretization, mesh, matrix or solver code.
#include <memory>
#include <vector>

#include "FDMConductor.hpp"
#include "FDMDielectricLayer.hpp"

namespace fdm {
class FDM2D {
 public:
  FDM2D();
  ~FDM2D();
  // setter
  static void set_dielectric_layer_list(const DielectricLayers& dielectric_layers);
  void set_conductor_list(const Conductors& conductors);
  // function
  std::vector<double> run();

 private:
  class Implement;
  std::unique_ptr<Implement> _implement;
};  // FDM2D class
}  // namespace fdm
