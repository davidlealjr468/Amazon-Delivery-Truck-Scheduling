#include "address.hpp"
#include "route.hpp"
#include "multi_route.hpp"
#include <iostream>
using namespace std;
#include <print>
#include <vector>
#include <random>
#include <cassert>

// exercise 52.9
// two trucks, and some of the houses are amazon prime so they have to be delivered by the
// truck they're on. how much longer does the total distance get when more houses are prime?

/* This function makes a route with n random houses. The first n_prime houses are amazon
 * prime orders so they can't be moved to the other truck. Then it does greedy and opt2 on
 * the route and returns it.*/
Route make_truck(int n, int n_prime, default_random_engine &generator) {
    uniform_real_distribution<double> distribution(0., 100.);
    Route deliveries;
    for (int i = 0; i < n; i++) {
        double x = distribution(generator);
        double y = distribution(generator);
        bool prime = i < n_prime;
        // 1000000 is the default deadline, we only care about prime here.
        deliveries.add_address(Address(x, y, 1000000, prime));
    }
    Route route = deliveries.greedy_route();
    route.opt2();
    return route;
}

// checks that every prime house that started on this truck is still on it.
bool primes_stayed(Route before, Route after) {
    for (int i = 0; i < before.size(); i++) {
        Address a = before.get_address(i);
        if (a.is_prime() && !after.contains(a))
            return false;
    }
    return true;
}

int main() {
    int n = 40; // houses per truck.
    int seeds = 10; // how many random cases to average over.
    vector<double> ratios = {0, 0.1, 0.25, 0.5, 0.75, 1.0}; // how many of the houses are prime.

    // pin_prime tells the two route swapping code that prime houses can't move.
    // equal lengths so both trucks keep the same number of houses. without it the swapping
    // ends up putting almost every house on one truck (see two_route_payoff).
    TwoRouteOptions options;
    options.set_pin_prime(true);
    options.set_equal_lengths(true);

    println("=== Two trucks, {} houses each, average of {} random cases ===", n, seeds);
    println("prime % | total before swapping | total after swapping | extra distance vs 0% prime");

    // total distance with no prime houses for every seed, so we can compare to it.
    vector<double> no_prime_total(seeds + 1);

    int m = ratios.size();
    for (int r = 0; r < m; r++) {
        int n_prime = ratios[r] * n + 0.5; // +0.5 so it rounds instead of chopping.
        double sum_before = 0;
        double sum_after = 0;
        double sum_extra = 0;

        for (int seed = 1; seed <= seeds; seed++) {
            // same seed means same houses for every ratio, only which ones are prime changes.
            default_random_engine generator(seed);
            Route truck1 = make_truck(n, n_prime, generator);
            Route truck2 = make_truck(n, n_prime, generator);
            Route start1 = truck1;
            Route start2 = truck2;

            double before = truck1.length() + truck2.length();

            // swap pieces between the trucks, then opt2 each truck again after.
            optimize_two_routes(truck1, truck2, options);
            truck1.opt2();
            truck2.opt2();
            double after = truck1.length() + truck2.length();

            // make sure no prime house got moved to the other truck.
            assert(primes_stayed(start1, truck1));
            assert(primes_stayed(start2, truck2));

            // the 0% row goes first so this is filled in before the other rows use it.
            if (r == 0)
                no_prime_total[seed] = after;

            sum_before += before;
            sum_after += after;
            sum_extra += 100 * (after / no_prime_total[seed] - 1);
        }

        println("{:6.0f}% | {:21.1f} | {:20.1f} | {:+.1f}%", 100 * ratios[r], sum_before / seeds,
                sum_after / seeds, sum_extra / seeds);
    }

    return 0;
}

// the more houses are prime the longer the total gets, because the trucks can't trade those
// houses anymore. 10% prime already made it about 6% longer and 50% prime made it about 24% longer.
// at 100% prime no swaps can happen at all so it's about 31% longer than with no prime.
