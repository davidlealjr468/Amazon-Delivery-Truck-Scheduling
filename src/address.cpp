#include "address.hpp"

#include <cmath>
#include <format>

using std::format;
using std::sqrt;
using std::string;

Address::Address(double x, double y, int deadline_, bool prime_)
  : xpos(x), ypos(y), deadline(deadline_), prime(prime_) {}

double Address::get_x() const { return xpos; }
double Address::get_y() const { return ypos; }
int Address::get_deadline() const { return deadline; }
bool Address::is_prime() const { return prime; }

double Address::distance(const Address& other) const {
  double dx = xpos - other.xpos;
  double dy = ypos - other.ypos;
  return sqrt(dx * dx + dy * dy);
}

string Address::as_string() const {
  return format("({},{})", xpos, ypos);
}

bool Address::operator==(const Address& other) const {
  return xpos == other.xpos && ypos == other.ypos;
}

Address depot_address() { return Address(0.0, 0.0); }
