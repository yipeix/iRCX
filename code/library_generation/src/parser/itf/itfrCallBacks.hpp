#pragma once

#include "itfrReader.hpp"

namespace itf {

class itfrCallBacks {
 public:
  // constructor
  itfrCallBacks();

  // function
  static void reset();

  // members
  itfrStringCbFnType technologyCb;
  itfrStringCbFnType process_foundryCb;
  itfrIntegerCbFnType process_nodeCb;
  itfrStringCbFnType process_typeCb;
  itfrDoubleCbFnType process_versionCb;
  itfrStringCbFnType process_cornerCb;
  itfrStringCbFnType reference_directionCb;
  itfrDoubleCbFnType global_temperatureCb;
  itfrDoubleCbFnType background_erCb;
  itfrDoubleCbFnType half_node_scale_factorCb;
  itfrIntegerCbFnType use_si_densityCb;
  itfrDoubleCbFnType drop_factor_lateral_spacingCb;
  itfrConductorCbFnType conductorCb;
  itfrDielectricCbFnType dielectricCb;
  itfrViaCbFnType viaCb;
  itfrVariationParamCbFnType variationCb;
};

extern itfrCallBacks* itfCallbacks;

}  // namespace itf
