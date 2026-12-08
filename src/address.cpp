#include "address.hpp"
#include <iostream>
using namespace std;
#include <cmath>
#include <sstream> // for printing out the address as a string

Address::Address(double x_in, double y_in, int deadline_in, bool prime_in) {
    x = x_in;
    y = y_in;
    deadline = deadline_in;
    prime = prime_in;
}

double Address::get_x() const {
    return x;
}

double Address::get_y() const {
    return y;
}

int Address::get_deadline() const {
    return deadline;
}

bool Address::is_prime() const {
    return prime;
}

// distance in a straight line between this house and the other house.
double Address::distance(Address other) const {
    double dx = x - other.x;
    double dy = y - other.y;
    return sqrt(dx * dx + dy * dy);
}

// two houses are the same if both x and y match.
bool Address::operator==(Address other) const {
    return x == other.x && y == other.y;
}

// turn the address into a string like (x,y) so it can be printed.
// used the sstream lib again like in the eigen homework.
string Address::as_string() const {
    ostringstream s;
    s << "(" << x << "," << y << ")";
    return s.str();
}

Address depot_address() {
    return Address(0, 0);
}
