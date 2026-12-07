#include "address_list.hpp"

#include <algorithm>
#include <stdexcept>

using std::out_of_range;
using std::reverse;
using std::runtime_error;
using std::string;
using std::vector;

double path_length(const vector<Address>& points) {
  double total = 0.0;
  for (int i = 1; i < (int)points.size(); ++i) {
    total += points[i - 1].distance(points[i]);
  }
  return total;
}

AddressList::AddressList() {}

AddressList::AddressList(const vector<Address>& v) : items(v) {}

bool AddressList::contains(const Address& a) const {
  for (int i = 0; i < (int)items.size(); ++i) {
    if (items[i] == a) {
      return true;
    }
  }
  return false;
}

bool AddressList::add_address(const Address& a) {
  // two deliveries to the same address makes no sense, so say no
  if (contains(a)) {
    return false;
  }
  items.push_back(a);
  return true;
}

int AddressList::size() const { return (int)items.size(); }

const Address& AddressList::at(int i) const {
  if (i < 0 || i >= (int)items.size()) {
    throw out_of_range("AddressList::at");
  }
  return items[i];
}

const vector<Address>& AddressList::get_items() const { return items; }

double AddressList::length() const { return path_length(items); }

int AddressList::index_closest_to(const Address& target) const {
  if (items.empty()) {
    throw runtime_error("index_closest_to: the list is empty");
  }
  int best = 0;
  double best_dist = items[0].distance(target);
  for (int i = 1; i < (int)items.size(); ++i) {
    double d = items[i].distance(target);
    // strictly smaller, so with a tie the first one stays
    if (d < best_dist) {
      best_dist = d;
      best = i;
    }
  }
  return best;
}

void AddressList::reverse_range(int first, int last) {
  if (first < 0 || first > last || last > (int)items.size()) {
    throw out_of_range("AddressList::reverse_range");
  }
  reverse(items.begin() + first, items.begin() + last);
}

AddressList AddressList::greedy_route(const Address& start) const {
  vector<Address> remaining = items; // working copy, we erase from this one
  vector<Address> ordered;
  Address here = start;

  while (!remaining.empty()) {
    int best = 0;
    double best_dist = remaining[0].distance(here);
    for (int i = 1; i < (int)remaining.size(); ++i) {
      double d = remaining[i].distance(here);
      if (d < best_dist) {
        best_dist = d;
        best = i;
      }
    }
    here = remaining[best];
    ordered.push_back(here);
    remaining.erase(remaining.begin() + best);
  }
  return AddressList(ordered);
}

AddressList AddressList::greedy_route() const {
  return greedy_route(depot_address());
}

AddressList AddressList::greedy_route_flags(const Address& start) const {
  vector<bool> done(items.size(), false);
  vector<Address> ordered;
  Address here = start;

  for (int step = 0; step < (int)items.size(); ++step) {
    int best = -1;
    double best_dist = 0.0;
    for (int i = 0; i < (int)items.size(); ++i) {
      if (done[i]) {
        continue;
      }
      double d = items[i].distance(here);
      if (best == -1 || d < best_dist) {
        best_dist = d;
        best = i;
      }
    }
    done[best] = true;
    here = items[best];
    ordered.push_back(here);
  }
  return AddressList(ordered);
}

string AddressList::as_string() const {
  string s;
  for (int i = 0; i < (int)items.size(); ++i) {
    if (i > 0) {
      s += " ";
    }
    s += items[i].as_string();
  }
  return s;
}
