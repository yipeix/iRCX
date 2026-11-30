#include "ItfBuilder.hpp"

#include "ItfRead.hpp"

namespace ircx {

ItfBuilder::ItfBuilder(const std::shared_ptr<ItfService>& itf_service)
    : _itf_service(itf_service) {}

std::shared_ptr<ItfService> ItfBuilder::get_itf_service() const { return _itf_service; }

bool ItfBuilder::buildItf(const std::string& fname) {
  auto itf_read = std::make_shared<ItfRead>(_itf_service);
  return itf_read->createDb(fname);
}

}  // namespace ircx
