// Tests for the whole project. Plain C++ (no test library): every check that fails prints FAIL,
// and the program returns 1 if anything failed. The numbers marked "chapter" are the ones printed
// in the project text. This runs in a few seconds, unlike amazon_project (which also times a
// 500 house Opt2). Lines like "Address (2,2) is already on the list" in the output come from the
// library when the tests add a duplicate on purpose, they are not failures. Only FAIL lines are.
#include "address.hpp"
#include "address_list.hpp"
#include "dynamic.hpp"
#include "linked_address_list.hpp"
#include "multi_route.hpp"
#include "opt2_fast.hpp"
#include "opt2_inplace.hpp"
#include "parallel_greedy.hpp"
#include "route.hpp"
#include "utils.hpp"

#include <cmath>
#include <print>
#include <stdexcept>

using std::abs;
using std::println;
using std::string;
using std::vector;

int passed = 0;
int failed = 0;

void check(bool ok, const string& name) {
  if (ok) {
    ++passed;
  } else {
    ++failed;
    println("FAIL: {}", name);
  }
}

bool close(double a, double b, double tolerance = 1e-6) {
  return abs(a - b) < tolerance;
}

// same addresses in the same order?
bool same_order(const vector<Address>& a, const vector<Address>& b) {
  if (a.size() != b.size()) {
    return false;
  }
  for (int i = 0; i < (int)a.size(); ++i) {
    if (!(a[i] == b[i])) {
      return false;
    }
  }
  return true;
}

// a route with these stops between the depots
Route make_route(const vector<Address>& stops) {
  Route r;
  for (int i = 0; i < (int)stops.size(); ++i) {
    r.add_address(stops[i]);
  }
  return r;
}

// is every house of "before" still on "after" (and the other way around)?
bool same_houses(Route& before, Route& after) {
  if (before.size() != after.size()) {
    return false;
  }
  for (int i = 0; i < before.size(); ++i) {
    if (!after.contains(before.get_address(i))) {
      return false;
    }
  }
  return true;
}

// ---------- Address (Ex 52.1) ----------

void test_address() {
  Address one(1, 1);
  Address two(2, 2);
  check(close(one.distance(two), 1.41421, 1e-5), "chapter: distance (1,1) to (2,2) is 1.41421");
  check(close(Address(0, 0).distance(Address(3, 4)), 5.0), "distance 3-4-5");
  check(Address(1, 2) == Address(1, 2, 7, true), "same coordinates is the same address, deadline and prime are ignored");
  check(!(Address(1, 2) == Address(2, 1)), "different coordinates are different addresses");
  check(Address(1, 2, 7, true).is_prime() && !Address(1, 2).is_prime(), "prime flag");
  check(Address(1, 2, 7).get_deadline() == 7, "deadline");
  check(Address(1, 2).as_string() == "(1,2)", "as_string");
}

// ---------- AddressList (Ex 52.2) ----------

