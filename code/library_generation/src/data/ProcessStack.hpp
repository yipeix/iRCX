#pragma once

#include <vector>

#include "FDMDielectricLayer.hpp"
#include "ItfService.hpp"
#include "model/PatternModel.hpp"

namespace captab {

std::vector<ConductorLayer> routing_layers(ircx::ItfService& service, bool scale_dimensions);
fdm::DielectricLayers dielectric_layers(ircx::ItfService& service);

}  // namespace captab
