#pragma once

#include "address.hpp"

#include <chrono>
#include <vector>

void seed_rng(int seed);
double random_real(double low, double high);
int random_int(int low, int high);

std::vector<Address> random_addresses(int n, double side);
std::vector<Address> square_addresses(double side);
std::vector<Address> line_addresses(int n);

class Timer {
private:
  std::chrono::steady_clock::time_point start_time;

public:
  Timer();
  void restart();
  double seconds() const;
};