void test_address_list() {
  AddressList list;
  list.add_address(Address(3, 3));
  list.add_address(Address(1, 1));
  list.add_address(Address(2, 2));
  check(list.size() == 3, "three addresses");
  list.add_address(Address(2, 2)); // already there
  check(list.size() == 3, "an address that is already on the list is not added again");
  check(list.contains(Address(1, 1)) && !list.contains(Address(9, 9)), "contains");

  check(list.index_closest_to(Address(0, 0)) == 1, "chapter: (1,1) is the closest to the depot");
  check(list.index_closest_to(Address(2.6, 2.6)) == 0, "closest to an address that is not on the list");

  AddressList tie;
  tie.add_address(Address(1, 0));
  tie.add_address(Address(-1, 0));
  check(tie.index_closest_to(Address(0, 0)) == 0, "tie goes to the lower index");
  AddressList empty;
  check(empty.index_closest_to(Address(0, 0)) == -1, "closest in an empty list is -1");
  check(close(empty.length(), 0.0), "length of an empty list is 0");

  AddressList line;
  line.add_address(Address(0, 0));
  line.add_address(Address(3, 0));
  line.add_address(Address(3, 4));
  check(close(line.length(), 7.0), "length is the sum of the steps (3 + 4)");

  AddressList four;
  for (int i = 1; i <= 4; ++i) {
    four.add_address(Address(i, 0));
  }
  four.Reverse(1, 2); // reverses index 1 and 2, both included
  check(four.get_address(0) == Address(1, 0) && four.get_address(1) == Address(3, 0) &&
        four.get_address(2) == Address(2, 0) && four.get_address(3) == Address(4, 0),
        "Reverse(1, 2) swaps the middle two");
  four.Reverse(2, 9); // bad range, nothing happens
  check(four.size() == 4 && four.get_address(2) == Address(2, 0), "Reverse with a bad range does nothing");
  four.remove_address(0);
  check(four.size() == 3 && four.get_address(0) == Address(3, 0), "remove_address");

  seed_rng(42);
  vector<Address> a = random_addresses(100, 10.0);
  seed_rng(42);
  vector<Address> b = random_addresses(100, 10.0);
  check(same_order(a, b), "same seed gives the same random addresses");
}

// ---------- Route (Sec 52.2.2) ----------

void test_route() {
  Route r;
  check(r.size() == 2 && r.get_address(0) == depot_address() && r.get_address(1) == depot_address(),
        "a new route is depot, depot");
  r.add_address(Address(2, 0));
  r.add_address(Address(1, 0));
  check(r.size() == 4, "two stops plus two depots");
  r.add_address(Address(2, 0)); // already on the route
  r.add_address(depot_address()); // the depot is already on the route
  check(r.size() == 4, "duplicates and the depot are not added");
  check(r.get_address(1) == Address(2, 0) && r.get_address(2) == Address(1, 0), "stops go in between the depots in order");

  // the depot can not be moved or removed, also when the route is used as an AddressList
  r.Reverse(0, 3);
  check(r.get_address(0) == depot_address() && r.get_address(3) == depot_address() && r.get_address(1) == Address(2, 0),
        "Route::Reverse does not touch the depots");
  r.remove_address(0);
  r.remove_address(3);
  check(r.size() == 4, "Route::remove_address does not take out a depot");
  AddressList& as_list = r;
  as_list.Reverse(0, 3);
  as_list.remove_address(0);
  check(r.size() == 4 && r.get_address(0) == depot_address() && r.get_address(3) == depot_address(),
        "the depot stays put even when the route is used as an AddressList");

  Route from_vector(vector<Address>{Address(5, 5), Address(6, 6)});
  check(from_vector.size() == 4 && from_vector.get_address(0) == depot_address(), "Route made from a vector of stops");

  seed_rng(3);
  Route random_one = random_route(20, 6);
  seed_rng(3);
  Route random_two = random_route(20, 6);
  int primes = 0;
  for (int i = 0; i < random_one.size(); ++i) {
    if (random_one.get_address(i).is_prime()) {
      ++primes;
    }
  }
  check(random_one.size() == 22 && primes == 6, "random_route has n houses and n_prime of them are prime");
  check(close(random_one.length(), random_two.length()), "random_route is the same for the same seed");
}

// ---------- greedy (Ex 52.3) ----------

