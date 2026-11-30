#include "itfrCallBacks.hpp"

namespace itf {

itfrCallBacks* itfCallbacks = nullptr;

itfrCallBacks::itfrCallBacks()
    : technologyCb(nullptr),
      process_foundryCb(nullptr),
      process_nodeCb(0),
      process_typeCb(nullptr),
      process_versionCb(0),
      process_cornerCb(nullptr),
      reference_directionCb(nullptr),
      global_temperatureCb(nullptr),
      background_erCb(nullptr),
      half_node_scale_factorCb(nullptr),
      use_si_densityCb(nullptr),
      drop_factor_lateral_spacingCb(nullptr),
      conductorCb(nullptr),
      dielectricCb(nullptr),
      viaCb(nullptr),
      variationCb(nullptr) {}

void itfrCallBacks::reset() {
  if (itfCallbacks) {
    delete itfCallbacks;
  }

  itfCallbacks = new itfrCallBacks();
}

}  // namespace itf
