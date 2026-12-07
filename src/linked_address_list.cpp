#include "linked_address_list.hpp"

#include <algorithm>
#include <iterator>
#include <stdexcept>

using std::advance;
using std::list;
using std::out_of_range;
using std::reverse;
using std::vector;

LinkedAddressList::LinkedAddressList(const vector<Address>& v) {
  for (int i = 0; i < (int)v.size(); ++i) {
    items.push_back(v[i]);
  }
}

int LinkedAddressList::size() const { return (int)items.size(); }

double LinkedAddressList::length() const {
  if (items.empty()) {
    return 0.0;
  }
  double total = 0.0;
  list<Address>::const_iterator previous = items.begin();
  list<Address>::const_iterator it = items.begin();
  ++it;
  for (; it != items.end(); ++it) {
    total += previous->distance(*it);
    previous = it;
  }
  return total;
}

void LinkedAddressList::reverse_range(int first, int last) {
  if (first < 0 || first > last || last > (int)items.size()) {
    throw out_of_range("LinkedAddressList::reverse_range");
  }
  list<Address>::iterator a = items.begin();
  advance(a, first); // walking to position first is the slow part with a list
  list<Address>::iterator b = a;
  advance(b, last - first);
  reverse(a, b);
}

vector<Address> LinkedAddressList::to_vector() const {
  vector<Address> v;
  for (list<Address>::const_iterator it = items.begin(); it != items.end(); ++it) {
    v.push_back(*it);
  }
  return v;
}
