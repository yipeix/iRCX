#include "IrcProcessCorner.hpp"

#include <string.h>

#include <iomanip>

#include "magic_enum/magic_enum.hpp"

namespace ircx {

std::string IrcProcessCorner::get_technology() const { return _technology; }

double IrcProcessCorner::get_global_temperature() const { return _global_temperature; }

double IrcProcessCorner::get_background_er() const { return _background_er; }

double IrcProcessCorner::get_half_node_scale_factor() const { return _half_node_scale_factor; }

bool IrcProcessCorner::get_use_si_density() const { return _use_si_density; }

double IrcProcessCorner::get_drop_factor_lateral_spacing() const {
  return _drop_factor_lateral_spacing;
}

std::shared_ptr<IrcLayers> IrcProcessCorner::get_layers() const { return _layers; }

std::shared_ptr<IrcVariationParams> IrcProcessCorner::get_variation_params() const {
  return _variation_params;
}

void IrcProcessCorner::set_technology(const std::string& v) { _technology = v; }
void IrcProcessCorner::set_global_temperature(double v) { _global_temperature = v; }
void IrcProcessCorner::set_background_er(double v) { _background_er = v; }
void IrcProcessCorner::set_half_node_scale_factor(double v) { _half_node_scale_factor = v; }
void IrcProcessCorner::set_use_si_density(bool v) { _use_si_density = v; }
void IrcProcessCorner::set_drop_factor_lateral_spacing(double v) {
  _drop_factor_lateral_spacing = v;
}

// @param name_order_map itf layer name -> layer order
void IrcProcessCorner::set_layers_map(const std::map<std::string, uint8_t>& name_order_map) {
  for (const auto& [name, layer_order] : name_order_map) {
    auto layer = _layers->find_layer(name);
    if (layer) {
      layer->set_order(layer_order);
    }
  }
}

void IrcProcessCorner::update_layers_height() {
  std::vector<IrcLayer*> stack_layers;
  for (auto layer : _layers->get_layers()) {
    if (layer->get_type() == IrcLayerType::kVia) continue;
    stack_layers.push_back(layer);
  }
  std::sort(stack_layers.begin(), stack_layers.end(),
            [](IrcLayer* high, IrcLayer* low) { return high->get_id() > low->get_id(); });

  IrcLayerDielectric* last_diel = nullptr;
  for (auto layer : stack_layers) {
    switch (layer->get_type()) {
      case IrcLayerType::kConductor:
        update_conductor_layer_height(dynamic_cast<IrcLayerConductor*>(layer), last_diel);
        break;
      case IrcLayerType::kDielectric:
        update_dielectric_layer_height(last_diel, dynamic_cast<IrcLayerDielectric*>(layer));
        last_diel = dynamic_cast<IrcLayerDielectric*>(layer);
        break;
      default:
        std::cout << "Unhandled layer type: " << magic_enum::enum_name(layer->get_type())
                  << std::endl;
        break;
    }
  }

  // via layer
  for (auto via : _layers->get_via_layers()) {
    auto bot = _layers->find_layer(via->get_from());
    if (bot) {
      via->set_height(bot->get_height() + bot->get_layer_thickness());
    } else if (strncasecmp("SUBSTRATE", via->get_from(), 9)) {
      std::cout << "fail to find layer: " << via->get_from() << std::endl;
    }

    auto top = _layers->find_layer(via->get_to());
    if (top) {
      via->set_top_height(top->get_height());
    } else {
      std::cout << "fail to find layer: " << via->get_to() << std::endl;
    }
  }

  // debug
  // show_layers();
}

void IrcProcessCorner::update_dielectric_layer_height(IrcLayerDielectric* last_diel,
                                                      IrcLayerDielectric* cur_diel) {
  if (!cur_diel) return;

  if (cur_diel->has_associated_conductor()) {
    auto cdt = _layers->find_conductor_layer(cur_diel->get_associated_conductor());
    if (cdt) {
      cur_diel->set_height(cdt->get_height());
    }
  } else if (cur_diel->has_measured_from()) {
    auto layer = _layers->find_layer(cur_diel->get_measured_from());
    if (layer) {
      cur_diel->set_height(layer->get_height() + layer->get_layer_thickness());
    } else if (strncasecmp("TOP_OF_CHIP", cur_diel->get_measured_from(), 11) == 0 && last_diel) {
      cur_diel->set_height(last_diel->get_height() + last_diel->get_layer_thickness());
    }
  } else if (last_diel) {
    cur_diel->set_height(last_diel->get_height() + last_diel->get_layer_thickness());
  } else if (_layers->is_lowermost_diel(cur_diel->get_id())) {
    return;
  } else {
    std::cout << "fail to update layer height at: " << cur_diel->get_name() << std::endl;
  }
}

void IrcProcessCorner::update_conductor_layer_height(IrcLayerConductor* cdt,
                                                     IrcLayerDielectric* last_diel) {
  if (!cdt) return;

  char* measured = cdt->get_measured_from();
  IrcLayerDielectric* diel = nullptr;
  if (measured) {
    diel = _layers->find_diel(measured);
  } else {
    diel = last_diel;
  }

  if (diel) {
    cdt->set_height(diel->get_height() + diel->get_thickness());
  } else {
    std::cout << "fail to find diel, cdt_id = " << std::to_string(cdt->get_id()) << std::endl;
  }
}

void IrcProcessCorner::show_layers() {
  auto show_er = [](IrcLayer* layer) -> std::string {
    if (layer->get_type() != IrcLayerType::kDielectric)
      return "";
    else
      return "| " + std::to_string(dynamic_cast<IrcLayerDielectric*>(layer)->get_er());
  };
  auto show_layer_type = [](IrcLayer* layer) -> std::string_view {
    return magic_enum::enum_name(layer->get_type());
  };
  std::cout << "  layer type   | layer name               | height | thickness | ER" << std::endl;
  for (auto layer : _layers->get_layers()) {
    std::cout << std::left << std::setw(15) << show_layer_type(layer) << "| " << std::left
              << std::setw(25) << layer->get_name() << "| " << std::setw(7) << layer->get_height()
              << "| " << std::setw(10) << layer->get_layer_thickness() << show_er(layer) << ""
              << std::endl;
  }
}

}  // namespace ircx