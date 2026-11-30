#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "IrcLayer.hpp"
#include "IrcVariationParams.hpp"

namespace ircx {

class IrcProcessCorner {
 public:
  // Getter
  std::string get_technology() const;
  double get_global_temperature() const;
  double get_background_er() const;
  double get_half_node_scale_factor() const;
  bool get_use_si_density() const;
  double get_drop_factor_lateral_spacing() const;
  std::shared_ptr<IrcLayers> get_layers() const;
  std::shared_ptr<IrcVariationParams> get_variation_params() const;

  // Setter
  void set_technology(const std::string&);
  void set_global_temperature(double);
  void set_background_er(double);
  void set_half_node_scale_factor(double);
  void set_use_si_density(bool);
  void set_drop_factor_lateral_spacing(double);
  void set_layers_map(const std::map<std::string, uint8_t>&);

  // Function
  void update_layers_height();
  void show_layers();

 private:
  // Function
  void update_dielectric_layer_height(IrcLayerDielectric*, IrcLayerDielectric*);
  void update_conductor_layer_height(IrcLayerConductor*, IrcLayerDielectric*);

  // Members
  std::string _technology;
  double _global_temperature{25.0};
  double _background_er{1.0};
  double _half_node_scale_factor{1.0};
  bool _use_si_density{false};
  double _drop_factor_lateral_spacing{0.5};
  std::shared_ptr<IrcLayers> _layers{std::make_shared<IrcLayers>()};
  std::shared_ptr<IrcVariationParams> _variation_params{std::make_shared<IrcVariationParams>()};
};

}  // namespace ircx