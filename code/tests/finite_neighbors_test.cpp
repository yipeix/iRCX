#include <cassert>
#include <iostream>

#include "FiniteNeighbors.hh"
using study::FiniteItem;
int main() {
  // Catches selection beyond an endpoint, input-order ties, and cross-layer deduplication.
  std::vector<FiniteItem> items{
      {0, 100, 1, 7, 2, -25, 25, 0., .2},
      {20, 60, 2, 8, 3, -25, 25, 0., .1},
      {40, 90, 3, 8, 3, -25, 25, 0., .1},   // same physical metal as 2 while both active
      {80, 120, 4, 7, 4, -25, 25, 0., .2},  // different layer, must count separately
  };
  auto a = study::finiteRuns(0, 130, items);
  const std::vector<std::int64_t> boundaries{0, 20, 60, 80, 90, 100, 120, 130};
  assert(a.size() == 7);
  const std::vector<std::size_t> ids{1, 2, 3, 3, 1, 4, study::noFiniteNeighbor};
  const std::vector<std::size_t> counts{1, 2, 2, 3, 2, 1, 0};
  for (std::size_t i = 0; i < a.size(); ++i) {
    assert(a[i].lo == boundaries[i] && a[i].hi == boundaries[i + 1]);
    assert(a[i].id == ids[i] && a[i].count == counts[i]);
  }
  std::reverse(items.begin(), items.end());
  auto b = study::finiteRuns(0, 130, items);
  assert(a == b);
  auto c = study::finiteRuns(10, 15, {});
  assert(c.size() == 1 && c[0].id == study::noFiniteNeighbor);
  assert(study::finiteRuns(10, 10, items).empty());
  std::cout << "finite interval tests passed\n";
}
