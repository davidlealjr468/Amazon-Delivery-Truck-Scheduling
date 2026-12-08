#include "address.hpp"
#include <iostream>
using namespace std;
#include <cmath>
#include <sstream> // for printing out the address as a string

Address::Address(double x_in, double y_in) {
    x = x_in;
    y = y_in;
}

// distance in a straight line between this house and the other house.
double Address::distance(Address other) {
    double dx = x - other.x;
    double dy = y - other.y;
    return sqrt(dx * dx + dy * dy);
}

// two houses are the same if both x and y match.
bool Address::operator==(Address other) {
    return x == other.x && y == other.y;
}

// turn the address into a string like (x,y) so it can be printed.
// used the sstream lib again like in the eigen homework.
string Address::as_string() {
    ostringstream s;
    s << "(" << x << "," << y << ")";
    return s.str();
}
