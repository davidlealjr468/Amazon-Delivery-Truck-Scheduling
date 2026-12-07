#pragma once

#include "address.hpp"

#include <string>
#include <vector>

double path_length(const std::vector<Address>& points);

class AddressList {
protected:
  std::vector<Address> items;

public:
  AddressList();
  AddressList(const std::vector<Address>& v);

  bool add_address(const Address& a);
  bool contains(const Address& a) const;

  int size() const;
  const Address& at(int i) const;
  const std::vector<Address>& get_items() const;

  double length() const;
  int index_closest_to(const Address& target) const;
  void reverse_range(int first, int last);

  AddressList greedy_route(const Address& start) const;
  AddressList greedy_route() const;
  AddressList greedy_route_flags(const Address& start) const;

  std::string as_string() const;
};
