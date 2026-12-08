#include "dynamic.hpp"

#include "address_list.hpp"
#include "opt2_fast.hpp"
#include "utils.hpp"

#include <cmath>

// One truck, one trip a day. Each order has a deadline (day it arrived + window).
// Each day the strategy picks which waiting orders go on the truck:
//   Eager:    everything waiting
//   Lazy:     only orders that are due today
//   LazyFill: the due orders plus early orders that are cheap to pick up on the way
// Every strategy builds the trip the same way (greedy, then opt2_fast). After the last day
// with new orders it keeps going for `window` more days so every order gets delivered.

using std::sqrt;
using std::vector;

DynamicConfig::DynamicConfig()
  : days(60), min_new(20), max_new(40), window(3), side(20.0), fill_threshold(2.0) {}

int DynamicConfig::get_days() const { return days; }
void DynamicConfig::set_days(int value) { days = value; }
int DynamicConfig::get_min_new() const { return min_new; }
void DynamicConfig::set_min_new(int value) { min_new = value; }
int DynamicConfig::get_max_new() const { return max_new; }
void DynamicConfig::set_max_new(int value) { max_new = value; }
int DynamicConfig::get_window() const { return window; }
void DynamicConfig::set_window(int value) { window = value; }
double DynamicConfig::get_side() const { return side; }
void DynamicConfig::set_side(double value) { side = value; }
double DynamicConfig::get_fill_threshold() const { return fill_threshold; }
void DynamicConfig::set_fill_threshold(double value) { fill_threshold = value; }

DynamicResult::DynamicResult()
  : total_distance(0.0), orders(0), active_days(0), mean_stops(0.0), stddev_stops(0.0),
    max_stops(0), max_day_distance(0.0), planning_seconds(0.0), undelivered(0) {}

void DynamicResult::add_trip(int stops, double distance) {
  total_distance += distance;
  orders += stops;
  ++active_days;
  if (distance > max_day_distance) {
    max_day_distance = distance;
  }
  if (stops > max_stops) {
    max_stops = stops;
  }
}

double DynamicResult::get_total_distance() const { return total_distance; }
int DynamicResult::get_orders() const { return orders; }
int DynamicResult::get_active_days() const { return active_days; }
double DynamicResult::get_mean_stops() const { return mean_stops; }
void DynamicResult::set_mean_stops(double value) { mean_stops = value; }
double DynamicResult::get_stddev_stops() const { return stddev_stops; }
void DynamicResult::set_stddev_stops(double value) { stddev_stops = value; }
int DynamicResult::get_max_stops() const { return max_stops; }
double DynamicResult::get_max_day_distance() const { return max_day_distance; }
double DynamicResult::get_planning_seconds() const { return planning_seconds; }
void DynamicResult::add_planning_seconds(double value) { planning_seconds += value; }
int DynamicResult::get_undelivered() const { return undelivered; }
void DynamicResult::set_undelivered(int value) { undelivered = value; }

// Where in the trip (between which two stops) is it cheapest to put address a?
// Returns the position, the extra distance goes into extra.
static int cheapest_position(const vector<Address>& trip, const Address& a, double& extra) {
  int best_pos = 1;
  double best_extra = trip[0].distance(a) + a.distance(trip[1]) - trip[0].distance(trip[1]);
  for (int p = 2; p < (int)trip.size(); ++p) {
    double e = trip[p - 1].distance(a) + a.distance(trip[p]) - trip[p - 1].distance(trip[p]);
    if (e < best_extra) {
      best_extra = e;
      best_pos = p;
    }
  }
  extra = best_extra;
  return best_pos;
}

DynamicResult simulate_dynamic(const DynamicConfig& config, Strategy strategy, int seed) {
  // First draw ALL the orders, so that every strategy gets exactly the same orders for a given seed.
  seed_rng(seed);
  vector<vector<Address>> arrivals(config.get_days());
  for (int day = 0; day < config.get_days(); ++day) {
    int how_many = random_int(config.get_min_new(), config.get_max_new());
    for (int k = 0; k < how_many; ++k) {
      double x = random_real(-config.get_side() / 2, config.get_side() / 2);
      double y = random_real(-config.get_side() / 2, config.get_side() / 2);
      arrivals[day].push_back(Address(x, y, day + config.get_window()));
    }
  }

  DynamicResult result;
  vector<Address> waiting;
  vector<double> stops_per_day;
  Timer timer;

  for (int day = 0; day < config.get_days() + config.get_window(); ++day) {
    if (day < config.get_days()) {
      for (int k = 0; k < (int)arrivals[day].size(); ++k) {
        waiting.push_back(arrivals[day][k]);
      }
    }

    timer.restart();

    // who goes today and who waits?
    vector<Address> today;
    vector<Address> later;
    for (int k = 0; k < (int)waiting.size(); ++k) {
      bool due = waiting[k].get_deadline() <= day;
      if (strategy == Strategy::Eager || due) {
        today.push_back(waiting[k]);
      } else {
        later.push_back(waiting[k]);
      }
    }

    // trip = depot, greedy order of today's orders, depot
    vector<Address> trip;
    trip.push_back(depot_address());
    AddressList ordered = AddressList(today).greedy_route(depot_address());
    for (int k = 0; k < ordered.size(); ++k) {
      trip.push_back(ordered.get_address(k));
    }
    trip.push_back(depot_address());

    // LazyFill: take along the early orders that are cheap to pick up
    if (strategy == Strategy::LazyFill) {
      vector<Address> still_waiting;
      for (int k = 0; k < (int)later.size(); ++k) {
        double extra = 0.0;
        int pos = cheapest_position(trip, later[k], extra);
        if (extra <= config.get_fill_threshold()) {
          trip.insert(trip.begin() + pos, later[k]);
        } else {
          still_waiting.push_back(later[k]);
        }
      }
      later = still_waiting;
    }

    // make the trip shorter (a trip with 1 stop or none has nothing to improve)
    if (trip.size() > 3) {
      opt2_fast(trip);
    }
    result.add_planning_seconds(timer.seconds());

    int stops = (int)trip.size() - 2;
    if (stops > 0) {
      result.add_trip(stops, path_length(trip));
      stops_per_day.push_back(stops);
    }
    waiting = later;
  }

  result.set_undelivered((int)waiting.size());

  // average and spread of the stops per day
  if (!stops_per_day.empty()) {
    double sum = 0.0;
    for (int k = 0; k < (int)stops_per_day.size(); ++k) {
      sum += stops_per_day[k];
    }
    double mean = sum / stops_per_day.size();
    result.set_mean_stops(mean);
    double squares = 0.0;
    for (int k = 0; k < (int)stops_per_day.size(); ++k) {
      double diff = stops_per_day[k] - mean;
      squares += diff * diff;
    }
    result.set_stddev_stops(sqrt(squares / stops_per_day.size()));
  }
  return result;
}
