#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>

#include "ItfBuilder.hpp"
#include "data/ProcessStack.hpp"

int main(int argc, char** argv) {
  try {
    if (argc != 3) throw std::runtime_error("expected ITF and output path");
    ircx::ItfBuilder builder;
    if (!builder.buildItf(argv[1])) throw std::runtime_error("cannot read ITF");
    auto service = builder.get_itf_service();
    const auto layers = captab::routing_layers(*service, false);
    std::ofstream out(argv[2]);
    out << std::setprecision(17) << "IRCX_PROCESS_V1\n";
    for (const auto& l : layers)
      out << "L " << l.get_name() << ' ' << l.get_Wmin() << ' ' << l.get_Smin() << ' '
          << l.get_btm() << ' ' << l.get_top() << '\n';
    for (auto* layer : service->get_last_process_corner()->get_layers()->get_conductor_layers()) {
      if (layer->get_layer_type() != nullptr) continue;
      for (const auto& t : layer->get_etch_vws_list()) {
        if (t.get_title().find("RESISTIVE_ONLY") != std::string::npos) continue;
        const auto& w = t.get_rows();
        const auto& s = t.get_cols();
        out << "E " << layer->get_name() << ' ' << w.size() << ' ' << s.size();
        for (auto v : w) out << ' ' << v;
        for (auto v : s) out << ' ' << v;
        for (std::size_t i = 0; i < w.size(); ++i)
          for (std::size_t j = 0; j < s.size(); ++j) {
            auto value = t.query(i, j);
            if (!value) throw std::runtime_error("incomplete etch table");
            out << ' ' << *value;
          }
        out << '\n';
      }
    }
    if (!out) throw std::runtime_error("process export failed");
  } catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}
