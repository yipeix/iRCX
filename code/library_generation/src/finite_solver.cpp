#include <omp.h>

#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>

#include "EtchGeometry.hpp"
#include "ItfBuilder.hpp"
#include "Solver2D.hpp"
#include "data/ProcessStack.hpp"

struct Job {
  std::string key, reason;
  std::size_t lateral = 0;
  fdm::Conductors base, finite;
  std::vector<double> baseline, absolute, ratios;
};

static std::vector<double> solve(const fdm::Conductors& wires, std::size_t neighbors) {
  field::Solver solver;
  solver.set_conductor_list(wires);
  solver.set_observed_count(neighbors + 1);
  const auto raw = solver.run();
  double ground = raw.at(0);
  for (std::size_t i = 1; i <= neighbors; ++i) ground += raw.at(i);
  std::vector<double> caps{ground};
  for (std::size_t i = 1; i <= neighbors; ++i) caps.push_back(-raw.at(i));
  for (double c : caps)
    if (!std::isfinite(c) || c < 0) throw std::runtime_error("invalid Maxwell coefficient");
  return caps;
}

int main(int argc, char** argv) {
  try {
    if (argc != 6) throw std::runtime_error("ITF synthetic-samples output etch threads required");
    ircx::ItfBuilder builder;
    if (!builder.buildItf(argv[1])) throw std::runtime_error("ITF load failed");
    auto svc = builder.get_itf_service();
    const auto layers = captab::routing_layers(*svc, false);
    field::Solver::set_dielectric_layer_list(captab::dielectric_layers(*svc));
    std::map<std::string, ConductorLayer> layer_map;
    std::map<std::string, std::size_t> rank;
    for (const auto& l : layers) {
      rank[l.get_name()] = rank.size();
      layer_map.emplace(l.get_name(), l);
    }
    std::map<std::string, std::vector<itf::itfiEtchVWS>> etches;
    for (auto* l : svc->get_last_process_corner()->get_layers()->get_conductor_layers())
      if (!l->get_layer_type()) {
        auto& e = etches[l->get_name()];
        for (const auto& t : l->get_etch_vws_list())
          if (t.get_title().find("RESISTIVE_ONLY") == std::string::npos) e.push_back(t);
      }
    auto etch = [&](fdm::Conductors& wires, const std::string& name) {
      if (std::string(argv[4]) == "1")
        for (const auto& t : etches.at(name))
          study::etchStep(wires, [&](double w, double g) { return study::tableEtch(t, w, g); });
    };
    std::ifstream in(argv[2]);
    if (!in) throw std::runtime_error("samples missing");
    std::vector<Job> jobs;
    for (std::string line; std::getline(in, line);) {
      std::istringstream s(line);
      std::string m, b, u, bar, v;
      double dbu, w, vu, a, c;
      int nl, nr;
      if (!(s >> m >> b >> u >> dbu >> w >> nl >> nr) || dbu <= 0 || w <= 0 || nl < 0 || nl > 3 ||
          nr < 0 || nr > 3)
        throw std::runtime_error("invalid section");
      const auto& l = layer_map.at(m);
      Job j;
      j.key = line;
      j.lateral = nl + nr;
      j.base.emplace_back(-w / 2 / dbu, l.get_btm(), w / 2 / dbu, l.get_top());
      for (int i = 0; i < nl + nr; ++i) {
        double x0, x1;
        if (!(s >> x0 >> x1) || x0 >= x1) throw std::runtime_error("invalid neighbor");
        j.base.emplace_back(x0 / dbu, l.get_btm(), x1 / dbu, l.get_top());
      }
      if (!(s >> bar >> v >> vu >> a >> c) || bar != "|" || vu <= 0 || a >= c)
        throw std::runtime_error("invalid finite conductor");
      s >> std::ws;
      if (!s.eof()) throw std::runtime_error("extra fields");
      const auto mr = rank.at(m), vr = rank.at(v);
      if (std::max(mr, vr) - std::min(mr, vr) != 1 ||
          (b != "SUBSTRATE" && rank.at(b) >= std::min(mr, vr)) ||
          (u != "-" && rank.at(u) <= std::max(mr, vr)))
        throw std::runtime_error("finite conductor outside adjacent-layer context");
      try {
        etch(j.base, m);
        const auto& vl = layer_map.at(v);
        fdm::Conductors other;
        other.emplace_back(a / vu, vl.get_btm(), c / vu, vl.get_top());
        etch(other, v);
        j.finite = j.base;
        j.finite.push_back(other.front());
        auto plane = [&](const std::string& name) {
          const auto& p = layer_map.at(name);
          j.base.emplace_back(-50, p.get_btm(), 50, p.get_top());
          j.finite.emplace_back(-50, p.get_btm(), 50, p.get_top());
        };
        if (b != "SUBSTRATE") plane(b);
        if (u != "-") plane(u);
      } catch (const std::exception& e) {
        j.reason = e.what();
      }
      jobs.push_back(std::move(j));
    }
    const int threads = std::stoi(argv[5]);
#pragma omp parallel for num_threads(threads) schedule(dynamic)
    for (std::size_t i = 0; i < jobs.size(); ++i) {
      auto& j = jobs[i];
      if (!j.reason.empty()) continue;
      try {
        j.baseline = solve(j.base, j.lateral);
        j.absolute = solve(j.finite, j.lateral + 1);
        for (std::size_t k = 0; k < j.baseline.size(); ++k) {
          if (j.baseline[k] < 1e-18) {
            if (j.absolute[k] > 1e-16) throw std::runtime_error("invalid near-zero baseline");
            j.ratios.push_back(1.);
          } else
            j.ratios.push_back(std::clamp(j.absolute[k] / j.baseline[k], 0., 1.));
        }
        j.ratios.push_back(j.absolute.back());
      } catch (const std::exception& e) {
        j.reason = e.what();
        j.ratios.clear();
      }
    }
    std::ofstream out(argv[3]), base(std::string(argv[3]) + ".base"),
        absolute(std::string(argv[3]) + ".absolute"), fail(std::string(argv[3]) + ".fallbacks");
    out << std::setprecision(17);
    base << std::setprecision(17);
    absolute << std::setprecision(17);
    std::size_t failures = 0;
    for (const auto& j : jobs) {
      out << j.key << '\t';
      base << j.key << '\t';
      absolute << j.key << '\t';
      if (!j.reason.empty()) {
        out << 'F';
        fail << j.key << '\t' << j.reason << '\n';
        ++failures;
      } else
        for (double x : j.ratios) out << x << ' ';
      for (double x : j.baseline) base << x << ' ';
      for (double x : j.absolute) absolute << x << ' ';
      out << '\n';
      base << '\n';
      absolute << '\n';
    }
    if (!out || !base || !absolute || !fail) throw std::runtime_error("output failed");
    std::cout << "sections " << jobs.size() << " fallbacks " << failures << '\n';
    return failures ? 2 : 0;
  } catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}
