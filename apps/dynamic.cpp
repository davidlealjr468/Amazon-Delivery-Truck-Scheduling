// B7 (Ex 52.10): compare ways of handling a stream of daily orders.
// Usage: ./dynamic [number of seeds]
#include "dynamic.hpp"

#include <print>
#include <string>

using std::println;
using std::stoi;
using std::string;

int main(int argc, char** argv) {
  int seeds = 20;
  if (argc > 1) {
    seeds = stoi(argv[1]);
  }
  DynamicConfig config; // the defaults: 60 days, 20-40 orders a day, window of 3 days, 20 x 20 city

  string names[5] = {"Eager (deliver everything waiting)", "Lazy (only orders due today)",
                     "LazyFill, threshold 1.0", "LazyFill, threshold 2.0", "LazyFill, threshold 4.0"};
  Strategy strategies[5] = {Strategy::Eager, Strategy::Lazy, Strategy::LazyFill, Strategy::LazyFill,
                            Strategy::LazyFill};
  double thresholds[5] = {0, 0, 1.0, 2.0, 4.0};

  println("{} days of new orders, {}-{} a day, window {} days, city {}x{}, mean of {} seeds\n", config.get_days(),
          config.get_min_new(), config.get_max_new(), config.get_window(), config.get_side(), config.get_side(), seeds);
  println("strategy                           | total dist | dist/order | active days | stops/day (sd) | busiest day | longest day | plan time (s)");

  for (int row = 0; row < 5; ++row) {
    config.set_fill_threshold(thresholds[row]);
    double total = 0, per_order = 0, active = 0, mean_stops = 0, sd = 0, busiest = 0, longest = 0, plan = 0;
    for (int seed = 1; seed <= seeds; ++seed) {
      DynamicResult r = simulate_dynamic(config, strategies[row], seed);
      total += r.get_total_distance();
      per_order += r.get_total_distance() / r.get_orders();
      active += r.get_active_days();
      mean_stops += r.get_mean_stops();
      sd += r.get_stddev_stops();
      busiest += r.get_max_stops();
      longest += r.get_max_day_distance();
      plan += r.get_planning_seconds();
    }
    println("{:<34} | {:10.1f} | {:10.3f} | {:11.1f} | {:6.1f} ({:4.1f}) | {:11.1f} | {:11.1f} | {:.4f}", names[row],
            total / seeds, per_order / seeds, active / seeds, mean_stops / seeds, sd / seeds, busiest / seeds,
            longest / seeds, plan / seeds);
  }
  return 0;
}
