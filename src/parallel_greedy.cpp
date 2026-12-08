#include "parallel_greedy.hpp"

#include "address_list.hpp"

#include <algorithm>
#include <stdexcept>

// Two ways to use OpenMP on greedy.
// 1. parallel scan: the steps of greedy have to happen in order, but inside one step the
//    distances to all remaining addresses are independent, so that loop is shared.
//    Gives exactly the same route as the serial greedy.
// 2. strips: cut the addresses into vertical strips, do a greedy in each strip in parallel
//    and glue them together left to right. Different (usually longer) route.

using std::invalid_argument;
using std::sort;
using std::vector;

vector<Address> greedy_order_parallel(const vector<Address>& points, const Address& start) {
  vector<Address> remaining = points;
  vector<Address> ordered;
  vector<double> dist(points.size());
  Address here = start;

  while (!remaining.empty()) {
    int n = (int)remaining.size();

    // the part we can share. (only worth starting threads when there is a lot to do)
#pragma omp parallel for if (n > 2000)
    for (int i = 0; i < n; ++i) {
      dist[i] = remaining[i].distance(here);
    }

    // finding the smallest one is done by one thread. Strictly smaller, so the first one wins a tie,
    // same as in the serial version.
    int best = 0;
    for (int i = 1; i < n; ++i) {
      if (dist[i] < dist[best]) {
        best = i;
      }
    }
    here = remaining[best];
    ordered.push_back(here);
    remaining.erase(remaining.begin() + best);
  }
  return ordered;
}

// for sorting the addresses from left to right
static bool is_left_of(const Address& a, const Address& b) {
  return a.get_x() < b.get_x();
}

vector<Address> greedy_order_strips(const vector<Address>& points, int number_of_strips) {
  if (number_of_strips < 1) {
    throw invalid_argument("need at least 1 strip");
  }
  vector<Address> sorted = points;
  sort(sorted.begin(), sorted.end(), is_left_of);

  int n = (int)sorted.size();
  vector<vector<Address>> strips(number_of_strips);
  vector<vector<Address>> routes(number_of_strips);
  for (int s = 0; s < number_of_strips; ++s) {
    int from = s * n / number_of_strips;
    int to = (s + 1) * n / number_of_strips;
    for (int i = from; i < to; ++i) {
      strips[s].push_back(sorted[i]);
    }
  }

  // every strip is its own little problem, so the threads can take one each
#pragma omp parallel for
  for (int s = 0; s < number_of_strips; ++s) {
    if (strips[s].empty()) {
      continue;
    }
    // start in the lowest address of an even strip and in the highest of an odd strip,
    // so the route zigzags up and down
    int entry = 0;
    for (int i = 1; i < (int)strips[s].size(); ++i) {
      bool lower = strips[s][i].get_y() < strips[s][entry].get_y();
      bool higher = strips[s][i].get_y() > strips[s][entry].get_y();
      if ((s % 2 == 0 && lower) || (s % 2 == 1 && higher)) {
        entry = i;
      }
    }
    Address first = strips[s][entry];
    strips[s].erase(strips[s].begin() + entry);

    routes[s].push_back(first);
    AddressList rest = AddressList(strips[s]).greedy_route(first);
    for (int i = 0; i < rest.size(); ++i) {
      routes[s].push_back(rest.get_address(i));
    }
  }

  vector<Address> result;
  for (int s = 0; s < number_of_strips; ++s) {
    for (int i = 0; i < (int)routes[s].size(); ++i) {
      result.push_back(routes[s][i]);
    }
  }
  return result;
}
