#include "route.hpp"

#include <stdexcept>

using std::invalid_argument;
using std::vector;

Route::Route() {
  items.push_back(depot_address());
  items.push_back(depot_address());
}

bool Route::add_address(const Address& a) {
  if (contains(a)) {
    return false;
  }
  // goes in front of the last stop, which is the depot
  items.insert(items.end() - 1, a);
  return true;
}

Route Route::greedy_route() const {
  // only the stops between the two depots get reordered
  vector<Address> inner;
  for (int i = 1; i < (int)items.size() - 1; ++i) {
    inner.push_back(items[i]);
  }
  AddressList ordered = AddressList(inner).greedy_route(depot_address());

  Route result;
  for (int i = 0; i < ordered.size(); ++i) {
    result.add_address(ordered.at(i));
  }
  return result;
}

void Route::replace(const vector<Address>& v) {
  if (v.size() < 2 || !(v.front() == depot_address()) || !(v.back() == depot_address())) {
    throw invalid_argument("Route::replace: depot must be first and last");
  }
  items = v;
}
