#include "address.hpp"
#include "address_list.hpp"
#include "route.hpp"
#include <iostream>
using namespace std;
#include <print>
#include <random>
#include <chrono>
#include <cassert>

/* This function takes n and the random generator and makes a route with n houses
 * at random spots between 0 and 100, then returns the route.*/
Route random_route(int n, default_random_engine &generator) {
    // specify the range of numbers we want i.e. from 0 to 100
    uniform_real_distribution<double> distribution(0., 100.);
    Route deliveries;
    for (int i = 0; i < n; i++) {
        double x = distribution(generator);
        double y = distribution(generator);
        deliveries.add_address(Address(x, y));
    }
    return deliveries;
}

int main() {
    using myclock = chrono::high_resolution_clock;
    // no seed so the random houses are the same every time i run it.
    default_random_engine generator;

    // exercise 52.1
    println("=== Address ===");
    Address one(1., 1.), two(2., 2.);
    println("Distance: {}", one.distance(two));

    // exercise 52.2
    AddressList my_list;
    my_list.add_address(Address(3, 3));
    my_list.add_address(Address(1, 1));
    my_list.add_address(Address(2, 2));
    int closest = my_list.index_closest_to(Address(0, 0)); // index of the house closest to the depot.
    println("Address 1 should be closest to the depot. Check: {}", closest);
    assert(closest == 1);

    // (2,2) is already on the list so it shouldn't get added again.
    my_list.add_address(Address(2, 2));
    assert(my_list.size() == 3);

    // exercise 52.3
    println("");
    println("=== Route from depot to depot ===");
    Route line;
    line.add_address(Address(2, 0));
    line.add_address(Address(1, 0));
    line.add_address(Address(3, 0));
    println("{} has length {}", line.as_string(), line.length());
    assert(line.length() == 8);

    Route line_greedy = line.greedy_route();
    println("Greedy scheduling: {} should have length 6: {}", line_greedy.as_string(), line_greedy.length());
    assert(line_greedy.length() == 6);

    // square5 test from the book
    println("");
    println("=== Square5 ===");
    Route deliveries;
    deliveries.add_address(Address(0, 5));
    deliveries.add_address(Address(5, 0));
    deliveries.add_address(Address(5, 5));
    println("Travel in order: {}", deliveries.length());
    assert(deliveries.size() == 5); // 3 houses plus the depot at the start and end.
    Route route = deliveries.greedy_route();
    assert(route.size() == 5);
    double len = route.length();
    println("Square route: {} has length {}", route.as_string(), len);
    assert(len == 20);

    // exercise 52.4
    println("");
    println("=== Opt2 ===");
    Route flip;
    flip.add_address(Address(-2, 0));
    flip.add_address(Address(-1, 0));
    flip.add_address(Address(1, 0));
    flip.add_address(Address(2, 0));
    println("Original list: {} length={}", flip.as_string(), flip.length());
    assert(flip.length() == 8);

    // flip the middle two on purpose to make the route worse, then see if opt2 fixes it.
    flip.Reverse(2, 3);
    println("flip middle two addresses: {} length={}", flip.as_string(), flip.length());
    assert(flip.length() == 12);

    flip.opt2();
    println("after Opt2: {} length={}", flip.as_string(), flip.length());
    assert(flip.length() < 12);

    // exercise 52.7
    // compare opt2 starting from the given list and starting from the greedy route.
    println("");
    println("Hundred houses: Opt2 on the given list vs on the greedy route");
    Route houses = random_route(100, generator);
    println("Route in order has length {}", houses.length());

    // copy the route first so the original order doesn't get changed.
    Route given_opt2 = houses;
    given_opt2.opt2();
    println("Opt2 on the given list has length {}", given_opt2.length());

    Route greedy = houses.greedy_route();
    println("Greedy route has length {}", greedy.length());

    Route greedy_opt2 = greedy;
    greedy_opt2.opt2();
    println("Opt2 on the greedy route has length {}", greedy_opt2.length());

    // parallel bonus
    // time regular opt2 and parallel opt2 on the same route. this part takes a while to run.
    println("");
    println("Opt2 vs parallel Opt2 (500 houses, starting from greedy)");
    Route big = random_route(500, generator).greedy_route();
    Route big_parallel = big;
    println("Greedy route has length {}", big.length());

    auto start_time = myclock::now();
    big.opt2();
    auto duration = myclock::now() - start_time;
    auto opt2_time = chrono::duration_cast<chrono::microseconds>(duration);
    println("Opt2 done in {} microseconds. Final length: {}", opt2_time.count(), big.length());

    start_time = myclock::now();
    big_parallel.opt2_parallel();
    duration = myclock::now() - start_time;
    auto parallel_time = chrono::duration_cast<chrono::microseconds>(duration);
    println("Parallel Opt2 done in {} microseconds. Final length: {}", parallel_time.count(), big_parallel.length());

    return 0;
}

// opt2 on the given list and opt2 on the greedy route ended up almost the same length
// (849 vs 850), so where you start doesn't really change how good the final route is.
// parallel opt2 found a shorter route than regular opt2 because it always picks the best flip,
// but it was slower since it only does one flip each time it goes through the route.
// it gets a lot faster with more threads though, 16 threads was almost 9 times faster than 1.
