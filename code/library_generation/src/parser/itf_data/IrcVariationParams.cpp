#include "IrcVariationParams.hpp"

namespace ircx {

void IrcVariationParams::add_variation_param(const itfiVariationParam& vp) {
  _params.push_back(vp);
}

}  // namespace ircx