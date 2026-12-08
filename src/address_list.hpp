#ifndef ADDRESS_LIST_HPP
#define ADDRESS_LIST_HPP

#include "address.hpp"
#include <vector>
#include <string>
using namespace std;

// adds up the distance going through the addresses in order.
// AddressList, opt2_parallel, the two truck code and dynamic all use this.
// const & so the vector doesn't get copied every time.
double path_length(const vector<Address> &points);

// header file for the AddressList class.
class AddressList
{
// had to make this protected instead of private so Route can use it when it inherits.
protected:
    vector<Address> addresses;

public:
    AddressList();
    AddressList(vector<Address> v); // makes a list out of a vector of addresses.
    bool contains(Address a);
    // virtual so that if a Route gets used as an AddressList, Route's own version still runs
    // and the depot can't get moved. same for remove_address and Reverse.
    virtual void add_address(Address a);
    virtual void remove_address(int index);
    Address get_address(int index);
    vector<Address> get_items();
    int size();
    double length();
    int index_closest_to(Address a);
    AddressList greedy_route();
    AddressList greedy_route(Address start);
    AddressList greedy_route_flags(Address start);
    // named it Reverse with a capital R because reverse() is already a thing in algorithm.
    virtual void Reverse(int first, int last);
    string as_string();
};

#endif
