#pragma once

#include <vector>

#include "itfiVariationParam.hpp"

namespace ircx {

using namespace itf;

class IrcVariationParams {
 public:
  // Setter
  void add_variation_param(const itfiVariationParam&);

 private:
  // members
  std::vector<itfiVariationParam> _params;
};

}  // namespace ircx