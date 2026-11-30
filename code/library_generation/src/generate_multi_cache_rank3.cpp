#include <omp.h>

#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <set>
#include <sstream>

#include "EtchGeometry.hpp"
#include "ItfBuilder.hpp"
#include "Solver2D.hpp"
#include "data/ProcessStack.hpp"
struct Job {
  std::string key, reason;
  std::size_t n;
  fdm::Conductors wires;
  std::vector<double> raw, caps;
};
int main(int argc, char** argv) {
  try {
    if (argc != 6) throw std::runtime_error("ITF requests output etch threads required");
    ircx::ItfBuilder builder;
    if (!builder.buildItf(argv[1])) throw std::runtime_error("ITF load failed");
    auto svc = builder.get_itf_service();
    auto layers = captab::routing_layers(*svc, false);
    field::Solver::set_dielectric_layer_list(captab::dielectric_layers(*svc));
    std::map<std::string, ConductorLayer> layer_map;
    for (const auto& layer : layers) layer_map.emplace(layer.get_name(), layer);
    std::map<std::string, std::vector<itf::itfiEtchVWS>> etches;
    for (auto* layer : svc->get_last_process_corner()->get_layers()->get_conductor_layers())
      if (!layer->get_layer_type()) {
        auto& applicable = etches[layer->get_name()];
        for (const auto& table : layer->get_etch_vws_list())
          if (table.get_title().find("RESISTIVE_ONLY") == std::string::npos)
            applicable.push_back(table);
      }
    std::ifstream in(argv[2]);
    if (!in) throw std::runtime_error("requests missing");
    std::vector<Job> jobs;
    for (std::string line; std::getline(in, line);) {
      std::istringstream s(line);
      std::string m, b, u;
      double dbu, w;
      int nl, nr;
      if (!(s >> m >> b >> u >> dbu >> w >> nl >> nr) || dbu <= 0 || w <= 0 || nl < 0 || nr < 0 ||
          nl > 3 || nr > 3)
        throw std::runtime_error("invalid request");
      const auto& layer = layer_map.at(m);
      Job j{line, "", std::size_t(nl + nr), {}, {}, {}};
      j.wires.emplace_back(-w / 2 / dbu, layer.get_btm(), w / 2 / dbu, layer.get_top());
      for (int i = 0; i < nl + nr; ++i) {
        double x0, x1;
        if (!(s >> x0 >> x1) || x0 >= x1) throw std::runtime_error("bad conductor bounds");
        j.wires.emplace_back(x0 / dbu, layer.get_btm(), x1 / dbu, layer.get_top());
      }
      s >> std::ws;
      if (!s.eof()) throw std::runtime_error("extra request fields");
      auto sorted = j.wires;
      std::sort(sorted.begin(), sorted.end(), [](auto a, auto b) { return a.getXl() < b.getXl(); });
      for (std::size_t i = 1; i < sorted.size(); ++i)
        if (sorted[i].getXl() <= sorted[i - 1].getXr())
          j.reason = "touching_or_overlapping_cross_sections";
      if (j.reason.empty() && std::string(argv[4]) == "1") try {
          for (const auto& table : etches.at(m))
            study::etchStep(j.wires,
                            [&](double a, double b) { return study::tableEtch(table, a, b); });
        } catch (const std::exception& e) {
          j.reason = e.what();
        }
      auto plane = [&](const std::string& name) {
        const auto& l = layer_map.at(name);
        j.wires.emplace_back(-50, l.get_btm(), 50, l.get_top());
      };
      if (b != "SUBSTRATE") plane(b);
      if (u != "-") plane(u);
      jobs.push_back(std::move(j));
    }
    const int threads = std::stoi(argv[5]);
#pragma omp parallel for num_threads(threads) schedule(dynamic)
    for (std::size_t i = 0; i < jobs.size(); ++i) {
      auto& j = jobs[i];
      if (!j.reason.empty()) continue;
      try {
        field::Solver solver;
        solver.set_conductor_list(j.wires);
        solver.set_observed_count(j.n + 1);
        j.raw = solver.run();
        double ground = j.raw.at(0);
        for (std::size_t k = 1; k <= j.n; ++k) ground += j.raw.at(k);
        j.caps.push_back(ground);
        for (std::size_t k = 1; k <= j.n; ++k) j.caps.push_back(-j.raw.at(k));
        for (double c : j.caps)
          if (!std::isfinite(c) || c < 0)
            throw std::runtime_error("nonpositive_Maxwell_coefficient");
      } catch (const std::exception& e) {
        j.reason = e.what();
        j.caps.clear();
      }
    }
    std::ofstream out(argv[3]), raw(std::string(argv[3]) + ".raw"),
        fail(std::string(argv[3]) + ".fallbacks");
    out << std::setprecision(17);
    raw << std::setprecision(17);
    std::size_t failures = 0;
    for (const auto& j : jobs) {
      out << j.key << '\t';
      raw << j.key << '\t';
      if (!j.reason.empty()) {
        out << 'F';
        fail << j.key << '\t' << j.reason << '\n';
        ++failures;
      } else
        for (double c : j.caps) out << c << ' ';
      out << '\n';
      for (double c : j.raw) raw << c << ' ';
      raw << '\n';
    }
    if (!out || !raw || !fail) throw std::runtime_error("output failure");
    std::cout << "requests " << jobs.size() << " fallback " << failures << '\n';
  } catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}
