#include "route.hpp"
#include "utils.hpp"
#include <algorithm>
#include <vector>
#include <iostream>
using namespace std;
#include <print>

/* This function takes n and n_prime and makes a route with n houses at random spots
 * between 0 and 100. The first n_prime houses are amazon prime orders. Then it returns
 * the route. It uses the random numbers from utils so the whole project uses the same ones.*/
Route random_route(int n, int n_prime) {
    Route deliveries;
    for (int i = 0; i < n; i++) {
        double x = random_real(0., 100.);
        double y = random_real(0., 100.);
        bool prime = i < n_prime;
        // 1000000 is the default deadline, it doesn't matter here.
        deliveries.add_address(Address(x, y, 1000000, prime));
    }
    return deliveries;
}

// every route starts with the depot at the beginning and the end.
Route::Route() {
    addresses.push_back(depot_address());
    addresses.push_back(depot_address());
}

// start with just the two depots and then add every stop in between them.
Route::Route(vector<Address> stops) {
    addresses.push_back(depot_address());
    addresses.push_back(depot_address());
    int n = stops.size();
    for (int i = 0; i < n; i++) {
        add_address(stops[i]);
    }
}

// put the new house right before the last depot so the depot stays at the end.
void Route::add_address(Address a) {
    if (contains(a)) {
        println("Address {} is already on the route", a.as_string());
        return;
    }
    addresses.insert(addresses.end() - 1, a);
}

// same as Reverse from AddressList but only for the houses in between the two depots.
void Route::Reverse(int first, int last) {
    int n = addresses.size();
    if (first < 1 || last > n - 2)
        return;
    AddressList::Reverse(first, last);
}

// same as remove_address from AddressList but it won't take out either depot.
void Route::remove_address(int index) {
    int n = addresses.size();
    if (index < 1 || index > n - 2) {
        println("Route::remove_address: can't take out the depot");
        return;
    }
    AddressList::remove_address(index);
}

Route Route::greedy_route() {
    // take out every house except the two depots.
    vector<Address> stops;
    int n = addresses.size();
    for (int i = 1; i < n - 1; i++) {
        stops.push_back(addresses[i]);
    }

    // call the greedy_route from AddressList on just the houses.
    AddressList ordered = AddressList(stops).greedy_route();

    // put the houses back in between the depots in the new order.
    Route route;
    for (int i = 0; i < ordered.size(); i++) {
        route.add_address(ordered.get_address(i));
    }

    return route;
}

// swaps in a whole new order of stops. the two truck code and opt2_fast use this.
// the new order has to start and end at the depot or else it doesn't get used.
void Route::replace(vector<Address> v) {
    int n = v.size();
    if (n < 2 || !(v[0] == depot_address()) || !(v[n - 1] == depot_address())) {
        println("Route::replace: the depot has to be first and last");
        return;
    }
    addresses = v;
}

/* This function tries flipping every part of the route from i to k. If the route
 * gets shorter it keeps the flip, if not it flips it back. Then it keeps doing that
 * until none of the flips make the route shorter anymore.*/
void Route::opt2() {
    int n = addresses.size();
    if (n < 4)
        return;

    bool improved = true;
    int max_loops = 10000; // stops the while loop so it can't go on forever.
    int loops = 0; // keeps count of how many times we went through the whole route.

    while (improved && loops < max_loops) {
        improved = false;
        loops++;

        // i starts at 1 and k stops before n-1 so the depots never get moved.
        for (int i = 1; i < n - 2; i++) {
            for (int k = i + 1; k < n - 1; k++) {
                double old_length = length();
                Reverse(i, k);
                double new_length = length();

                // I had to subtract a really small number because two routes that are the
                // same length can come out a tiny bit different and then it flips forever.
                if (new_length < old_length - 0.000001) {
                    improved = true;
                } else {
                    Reverse(i, k);
                }
            }
        }
    }
}

/* Same thing as opt2 but split up between threads with openmp tasks. The threads
 * can't all flip the real route at the same time, so they just look for the best
 * flip and then that one flip happens after all the threads are done.*/
void Route::opt2_parallel() {
    int n = addresses.size();
    if (n < 4)
        return;

    bool improved = true;
    int max_loops = 10000;
    int loops = 0;

    while (improved && loops < max_loops) {
        improved = false;
        loops++;

        double old_length = length();
        double best_saved = 0.0; // how much shorter the best flip makes the route.
        int best_i = -1; // -1 means no flip was found yet.
        int best_k = -1;

        // one thread makes the tasks and then all the threads work on them.
        #pragma omp parallel
        #pragma omp single
        for (int i = 1; i < n - 2; i++) {
            // make a task for every i. firstprivate gives each task its own copy of i.
            #pragma omp task firstprivate(i)
            {
                // every task flips its own copy of the route so it doesn't mess up the real one.
                vector<Address> test = addresses;
                double my_best = 0.0; // best flip this task found.
                int my_k = -1;

                for (int k = i + 1; k < n - 1; k++) {
                    reverse(test.begin() + i, test.begin() + k + 1);

                    double new_length = path_length(test);
                    double saved = old_length - new_length;
                    if (saved > my_best + 0.000001) {
                        my_best = saved;
                        my_k = k;
                    }

                    // flip it back so it's ready for the next k.
                    reverse(test.begin() + i, test.begin() + k + 1);
                }

                // critical makes sure only one thread changes the best flip at a time.
                if (my_k != -1) {
                    #pragma omp critical
                    {
                        if (my_best > best_saved) {
                            best_saved = my_best;
                            best_i = i;
                            best_k = my_k;
                        }
                    }
                }
            }
        }

        // all the tasks are done by here so now we can do the best flip on the real route.
        if (best_i != -1) {
            Reverse(best_i, best_k);
            improved = true;
        }
    }
}
