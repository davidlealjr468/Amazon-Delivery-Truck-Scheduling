#pragma once

#include "address.hpp"

#include <list>
#include <vector>

class LinkedAddressList {
private:
  std::list<Address> items;

public:
  LinkedAddressList(const std::vector<Address>& v);

  int size() const;
  double length() const;
  void reverse_range(int first, int last);
  std::vector<Address> to_vector() const;
};
