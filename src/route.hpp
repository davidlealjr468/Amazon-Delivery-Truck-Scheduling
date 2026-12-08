#ifndef ROUTE_HPP
#define ROUTE_HPP

#include "address.hpp"
#include "address_list.hpp"
using namespace std;
#include <omp.h> // For OpenMP parallelism

// header file for the Route class.
// a route is an address list that starts and ends at the depot. it inherits from
// AddressList but the depot always stays first and last.
class Route : public AddressList
{
public:
    Route();
    Route(vector<Address> stops); // makes a route that goes depot, all the stops, depot.
    // override means these replace the AddressList versions, even when a Route is used as an
    // AddressList, so the depot can't get moved or taken out.
    void add_address(Address a) override;
    void Reverse(int first, int last) override;
    void remove_address(int index) override;
    Route greedy_route();
    void replace(vector<Address> v);
    void opt2();
    void opt2_parallel();
};

// makes a route with n houses at random spots. the first n_prime of them are amazon prime.
// call seed_rng from utils first to pick which random houses you get.
Route random_route(int n, int n_prime = 0);

#endif
