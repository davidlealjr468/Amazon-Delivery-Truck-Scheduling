#include "opt2_fast.hpp"

#include <algorithm>

// Reversing the stops m..n only changes two edges of the route:
//   before: (m-1)-(m) and (n)-(n+1)      after: (m-1)-(n) and (m)-(n+1)
// so a candidate is judged from 4 distances and the route is not copied.
// Same scan order and same rule as the plain opt2, so both end at the same length.

using std::reverse;
using std::vector;

int opt2_fast(vector<Address>& v) {
  int reversals = 0;
  bool improved = true;

  while (improved) {
    improved = false;
    for (int m = 1; m < (int)v.size() - 1; ++m) {
      for (int n = m + 1; n < (int)v.size() - 1; ++n) {
        double old_edges = v[m - 1].distance(v[m]) + v[n].distance(v[n + 1]);
        double new_edges = v[m - 1].distance(v[n]) + v[m].distance(v[n + 1]);
        if (new_edges < old_edges - 1e-12) {
          reverse(v.begin() + m, v.begin() + n + 1);
          improved = true;
          ++reversals;
        }
      }
    }
  }
  return reversals;
}

int opt2_fast(Route& route) {
  vector<Address> v = route.get_items();
  int reversals = opt2_fast(v);
  route.replace(v);
  return reversals;
}
