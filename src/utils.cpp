#include "utils.hpp"

#include <random>

using std::mt19937;
using std::uniform_int_distribution;
using std::uniform_real_distribution;
using std::vector;
using std::chrono::duration;
using std::chrono::steady_clock;

// One generator for the whole project. It is a function with a static variable inside
// so that there is exactly one of it no matter which file asks for numbers.
static mt19937& generator() {
  static mt19937 gen(12345);
  return gen;
}

void seed_rng(int seed) { generator().seed(seed); }

double random_real(double low, double high) {
  uniform_real_distribution<double> dist(low, high);
  return dist(generator());
}

int random_int(int low, int high) {
  uniform_int_distribution<int> dist(low, high);
  return dist(generator());
}

vector<Address> random_addresses(int n, double side) {
  vector<Address> result;
  for (int i = 0; i < n; ++i) {
    double x = random_real(-side / 2, side / 2);
    double y = random_real(-side / 2, side / 2);
    result.push_back(Address(x, y));
  }
  return result;
}

vector<Address> square_addresses(double side) {
  vector<Address> result;
  result.push_back(Address(0, side));
  result.push_back(Address(side, 0));
  result.push_back(Address(side, side));
  return result;
}

vector<Address> line_addresses(int n) {
  vector<Address> result;
  for (int i = 1; i <= n; ++i) {
    result.push_back(Address(i, 0));
  }
  return result;
}

Timer::Timer() { restart(); }

void Timer::restart() { start_time = steady_clock::now(); }

double Timer::seconds() const {
  duration<double> elapsed = steady_clock::now() - start_time;
  return elapsed.count();
}