void test_greedy() {
  // chapter: depot (2,0) (1,0) (3,0) depot has length 8, greedy gives 6
  Route line = make_route(vector<Address>{Address(2, 0), Address(1, 0), Address(3, 0)});
  check(close(line.length(), 8.0), "chapter: route in the given order has length 8");
  Route line_greedy = line.greedy_route();
  check(close(line_greedy.length(), 6.0), "chapter: greedy route has length 6");
  check(line_greedy.get_address(1) == Address(1, 0) && line_greedy.get_address(2) == Address(2, 0) &&
        line_greedy.get_address(3) == Address(3, 0), "greedy order on the line");
  check(close(line.length(), 8.0), "greedy_route leaves the original route alone");

  // chapter: the square
  Route deliveries = make_route(square_addresses(5.0));
  check(deliveries.size() == 5, "chapter: square route has size 5");
  check(close(deliveries.length(), 24.1421, 1e-4), "chapter: square in the given order is 24.1421");
  Route square = deliveries.greedy_route();
  check(square.size() == 5, "greedy keeps the size 5");
  check(close(square.length(), 20.0), "chapter: greedy square route is 20");
  check(square.get_address(1) == Address(0, 5) && square.get_address(2) == Address(5, 5) &&
        square.get_address(3) == Address(5, 0), "greedy order on the square");

  // empty and tiny
  AddressList empty;
  check(empty.greedy_route().size() == 0, "greedy of an empty list");
  Route no_stops;
  check(no_stops.greedy_route().size() == 2, "greedy of a route with no stops");

  // the two ways to write greedy have to agree: on random houses and on a grid full of ties
  bool all_same = true;
  for (int seed = 1; seed <= 20; ++seed) {
    seed_rng(seed);
    vector<Address> pts = random_addresses(60, 20.0);
    AddressList list(pts);
    if (!same_order(list.greedy_route().get_items(), list.greedy_route_flags(depot_address()).get_items())) {
      all_same = false;
    }
  }
  check(all_same, "greedy_route and greedy_route_flags give the same route (20 random sets)");

  vector<Address> grid;
  for (int i = -3; i <= 3; ++i) {
    for (int j = -3; j <= 3; ++j) {
      if (i != 0 || j != 0) {
        grid.push_back(Address(i, j));
      }
    }
  }
  AddressList grid_list(grid);
  check(same_order(grid_list.greedy_route().get_items(), grid_list.greedy_route_flags(depot_address()).get_items()),
        "greedy_route and greedy_route_flags give the same route on a grid with many ties");
}

// ---------- Opt2 (Ex 52.4, 52.5, 52.6) ----------

Route random_stops(int seed, int n) {
  seed_rng(seed);
  return random_route(n);
}

void test_opt2() {
  // chapter: 8, flip the middle two gives 12, Opt2 fixes it
  Route flip = make_route(vector<Address>{Address(-2, 0), Address(-1, 0), Address(1, 0), Address(2, 0)});
  check(close(flip.length(), 8.0), "chapter: original has length 8");
  flip.Reverse(2, 3);
  check(close(flip.length(), 12.0), "chapter: flipping the middle two gives 12");
  flip.opt2();
  check(close(flip.length(), 8.0), "Opt2 brings the flipped route back to 8");

  // Opt2 on small and normal routes: same houses, depots fixed, never longer
  bool ok = true;
  for (int seed = 1; seed <= 15; ++seed) {
    Route before = random_stops(seed, 30);
    Route after = before;
    after.opt2();
    if (!same_houses(before, after) || after.length() > before.length() + 1e-9 ||
        !(after.get_address(0) == depot_address()) || !(after.get_address(after.size() - 1) == depot_address())) {
      ok = false;
    }
  }
  check(ok, "Opt2: same houses, depots first and last, never longer (15 random routes)");

  Route none;
  none.opt2();
  Route one = make_route(vector<Address>{Address(1, 1)});
  one.opt2();
  check(none.size() == 2 && one.size() == 3, "Opt2 on a route with 0 or 1 stops does nothing");

  // opt2_fast ends at the same length as Route::opt2
  int matches = 0;
  for (int seed = 1; seed <= 20; ++seed) {
    Route slow = random_stops(seed, 25).greedy_route();
    Route fast = slow;
    slow.opt2();
    opt2_fast(fast);
    if (close(slow.length(), fast.length(), 1e-6)) {
      ++matches;
    }
  }
  check(matches == 20, "opt2_fast ends at the same length as Route::opt2 (20 random routes)");

  Route tiny;
  check(opt2_fast(tiny) == 0, "opt2_fast on a route with no stops");

  // the linked list: same lengths, same order after the same reversal, same Opt2 result
  seed_rng(5);
  vector<Address> pts = random_addresses(30, 10.0);
  AddressList as_vector(pts);
  LinkedAddressList as_list(pts);
  check(close(as_vector.length(), as_list.length()), "linked list and vector have the same length");
  as_vector.Reverse(4, 19);    // Reverse includes both ends
  as_list.reverse_range(4, 20); // reverse_range stops before the end
  check(same_order(as_vector.get_items(), as_list.to_vector()), "same order after the same reversal");

  bool list_ok = true;
  for (int seed = 1; seed <= 10; ++seed) {
    Route route = random_stops(seed, 20).greedy_route();
    Route reference = route;
    reference.opt2();
    LinkedAddressList linked(route.get_items());
    opt2_inplace(linked);
    if (!close(linked.length(), reference.length(), 1e-6)) {
      list_ok = false;
    }
  }
  check(list_ok, "Opt2 on the linked list ends at the same length as Route::opt2 (10 random routes)");
}

