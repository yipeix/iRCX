#include <iostream>
#include <stdexcept>

#include "Solver2D.hpp"

int main() {
  try {
    field::Solver::set_dielectric_layer_list({});
  } catch (const std::runtime_error& error) {
    std::cout << error.what() << '\n';
    return 0;
  }
  std::cerr << "Missing solver silently accepted characterization\n";
  return 1;
}
