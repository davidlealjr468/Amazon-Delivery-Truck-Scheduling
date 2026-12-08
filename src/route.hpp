#ifndef ROUTE_HPP
#define ROUTE_HPP

#include "address.hpp"
#include "address_list.hpp"
#include <random>
using namespace std;
#include <omp.h> // For OpenMP parallelism

// header file for the Route class.
// a route is an address list that starts and ends at the depot. it inherits from
// AddressList but the depot always stays first and last.
class Route : public AddressList
{
public:
    Route();
    void add_address(Address a);
    // Route has its own Reverse and remove_address so the depot can't get moved or taken out.
    void Reverse(int first, int last);
    void remove_address(int index);
    Route greedy_route();
    void replace(vector<Address> v);
    void opt2();
    void opt2_parallel();
};

// makes a route with n houses at random spots. used by main, prime and two_route_payoff.
Route random_route(int n, default_random_engine &generator);

#endif