// ---------- parallel Opt2 (Sec 52.7) ----------

void test_opt2_parallel() {
  bool ok = true;
  for (int seed = 1; seed <= 5; ++seed) {
    Route start = random_stops(seed, 60).greedy_route();
    Route first = start;
    Route second = start;
    first.opt2_parallel();
    second.opt2_parallel();
    if (!same_houses(start, first) || first.length() > start.length() + 1e-9 ||
        !(first.get_address(0) == depot_address()) || !(first.get_address(first.size() - 1) == depot_address()) ||
        !close(first.length(), second.length(), 1e-9)) {
      ok = false;
    }
  }
  check(ok, "opt2_parallel: same houses, depots fixed, never longer, same result every run (5 random routes)");

  Route none;
  none.opt2_parallel();
  check(none.size() == 2, "opt2_parallel on a route with no stops");
}

// ---------- two routes (Ex 52.8, 52.9) ----------

Route figure_route1() {
  return make_route(vector<Address>{Address(2, 0), Address(3, 2), Address(2, 3), Address(0, 2)});
}

Route figure_route2() {
  return make_route(vector<Address>{Address(3, 1), Address(2, 1), Address(1, 2), Address(1, 3)});
}

void test_two_routes() {
  Route r1 = figure_route1();
  Route r2 = figure_route2();
  check(close(r1.length() + r2.length(), 19.6251, 1e-4), "chapter: figure 52.3 starts at 19.6251");

  TwoRouteResult res = optimize_two_routes(r1, r2, TwoRouteOptions());
  check(res.get_after() <= 18.389 + 1e-3, "chapter: figure 52.3 gets to 18.389 or better");
  check(close(res.get_after(), r1.length() + r2.length(), 1e-9), "the reported length matches the routes");
  check(res.get_swaps() >= 1, "at least one swap");

  r1 = figure_route1();
  r2 = figure_route2();
  TwoRouteOptions single;
  single.set_max_segment(1);
  single.set_allow_reversal(false);
  optimize_two_routes(r1, r2, single);
  check(r1.length() + r2.length() <= 18.389 + 1e-3, "single stop swaps already reach 18.389");

  // equal lengths keeps the number of stops on each truck
  bool sizes_ok = true;
  for (int seed = 1; seed <= 10; ++seed) {
    seed_rng(seed);
    Route a = random_route(10);
    Route b = random_route(10);
    TwoRouteOptions equal;
    equal.set_equal_lengths(true);
    optimize_two_routes(a, b, equal);
    if (a.size() != 12 || b.size() != 12) {
      sizes_ok = false;
    }
  }
  check(sizes_ok, "equal_lengths keeps 10 stops on each truck (10 random cases)");

  // general rules: every house on exactly one truck, depots fixed, never longer
  bool rules_ok = true;
  for (int seed = 1; seed <= 20; ++seed) {
    seed_rng(seed);
    Route a = random_route(12);
    Route b = random_route(12);
    Route a0 = a;
    Route b0 = b;
    double before = a.length() + b.length();
    optimize_two_routes(a, b, TwoRouteOptions());
    bool ok = a.size() + b.size() == 28 && a.length() + b.length() <= before + 1e-9 &&
              a.get_address(0) == depot_address() && a.get_address(a.size() - 1) == depot_address() &&
              b.get_address(0) == depot_address() && b.get_address(b.size() - 1) == depot_address();
    for (int i = 0; i < a0.size(); ++i) {
      Address x = a0.get_address(i);
      if (!(x == depot_address()) && a.contains(x) == b.contains(x)) {
        ok = false;
      }
    }
    for (int i = 0; i < b0.size(); ++i) {
      Address x = b0.get_address(i);
      if (!(x == depot_address()) && a.contains(x) == b.contains(x)) {
        ok = false;
      }
    }
    if (!ok) {
      rules_ok = false;
    }
  }
  check(rules_ok, "two routes: every house on exactly one truck, depots fixed, never longer (20 random cases)");

  // Prime houses stay on their truck
  bool prime_ok = true;
  for (int seed = 1; seed <= 20; ++seed) {
    seed_rng(seed);
    Route a = random_route(12, 4);
    Route b = random_route(12, 4);
    Route a0 = a;
    Route b0 = b;
    TwoRouteOptions pinned;
    pinned.set_pin_prime(true);
    optimize_two_routes(a, b, pinned);
    for (int i = 0; i < a0.size(); ++i) {
      Address x = a0.get_address(i);
      if (x.is_prime() && !(a.contains(x) && !b.contains(x))) {
        prime_ok = false;
      }
    }
    for (int i = 0; i < b0.size(); ++i) {
      Address x = b0.get_address(i);
      if (x.is_prime() && !(b.contains(x) && !a.contains(x))) {
        prime_ok = false;
      }
    }
  }
  check(prime_ok, "pin_prime: no Prime house changes truck (20 random cases)");

  // if every house is Prime nothing can move
  Route p1 = make_route(vector<Address>{Address(2, 0, 1000000, true), Address(3, 2, 1000000, true)});
  Route p2 = make_route(vector<Address>{Address(-3, 1, 1000000, true), Address(-2, 2, 1000000, true)});
  string s1 = p1.as_string();
  string s2 = p2.as_string();
  TwoRouteOptions pinned;
  pinned.set_pin_prime(true);
  TwoRouteResult none = optimize_two_routes(p1, p2, pinned);
  check(none.get_swaps() == 0 && p1.as_string() == s1 && p2.as_string() == s2, "all Prime: nothing is swapped");
}

