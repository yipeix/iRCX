#include <omp.h>

#include <atomic>
#include <iomanip>
#include <iostream>

#include "DirectPatternTable.hpp"
#include "FinitePatternTable.hpp"
#include "PatternCapacitanceTable.hpp"

template <class Library>
void run(const std::string& table, const std::string& input, const std::string& output, bool base) {
  Library library(table);
  std::ifstream in(input);
  if (!in) throw std::runtime_error("missing query input");
  std::vector<std::string> keys;
  for (std::string line; std::getline(in, line);) {
    auto key = line.substr(0, line.find('\t'));
    if (base) key = key.substr(0, key.find(" | "));
    keys.push_back(key);
  }
  std::vector<std::string> results(keys.size()), failures(keys.size());
#pragma omp parallel for schedule(dynamic)
  for (std::size_t i = 0; i < keys.size(); ++i) {
    try {
      auto result = library.query(keys[i]);
      if (static_cast<int>(result.status) != 0) throw std::runtime_error("unexpected fallback");
      std::ostringstream row;
      row << std::setprecision(17);
      for (double c : result.caps) row << c << ' ';
      results[i] = row.str();
    } catch (const std::exception& e) {
      failures[i] = e.what();
    }
  }
  std::size_t count = 0;
  for (std::size_t i = 0; i < keys.size(); ++i)
    if (!failures[i].empty()) {
      if (count++ < 10) std::cerr << i << " " << failures[i] << " " << keys[i] << '\n';
    }
  if (count) throw std::runtime_error(std::to_string(count) + " failed queries");
  std::ofstream out(output);
  for (const auto& row : results) out << row << '\n';
  if (!out) throw std::runtime_error("output failure");
  std::cout << "Queries completed: " << keys.size() << '\n';
}

int main(int argc, char** argv) {
  try {
    if (argc != 5) throw std::runtime_error("mode table queries output required");
    std::string mode = argv[1];
    if (mode == "ratio")
      run<finitecap::Library>(argv[2], argv[3], argv[4], false);
    else if (mode == "direct")
      run<directcap::Library>(argv[2], argv[3], argv[4], false);
    else if (mode == "base")
      run<captable::Library>(argv[2], argv[3], argv[4], true);
    else
      throw std::runtime_error("unknown representation");
  } catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}
