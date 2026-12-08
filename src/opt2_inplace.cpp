#include "opt2_inplace.hpp"

// Opt2 for the linked list: reverse, measure, undo if worse. The vector version of this is
// Route::opt2, which does the same steps, so list_vs_vector compares the two.
int opt2_inplace(LinkedAddressList& route) {
  int reversals = 0;
  bool improved = true;

  while (improved) {
    improved = false;
    for (int m = 1; m < route.size() - 1; ++m) {
      for (int n = m + 1; n < route.size() - 1; ++n) {
        double before = route.length();
        route.reverse_range(m, n + 1);
        if (route.length() < before - 1e-12) {
          improved = true;
          ++reversals;
        } else {
          route.reverse_range(m, n + 1); // not better, so put it back
        }
      }
    }
  }
  return reversals;
}