// ---------- parallel greedy (Sec 52.7) ----------

void test_parallel_greedy() {
  bool same = true;
  for (int seed = 1; seed <= 10; ++seed) {
    seed_rng(seed);
    vector<Address> pts = random_addresses(300, 50.0);
    vector<Address> serial = AddressList(pts).greedy_route().get_items();
    if (!same_order(serial, greedy_order_parallel(pts, depot_address()))) {
      same = false;
    }
  }
  check(same, "parallel greedy gives exactly the serial greedy route (10 random sets)");

  vector<Address> grid;
  for (int i = -6; i <= 6; ++i) {
    for (int j = -6; j <= 6; ++j) {
      if (i != 0 || j != 0) {
        grid.push_back(Address(i, j));
      }
    }
  }
  check(same_order(AddressList(grid).greedy_route().get_items(), greedy_order_parallel(grid, depot_address())),
        "parallel greedy gives the serial route on a grid with many ties");

  vector<Address> nothing;
  check(greedy_order_parallel(nothing, depot_address()).size() == 0, "parallel greedy with no addresses");

  // strips: every address is in the result exactly once
  seed_rng(4);
  vector<Address> pts = random_addresses(500, 40.0);
  int counts[5] = {1, 2, 3, 7, 16};
  bool permutation = true;
  for (int c = 0; c < 5; ++c) {
    vector<Address> out = greedy_order_strips(pts, counts[c]);
    AddressList seen;
    for (int i = 0; i < (int)out.size(); ++i) {
      seen.add_address(out[i]);
    }
    bool nothing_lost = true;
    for (int i = 0; i < (int)pts.size(); ++i) {
      if (!seen.contains(pts[i])) {
        nothing_lost = false;
      }
    }
    // seen has no repeats, so if it has all 500 addresses then out had each of them exactly once
    if (out.size() != pts.size() || seen.size() != (int)pts.size() || !nothing_lost) {
      permutation = false;
    }
  }
  check(permutation, "strips: every address appears exactly once (1, 2, 3, 7 and 16 strips)");

  vector<Address> three{Address(1, 1), Address(2, 2), Address(3, 3)};
  check(greedy_order_strips(three, 10).size() == 3, "more strips than addresses still works");

  bool threw = false;
  try {
    greedy_order_strips(three, 0);
  } catch (const std::invalid_argument&) {
    threw = true;
  }
  check(threw, "0 strips throws");
}

