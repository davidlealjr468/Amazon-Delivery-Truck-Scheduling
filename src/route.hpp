// stub for Person A (A3)
#pragma once

#include "address_list.hpp"

class Route : public AddressList {
public:
  Route();

  bool add_address(const Address& a);
  Route greedy_route() const;
  void replace(const std::vector<Address>& v);
};
