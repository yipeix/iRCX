#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "FDMConductor.hpp"
#include "magic_enum/magic_enum.hpp"

enum Pattern {
  P010,
  P110,
  P011,
  P111,
  P210,
  P012,
  P212,
  P020,
  P120,
  P021,
  P121,
  P220,
  P022,
  P222,
  A0,
  A1,
  A2,
  A3,
  B0,
  B1,
  B2,
  B3,
  A,
  B,
  OVER,
  UNDER,
  OVER_UNDER,
  DIAGUNDER,
  None
};

class ConductorLayer {
 public:
  void set_btm(float value) { btm_ = value; }
  void set_top(float value) { top_ = value; }
  void set_Wmin(float value) { min_width_ = value; }
  void set_Smin(float value) { min_spacing_ = value; }
  void set_name(std::string value) { name_ = std::move(value); }

  float get_btm() const { return btm_; }
  float get_top() const { return top_; }
  float get_Wmin() const { return min_width_; }
  float get_Smin() const { return min_spacing_; }
  const std::string& get_name() const { return name_; }

 private:
  float btm_ = 0.0F;
  float top_ = 0.0F;
  float min_width_ = 0.0F;
  float min_spacing_ = 0.0F;
  std::string name_;
};

struct PatternPackage {
  Pattern pattern = None;
  fdm::Conductors conductor_list;
  std::vector<float> dist_list;
  std::string layers_string;
  std::uint64_t global_index = 0;
  double wire_length = 0.0;
  std::vector<double> cap_list;
};

inline std::string_view pattern_to_string(Pattern pattern) {
  return magic_enum::enum_name(pattern);
}
