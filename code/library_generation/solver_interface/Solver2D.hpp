// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu
#pragma once

#include "FDMConductor.hpp"
#include "FDMDielectricLayer.hpp"

namespace field {
// Process adapter only. No electrostatic numerical implementation is included.
// Set the dielectric stack once, before parallel characterization begins.
class Solver {
 public:
  static void set_dielectric_layer_list(const fdm::DielectricLayers& layers);
  void set_conductor_list(const fdm::Conductors& conductors);
  // The prefix is measured; remaining conductors join the grounded reference.
  void set_observed_count(std::size_t count);
  [[nodiscard]] std::vector<double> run() const;

 private:
  fdm::Conductors conductors_;
  std::size_t observed_count_ = 0;
};
}  // namespace field
