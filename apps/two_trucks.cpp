// B6 demo: the figure 52.3 example from the chapter, and what each option does to it.
#include "multi_route.hpp"
#include "route.hpp"

#include <print>

using std::println;
using std::string;
using std::vector;

Route make_route(const vector<Address>& stops) {
  Route r;
  for (int i = 0; i < (int)stops.size(); ++i) {
    r.add_address(stops[i]);
  }
  return r;
}

int main() {
  vector<Address> s1;
  s1.push_back(Address(2, 0));
  s1.push_back(Address(3, 2));
  s1.push_back(Address(2, 3));
  s1.push_back(Address(0, 2));
  vector<Address> s2;
  s2.push_back(Address(3, 1));
  s2.push_back(Address(2, 1));
  s2.push_back(Address(1, 2));
  s2.push_back(Address(1, 3));
  Route start1 = make_route(s1);
  Route start2 = make_route(s2);

  println("Route1: {}", start1.as_string());
  println("Route2: {}", start2.as_string());
  println("total length {:.4f}\n", start1.length() + start2.length());

  // four settings to compare
  TwoRouteOptions single;
  single.set_max_segment(1);
  single.set_allow_reversal(false);
  TwoRouteOptions equal;
  equal.set_equal_lengths(true);
  TwoRouteOptions no_reverse;
  no_reverse.set_allow_reversal(false);
  TwoRouteOptions everything; // the defaults

  string names[4] = {"single stops, no reversal", "equal lengths, reversal allowed",
                     "free lengths, no reversal", "free lengths, reversal allowed"};
  TwoRouteOptions settings[4] = {single, equal, no_reverse, everything};

  for (int k = 0; k < 4; ++k) {
    Route r1 = start1;
    Route r2 = start2;
    TwoRouteResult res = optimize_two_routes(r1, r2, settings[k]);
    println("{:<34} total {:.4f} -> {:.4f}  swaps {}  candidates looked at {}", names[k], res.get_before(),
            res.get_after(), res.get_swaps(), res.get_evaluated());
    println("  Route1: {}", r1.as_string());
    println("  Route2: {}", r2.as_string());
  }
  return 0;
}
