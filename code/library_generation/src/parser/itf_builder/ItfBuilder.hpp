#pragma once

#include <memory>
#include <string>

#include "ItfService.hpp"

namespace ircx {

class ItfBuilder {
 public:
  // Constructor
  ItfBuilder() = default;
  explicit ItfBuilder(const std::shared_ptr<ItfService>&);

  // Getter
  std::shared_ptr<ItfService> get_itf_service() const;

  // Function
  bool buildItf(const std::string&);

 private:
  // members
  std::shared_ptr<ItfService> _itf_service{std::make_shared<ItfService>()};
};

}  // namespace ircx
