// B4 (Ex 52.5): how expensive is Opt2, and how close does it get to the best route?
//   part 1: compare with the real best route (try every order) on small problems
//   part 2: time greedy, the plain Opt2 and the fast Opt2
//   part 3: time trying every order, and guess how long bigger problems would take
#include "address_list.hpp"
#include "opt2.hpp"
#include "opt2_fast.hpp"
#include "route.hpp"
#include "utils.hpp"

#include <algorithm>
#include <cmath>
#include <format>
#include <numeric>
#include <print>
#include <string>

using std::format;
using std::iota;
using std::lgamma;
using std::log;
using std::log10;
using std::max;
using std::min;
using std::next_permutation;
using std::pow;
using std::println;
using std::string;
using std::vector;

// Length of the best route, found by trying every order of the points. Counts the orders in tried.
double best_route_length(const vector<Address>& pts, long& tried) {
  vector<int> order(pts.size());
  iota(order.begin(), order.end(), 0);
  double best = 1e300;
  do {
    double len = depot_address().distance(pts[order[0]]);
    for (int i = 1; i < (int)order.size(); ++i) {
      len += pts[order[i - 1]].distance(pts[order[i]]);
    }
    len += pts[order[order.size() - 1]].distance(depot_address());
    best = min(best, len);
    ++tried;
  } while (next_permutation(order.begin(), order.end()));
  return best;
}

Route make_route(const vector<Address>& stops) {
  Route r;
  for (int i = 0; i < (int)stops.size(); ++i) {
    r.add_address(stops[i]);
  }
  return r;
}

int main(int argc, char** argv) {
  bool quick = (argc > 1 && string(argv[1]) == "--quick");
  double side = 20.0;

  println("== Part 1: how far above the best route? (random addresses, 20 seeds each)");
  println("   N | greedy, mean % above best | greedy+opt2, mean % | greedy+opt2, worst %");
  for (int n = 7; n <= 9; ++n) {
    double sum_greedy = 0.0;
    double sum_opt2 = 0.0;
    double worst = 0.0;
    for (int seed = 1; seed <= 20; ++seed) {
      seed_rng(seed);
      vector<Address> pts = random_addresses(n, side);
      long tried = 0;
      double best = best_route_length(pts, tried);
      Route greedy = make_route(pts).greedy_route();
      Route improved = greedy;
      opt2_fast(improved);
      sum_greedy += 100 * (greedy.length() / best - 1);
      double gap = 100 * (improved.length() / best - 1);
      sum_opt2 += gap;
      worst = max(worst, gap);
    }
    println("  {:2} | {:25.2f} | {:19.2f} | {:20.2f}", n, sum_greedy / 20, sum_opt2 / 20, worst);
  }

  println("\n== Part 2: seconds for one full optimization (starting from the greedy route)");
  println("     N |   greedy | plain opt2 | fast opt2 | plain/fast");
  int sizes_full[6] = {10, 30, 100, 200, 400, 1000};
  int sizes_quick[3] = {10, 30, 100};
  int count = quick ? 3 : 6;
  for (int k = 0; k < count; ++k) {
    int n = quick ? sizes_quick[k] : sizes_full[k];
    seed_rng(100 + n);
    Route plain = make_route(random_addresses(n, side));

    Timer timer;
    Route greedy = plain.greedy_route();
    double t_greedy = timer.seconds();

    // the plain opt2 gets too slow for big N, so we skip it there
    if (n <= 200) {
      Route slow = greedy;
      timer.restart();
      opt2(slow);
      double t_slow = timer.seconds();

      Route fast = greedy;
      timer.restart();
      opt2_fast(fast);
      double t_fast = timer.seconds();
      println("{:6} | {:8.5f} | {:10.5f} | {:9.5f} | {:9.1f}", n, t_greedy, t_slow, t_fast, t_slow / t_fast);
    } else {
      Route fast = greedy;
      timer.restart();
      opt2_fast(fast);
      double t_fast = timer.seconds();
      println("{:6} | {:8.5f} | {:>10} | {:9.5f} |", n, t_greedy, "(skipped)", t_fast);
    }
  }

  println("\n== Part 3: trying every order (N! of them, depot fixed at both ends)");
  println("     N |   orders tried | seconds | nanoseconds per order");
  double ns_per_order = 0.0;
  int last_n = quick ? 9 : 11;
  for (int n = 7; n <= last_n; ++n) {
    seed_rng(7);
    vector<Address> pts = random_addresses(n, side);
    long tried = 0;
    Timer timer;
    best_route_length(pts, tried);
    double seconds = timer.seconds();
    ns_per_order = 1e9 * seconds / tried;
    println("{:6} | {:14} | {:7.3f} | {:8.1f}", n, tried, seconds, ns_per_order);
  }

  println("\nGuess for bigger N, using the last nanoseconds-per-order above (this computer):");
  println("     N | number of orders | time");
  int guesses[5] = {12, 15, 20, 25, 100};
  for (int k = 0; k < 5; ++k) {
    int n = guesses[k];
    double log10_orders = lgamma(n + 1.0) / log(10.0); // log10 of n!
    double log10_seconds = log10_orders + log10(ns_per_order * 1e-9);
    double seconds = pow(10.0, log10_seconds);
    string when;
    if (log10_seconds < 2) {
      when = format("{:.1f} seconds", seconds);
    } else if (log10_seconds < 7.5) {
      when = format("{:.1f} days", seconds / 86400);
    } else {
      when = format("{:.2g} years", seconds / 3.156e7);
    }
    println("{:6} | 10^{:<13.1f} | {}", n, log10_orders, when);
  }
  return 0;
}
