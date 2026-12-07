#pragma once

enum class Strategy { Eager, Lazy, LazyFill };

class DynamicConfig {
private:
  int days;
  int min_new;
  int max_new;
  int window;
  double side;
  double fill_threshold;

public:
  DynamicConfig();

  int get_days() const;
  void set_days(int value);
  int get_min_new() const;
  void set_min_new(int value);
  int get_max_new() const;
  void set_max_new(int value);
  int get_window() const;
  void set_window(int value);
  double get_side() const;
  void set_side(double value);
  double get_fill_threshold() const;
  void set_fill_threshold(double value);
};

class DynamicResult {
private:
  double total_distance;
  int orders;
  int active_days;
  double mean_stops;
  double stddev_stops;
  int max_stops;
  double max_day_distance;
  double planning_seconds;
  int undelivered;

public:
  DynamicResult();

  // one day with a trip: adds it to the totals
  void add_trip(int stops, double distance);

  double get_total_distance() const;
  int get_orders() const;
  int get_active_days() const;
  double get_mean_stops() const;
  void set_mean_stops(double value);
  double get_stddev_stops() const;
  void set_stddev_stops(double value);
  int get_max_stops() const;
  double get_max_day_distance() const;
  double get_planning_seconds() const;
  void add_planning_seconds(double value);
  int get_undelivered() const;
  void set_undelivered(int value);
};

DynamicResult simulate_dynamic(const DynamicConfig& config, Strategy strategy, int seed);
