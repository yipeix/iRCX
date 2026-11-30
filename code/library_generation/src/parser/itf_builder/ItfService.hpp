#pragma once

#include <memory>
#include <vector>

#include "IrcProcessCorner.hpp"

namespace ircx {

class ItfService {
 public:
  // Getter
  std::vector<std::shared_ptr<IrcProcessCorner>>& get_process_corners() { return _process_corners; }
  std::shared_ptr<IrcProcessCorner> get_last_process_corner();

  // Setter
  void add_process_corner(const std::shared_ptr<IrcProcessCorner>&);

  // Function
  std::shared_ptr<IrcProcessCorner> find_process_corner(const std::string&) const;

 private:
  std::vector<std::shared_ptr<IrcProcessCorner>> _process_corners;
};

//////// inline /////////

inline void ItfService::add_process_corner(const std::shared_ptr<IrcProcessCorner>& c) {
  if (c) _process_corners.push_back(c);
}

inline std::shared_ptr<IrcProcessCorner> ItfService::find_process_corner(
    const std::string& process_name) const {
  for (auto c : _process_corners) {
    if (c->get_technology() == process_name) return c;
  }

  return nullptr;
}

inline std::shared_ptr<IrcProcessCorner> ItfService::get_last_process_corner() {
  return _process_corners.size() ? _process_corners.back() : nullptr;
}

}  // namespace ircx