// ---------- new deliveries every day (Ex 52.10) ----------

DynamicConfig small_config() {
  DynamicConfig c;
  c.set_days(12);
  c.set_min_new(5);
  c.set_max_new(10);
  return c;
}

void test_dynamic() {
  DynamicConfig cfg = small_config();
  DynamicResult eager = simulate_dynamic(cfg, Strategy::Eager, 7);
  DynamicResult lazy = simulate_dynamic(cfg, Strategy::Lazy, 7);
  DynamicResult fill = simulate_dynamic(cfg, Strategy::LazyFill, 7);
  check(eager.get_undelivered() == 0 && lazy.get_undelivered() == 0 && fill.get_undelivered() == 0,
        "every order gets delivered");
  check(eager.get_orders() == lazy.get_orders() && eager.get_orders() == fill.get_orders(),
        "all strategies deliver the same number of orders");
  check(eager.get_orders() >= cfg.get_days() * cfg.get_min_new() && eager.get_orders() <= cfg.get_days() * cfg.get_max_new(),
        "number of orders is in range");
  check(eager.get_active_days() == cfg.get_days(), "eager truck leaves on every day with new orders");

  DynamicResult again = simulate_dynamic(cfg, Strategy::LazyFill, 7);
  check(close(again.get_total_distance(), fill.get_total_distance()), "same seed gives the same result");

  // window 0 means lazy and eager are the same thing
  cfg.set_window(0);
  DynamicResult e0 = simulate_dynamic(cfg, Strategy::Eager, 5);
  DynamicResult l0 = simulate_dynamic(cfg, Strategy::Lazy, 5);
  check(close(e0.get_total_distance(), l0.get_total_distance()), "window 0: lazy is the same as eager");

  // fill threshold 0 picks up nothing extra
  cfg = small_config();
  cfg.set_fill_threshold(0.0);
  DynamicResult f0 = simulate_dynamic(cfg, Strategy::LazyFill, 9);
  DynamicResult lz = simulate_dynamic(cfg, Strategy::Lazy, 9);
  check(f0.get_orders() == lz.get_orders() && close(f0.get_total_distance(), lz.get_total_distance()),
        "fill threshold 0 is the same as lazy");

  // a huge threshold takes everything along every time, like eager
  cfg.set_fill_threshold(1e9);
  DynamicResult fbig = simulate_dynamic(cfg, Strategy::LazyFill, 9);
  DynamicResult eg = simulate_dynamic(cfg, Strategy::Eager, 9);
  check(fbig.get_max_stops() == eg.get_max_stops(), "a huge fill threshold has the same busiest day as eager");
}

int main() {
  test_address();
  test_address_list();
  test_route();
  test_greedy();
  test_opt2();
  test_opt2_parallel();
  test_two_routes();
  test_parallel_greedy();
  test_dynamic();

  println("{} checks passed, {} failed", passed, failed);
  if (failed > 0) {
    return 1;
  }
  return 0;
}
