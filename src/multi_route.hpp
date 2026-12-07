#pragma once

#include "route.hpp"

class TwoRouteOptions {
private:
  bool allow_reversal;
  bool equal_lengths;
  int max_segment;
  bool pin_prime;
  double min_gain;

public:
  TwoRouteOptions();

  bool get_allow_reversal() const;
  void set_allow_reversal(bool value);
  bool get_equal_lengths() const;
  void set_equal_lengths(bool value);
  int get_max_segment() const;
  void set_max_segment(int value);
  bool get_pin_prime() const;
  void set_pin_prime(bool value);
  double get_min_gain() const;
  void set_min_gain(double value);
};

class TwoRouteResult {
private:
  double before;
  double after;
  int swaps;
  long evaluated;

public:
  TwoRouteResult();

  double get_before() const;
  void set_before(double value);
  double get_after() const;
  void set_after(double value);
  int get_swaps() const;
  void add_swap();
  long get_evaluated() const;
  void add_evaluated();
};

TwoRouteResult optimize_two_routes(Route& route1, Route& route2, const TwoRouteOptions& options);
