// stub for Person A (A2)
#pragma once

#include <string>

class Address {
private:
  double xpos, ypos;
  int deadline;
  bool prime;

public:
  Address(double x, double y, int deadline = 1000000, bool prime = false);

  double get_x() const;
  double get_y() const;
  int get_deadline() const;
  bool is_prime() const;

  double distance(const Address& other) const;
  std::string as_string() const;
  bool operator==(const Address& other) const;
};

Address depot_address();
