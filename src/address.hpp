#ifndef ADDRESS_HPP
#define ADDRESS_HPP

#include <string>
using namespace std;

// header file for the Address class.
// an address is a house with an x and y coordinate. the depot is at (0,0).
class Address
{
private:
    double x, y;
    int deadline; // last day the package can be delivered.
    bool prime; // true if it's an amazon prime order.

public:
    // deadline and prime have default values so Address(x, y) still works like before.
    Address(double x_in, double y_in, int deadline_in = 1000000, bool prime_in = false);
    double get_x() const;
    double get_y() const;
    int get_deadline() const;
    bool is_prime() const;
    double distance(Address other) const;
    bool operator==(Address other) const; // overload so we can check if two houses are the same.
    string as_string() const;
};

// gives back the depot, which is always at (0,0).
Address depot_address();

#endif
