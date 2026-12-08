// B5 (Ex 52.6, optional): is a linked list a better place for the route than a vector?
//   part 1: time for reversing k addresses in the middle of a long list
//   part 2: time for a whole Opt2 on both
#include "address_list.hpp"
#include "route.hpp"
#include "linked_address_list.hpp"
#include "opt2_inplace.hpp"
#include "utils.hpp"

#include <algorithm>
#include <cmath>
#include <list>
#include <print>
#include <string>

using std::abs;
using std::advance;
using std::list;
using std::println;
using std::reverse;
using std::string;
using std::vector;

int main(int argc, char** argv) {
  bool quick = (argc > 1 && string(argv[1]) == "--quick");
  int N = quick ? 5000 : 20000;

  seed_rng(1);
  vector<Address> pts = random_addresses(N, 100.0);
  AddressList vec(pts);
  LinkedAddressList lst(pts);
  int ks[4] = {10, 100, 1000, 5000};
  int reps = 200;

  println("== Part 1: reverse k addresses in the middle of {} addresses", N);
  println("(a) by position, which is what Opt2 does. The list first has to walk there.");
  println("      k | vector (microseconds) | list (microseconds)");
  for (int c = 0; c < 4; ++c) {
    int k = ks[c];
    int first = (N - k) / 2; // center the k addresses so they always fit (5000 did not fit in --quick)
    Timer timer;
    for (int r = 0; r < reps; ++r) {
      vec.Reverse(first, first + k - 1);
    }
    double t_vec = timer.seconds() / reps;
    timer.restart();
    for (int r = 0; r < reps; ++r) {
      lst.reverse_range(first, first + k);
    }
    double t_list = timer.seconds() / reps;
    println("{:7} | {:21.2f} | {:19.2f}", k, t_vec * 1e6, t_list * 1e6);
  }

  println("(b) if we already have the iterators (no walking)");
  println("      k | vector (microseconds) | list (microseconds)");
  vector<Address> v(pts);
  list<Address> l(pts.begin(), pts.end());
  for (int c = 0; c < 4; ++c) {
    int k = ks[c];
    int first = (N - k) / 2;
    vector<Address>::iterator vfirst = v.begin() + first;
    list<Address>::iterator lfirst = l.begin();
    advance(lfirst, first);
    list<Address>::iterator llast = lfirst;
    advance(llast, k);

    Timer timer;
    for (int r = 0; r < reps; ++r) {
      reverse(vfirst, vfirst + k);
    }
    double t_vec = timer.seconds() / reps;
    timer.restart();
    for (int r = 0; r < reps; ++r) {
      reverse(lfirst, llast);
    }
    double t_list = timer.seconds() / reps;
    println("{:7} | {:21.2f} | {:19.2f}", k, t_vec * 1e6, t_list * 1e6);
  }

  println("\n== Part 2: a full Opt2 (reverse, measure, undo if worse) starting from a greedy route");
  println("     N | vector (s) |   list (s) | list/vector | same final length?");
  int sizes_full[4] = {20, 40, 80, 160};
  int sizes_quick[3] = {20, 40, 80};
  int count = quick ? 3 : 4;
  for (int c = 0; c < count; ++c) {
    int n = quick ? sizes_quick[c] : sizes_full[c];
    seed_rng(200 + n);
    AddressList inner(random_addresses(n, 20.0));
    AddressList ordered = inner.greedy_route();

    vector<Address> route;
    route.push_back(depot_address());
    for (int i = 0; i < ordered.size(); ++i) {
      route.push_back(ordered.get_address(i));
    }
    route.push_back(depot_address());

    // a Route, because the route has the depot at both ends and an AddressList would drop the second one
    Route as_vector;
    as_vector.replace(route);
    LinkedAddressList as_list(route);
    Timer timer;
    opt2_inplace(as_vector);
    double t_vec = timer.seconds();
    timer.restart();
    opt2_inplace(as_list);
    double t_list = timer.seconds();
    bool same = abs(as_vector.length() - as_list.length()) < 1e-9;
    println("{:6} | {:10.5f} | {:10.5f} | {:11.2f} | {}", n, t_vec, t_list, t_list / t_vec, same ? "yes" : "NO");
  }
  return 0;
}
