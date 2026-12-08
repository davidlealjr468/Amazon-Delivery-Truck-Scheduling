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

public:
    Address(double x_in, double y_in);
    double distance(Address other);
    bool operator==(Address other); // overload so we can check if two houses are the same.
    string as_string();
};

#endif
