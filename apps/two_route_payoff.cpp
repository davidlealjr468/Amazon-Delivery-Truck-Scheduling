#include "address.hpp"
#include "route.hpp"
#include "multi_route.hpp"
#include <iostream>
using namespace std;
#include <print>
#include <string>
#include <random>
#include <chrono>

// exercise 52.8
// the book says more flexibility in the two route swaps means a longer runtime and asks
// if it pays off. so this runs the 4 settings from two_trucks on a bunch of random routes
// and compares how much distance they save to how long they take.

int main() {
    using myclock = chrono::high_resolution_clock;
    int n = 30; // houses per truck.
    int seeds = 10; // how many random cases to average over.

    // the 4 settings, from least flexible to most flexible (same ones as in two_trucks).
    TwoRouteOptions single;
    single.set_max_segment(1);
    single.set_allow_reversal(false);
    TwoRouteOptions equal;
    equal.set_equal_lengths(true);
    TwoRouteOptions no_reverse;
    no_reverse.set_allow_reversal(false);
    TwoRouteOptions everything;

    string names[4] = {"single stops, no reversal", "equal lengths, reversal allowed",
                       "free lengths, no reversal", "free lengths, reversal allowed"};
    TwoRouteOptions settings[4] = {single, equal, no_reverse, everything};

    println("=== Two trucks, {} houses each, average of {} random cases ===", n, seeds);
    println("both trucks already had greedy and opt2 done, so this is only what the swapping adds.");
    println("setting                          | distance saved | swaps | candidates looked at | time (microseconds)");

    for (int k = 0; k < 4; k++) {
        double sum_saved = 0;
        double sum_swaps = 0;
        double sum_candidates = 0;
        double sum_time = 0;

        for (int seed = 1; seed <= seeds; seed++) {
            // same seed means every setting gets the exact same two trucks.
            default_random_engine generator(seed);
            Route truck1 = random_route(n, generator).greedy_route();
            Route truck2 = random_route(n, generator).greedy_route();
            truck1.opt2();
            truck2.opt2();

            auto start_time = myclock::now();
            TwoRouteResult result = optimize_two_routes(truck1, truck2, settings[k]);
            auto duration = myclock::now() - start_time;
            auto time = chrono::duration_cast<chrono::microseconds>(duration);

            sum_saved += 100 * (1 - result.get_after() / result.get_before());
            sum_swaps += result.get_swaps();
            sum_candidates += result.get_evaluated();
            sum_time += time.count();
        }

        println("{:<32} | {:13.1f}% | {:5.1f} | {:20.0f} | {:19.0f}", names[k], sum_saved / seeds,
                sum_swaps / seeds, sum_candidates / seeds, sum_time / seeds);
    }

    return 0;
}

// swapping single stops already saves about 8% and it's the fastest one. equal lengths with
// reversal saves about the same (8.2%) but looks at 10 times more candidates and takes about 15
// times longer, so the extra flexibility doesn't really pay off.
// free lengths was actually worse (2.6%). the swapping code takes the first swap that helps, so
// with free lengths it probably grabs a big piece early and then gets stuck.
