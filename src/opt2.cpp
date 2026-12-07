#include "opt2.hpp"

bool opt2(Route& route) {
  bool any_change = false;
  bool improved = true;

  while (improved) {
    improved = false;
    for (int m = 1; m < route.size() - 1; ++m) {
      for (int n = m + 1; n < route.size() - 1; ++n) {
        // copy the whole route for every candidate, this is the slow part
        Route candidate = route;
        candidate.reverse_range(m, n + 1);
        if (candidate.length() < route.length() - 1e-12) {
          route = candidate;
          improved = true;
          any_change = true;
        }
      }
    }
  }
  return any_change;
}
