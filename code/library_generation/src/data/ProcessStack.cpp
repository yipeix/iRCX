#include "data/ProcessStack.hpp"

#include <algorithm>
#include <stdexcept>

#include "IrcProcessCorner.hpp"

namespace captab {

std::vector<ConductorLayer> routing_layers(ircx::ItfService& service, bool scale_dimensions) {
  const auto corner = service.get_last_process_corner();
  if (!corner) throw std::runtime_error("no process corner loaded from ITF");
  corner->update_layers_height();
  const float scale = scale_dimensions ? corner->get_half_node_scale_factor() : 1.0F;
  if (scale <= 0.0F) throw std::runtime_error("half_node_scale_factor must be positive");

  std::vector<ConductorLayer> result;
  for (const auto& layer : corner->get_layers()->get_conductor_layers()) {
    if (layer->get_layer_type() != nullptr) continue;
    ConductorLayer conductor;
    conductor.set_name(layer->get_name());
    conductor.set_Smin(layer->get_smin() / scale);
    conductor.set_Wmin(layer->get_wmin() / scale);
    conductor.set_btm(layer->get_height());
    conductor.set_top(layer->get_height() + layer->get_layer_thickness());
    result.push_back(conductor);
  }
  std::reverse(result.begin(), result.end());
  return result;
}

fdm::DielectricLayers dielectric_layers(ircx::ItfService& service) {
  const auto corner = service.get_last_process_corner();
  if (!corner) throw std::runtime_error("no process corner loaded from ITF");
  fdm::DielectricLayers result;
  for (const auto& layer : corner->get_layers()->get_dielectric_layers()) {
    if (layer->get_thickness() != 0)
      result.emplace_back(layer->get_height(), layer->get_height() + layer->get_layer_thickness(),
                          layer->get_er());
  }
  return result;
}

}  // namespace captab
