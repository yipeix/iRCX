#include <omp.h>

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "EtchGeometry.hpp"
#include "ItfBuilder.hpp"
#include "PatternGeometry.hpp"
#include "Solver2D.hpp"
#include "data/ProcessStack.hpp"

struct Job {
  std::string master, bottom, top;
  double width, left, right;
  fdm::Conductors wires;
  std::vector<double> raw;
  study::Coefficients c{};
};

std::vector<double> numbers(const std::string& value) {
  std::vector<double> r;
  std::istringstream stream(value);
  for (std::string s; std::getline(stream, s, ',');) {
    auto v = std::stod(s);
    if (!(v > 0) || !std::isfinite(v)) throw std::runtime_error("invalid sampling coordinate");
    if (!r.empty() && v <= r.back()) throw std::runtime_error("samples must increase");
    r.push_back(v);
  }
  if (r.empty()) throw std::runtime_error("empty samples");
  return r;
}

int main(int argc, char** argv) {
  try {
    std::map<std::string, std::string> options{
        {"--family", "sym"},       {"--dummy", "-1"},   {"--etch", "0"},
        {"--physical-scale", "1"}, {"--plane", "100"},  {"--scaled", "0"},
        {"--threads", "32"},       {"--width-map", ""}, {"--ratios", "1,1.5,2,3,4,6,8,12,24,48"},
        {"--widths", "1"}};
    if ((argc - 1) % 2) throw std::runtime_error("expected option/value pairs");
    for (int i = 1; i < argc; i += 2) {
      std::string key = argv[i];
      if (!options.count(key) && key != "--out" && key != "--itf")
        throw std::runtime_error("unknown option");
      options[key] = argv[i + 1];
    }
    if (!options.count("--out") || !options.count("--itf"))
      throw std::runtime_error("--out and --itf required");
    const bool grid = options["--family"] == "grid";
    if (!grid && options["--family"] != "sym")
      throw std::runtime_error("family must be sym or grid");
    const double plane = std::stod(options["--plane"]), dummy = std::stod(options["--dummy"]);
    const int threads = std::stoi(options["--threads"]);
    if (!(plane > 0) || threads < 1 || threads > 128)
      throw std::runtime_error("invalid plane/threads");
    const auto ratios = numbers(options["--ratios"]), widths = numbers(options["--widths"]);
    if (!grid && widths.size() != 1)
      throw std::runtime_error("legacy symmetric format has no width axis");
    ircx::ItfBuilder builder;
    if (!builder.buildItf(options["--itf"])) throw std::runtime_error("ITF load failed");
    auto service = builder.get_itf_service();
    auto layers = captab::routing_layers(*service, options["--scaled"] == "1");
    std::map<std::string, double> nominal_widths;
    if (!options["--width-map"].empty()) {
      std::ifstream file(options["--width-map"]);
      if (!file) throw std::runtime_error("cannot open width map");
      for (std::string line; std::getline(file, line);) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream row(line);
        std::string name, extra;
        double width;
        if (!(row >> name >> width) || (row >> extra) || !std::isfinite(width) || width <= 0 ||
            !nominal_widths.emplace(name, width).second)
          throw std::runtime_error("invalid width map row");
      }
      for (const auto& layer : layers)
        if (!nominal_widths.count(layer.get_name()))
          throw std::runtime_error("width map missing layer " + layer.get_name());
    }
    field::Solver::set_dielectric_layer_list(captab::dielectric_layers(*service));
    const double physical_scale = std::stod(options["--physical-scale"]);
    if (!(physical_scale > 0 && physical_scale <= 1))
      throw std::runtime_error("invalid physical scale");
    std::map<std::string, std::vector<itf::itfiEtchVWS>> etches;
    for (auto* layer : service->get_last_process_corner()->get_layers()->get_conductor_layers()) {
      if (layer->get_layer_type() != nullptr) continue;
      for (const auto& table : layer->get_etch_vws_list()) {
        std::cerr << layer->get_name() << " etch title=" << table.get_title()
                  << " rows=" << table.get_rows().size() << " cols=" << table.get_cols().size()
                  << "\n";
        if (table.get_title().find("RESISTIVE_ONLY") == std::string::npos)
          etches[layer->get_name()].push_back(table);
      }
    }
    std::vector<Job> jobs;
    for (int m = 0; m < static_cast<int>(layers.size()); ++m) {
      for (int b = -1; b < m; ++b) {
        for (int u = m; u < static_cast<int>(layers.size()); ++u) {
          const auto& layer = layers[m];
          const double nominal_width =
              nominal_widths.empty() ? layer.get_Wmin() : nominal_widths.at(layer.get_name());
          for (auto width_ratio : widths) {
            std::vector<double> axis;
            if (grid) axis.push_back(-1);
            for (auto ratio : ratios) axis.push_back(ratio * layer.get_Smin());
            for (auto left : axis) {
              for (auto right : (grid ? axis : std::vector<double>{left})) {
                Job job{layer.get_name(),
                        b < 0 ? "SUBSTRATE" : layers[b].get_name(),
                        u == m ? "-" : layers[u].get_name(),
                        nominal_width * width_ratio,
                        left,
                        right,
                        {},
                        {},
                        {}};
                job.wires = study::geometry(job.width, left, right, nominal_width, layer.get_Smin(),
                                            layer.get_btm(), layer.get_top(), dummy);
                for (auto& wire : job.wires) {
                  wire.setXl(wire.getXl() * physical_scale);
                  wire.setXr(wire.getXr() * physical_scale);
                }
                if (options["--etch"] == "1") {
                  for (const auto& table : etches.at(layer.get_name()))
                    study::etchStep(job.wires, [&](double w, double s) {
                      return study::tableEtch(table, w, s);
                    });
                }
                auto add_plane = [&](int index) {
                  job.wires.emplace_back(-plane / 2, layers[index].get_btm(), plane / 2,
                                         layers[index].get_top());
                };
                if (b >= 0) add_plane(b);
                if (u != m) add_plane(u);
                jobs.push_back(std::move(job));
              }
            }
          }
        }
      }
    }
    const auto start = std::chrono::steady_clock::now();
    std::cerr << "Solving " << jobs.size() << " patterns with " << threads << " workers\n";
    std::string failure;
#pragma omp parallel for num_threads(threads) schedule(dynamic)
    for (std::size_t i = 0; i < jobs.size(); ++i) {
      try {
        auto& j = jobs[i];
        field::Solver solver;
        solver.set_conductor_list(j.wires);
        solver.set_observed_count(1 + (j.left >= 0) + (j.right >= 0));
        j.raw = solver.run();
        j.c = study::coefficients(j.raw, j.left >= 0, j.right >= 0);
        j.c.ground *= physical_scale;
        j.c.left *= physical_scale;
        j.c.right *= physical_scale;
        for (const double coefficient : {j.c.ground, j.c.left, j.c.right}) {
          if (!std::isfinite(coefficient) || coefficient < 0) {
            throw std::runtime_error("invalid reduced fallback coefficient");
          }
        }
      } catch (const std::exception& e) {
#pragma omp critical
        {
          if (failure.empty()) failure = e.what();
        }
      }
    }
    if (!failure.empty()) throw std::runtime_error(failure);
    // Do not publish a partial calibration table on solver failure.
    std::ofstream out(options["--out"]), raw(options["--out"] + ".raw"),
        geo(options["--out"] + ".geometry");
    geo << std::setprecision(17);
    if (!out || !raw || !geo) throw std::runtime_error("cannot open outputs");
    out << std::setprecision(12);
    raw << std::setprecision(17);
    std::string last;
    for (const auto& j : jobs) {
      std::ostringstream head;
      if (grid)
        head << "P " << j.master << ' ' << j.bottom << ' ' << j.top << ' ' << std::setprecision(12)
             << j.width;
      else {
        head << (j.top == "-" ? "A " : "B ") << j.master << " OVER " << j.bottom;
        if (j.top != "-") head << " UNDER " << j.top;
      }
      if (head.str() != last) {
        last = head.str();
        out << last << '\n';
      }
      if (grid)
        out << j.left << ' ' << j.right << ' ' << j.c.ground << ' ' << j.c.left << ' ' << j.c.right
            << '\n';
      else
        out << j.left << ' ' << j.c.left << ' ' << j.c.ground / 2 << '\n';
      raw << j.master << ' ' << j.bottom << ' ' << j.top << ' ' << j.width << ' ' << j.left << ' '
          << j.right;
      for (auto c : j.raw) raw << ' ' << c;
      raw << '\n';
      geo << j.master << ' ' << j.bottom << ' ' << j.top << ' ' << j.width << ' ' << j.left << ' '
          << j.right;
      for (const auto& w : j.wires)
        geo << ' ' << w.getXl() << ' ' << w.getZl() << ' ' << w.getXr() << ' ' << w.getZr();
      geo << '\n';
    }
    if (!out || !raw || !geo) throw std::runtime_error("output write failed");
    std::cerr << "Solved " << jobs.size() << " patterns in "
              << std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count()
              << " s\n";
  } catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}
