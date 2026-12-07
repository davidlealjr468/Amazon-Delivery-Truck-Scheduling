#include "opt2_inplace.hpp"

// The vector version.
int opt2_inplace(AddressList& route) {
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

// Exactly the same code again for the linked list. (Yes this is copy paste. A template would
// fix that but it would not make the program any clearer.)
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
