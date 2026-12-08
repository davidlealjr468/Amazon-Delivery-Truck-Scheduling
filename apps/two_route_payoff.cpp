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
    println("opt2 gets done again on both trucks after the swapping so every setting is fair.");
    println("setting                          | distance saved | swaps | candidates looked at | time (microseconds) | houses on the bigger truck");

    for (int k = 0; k < 4; k++) {
        double sum_saved = 0;
        double sum_swaps = 0;
        double sum_candidates = 0;
        double sum_time = 0;
        double sum_bigger = 0; // how many houses the busier truck ends up with.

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

            truck1.opt2();
            truck2.opt2();
            double after = truck1.length() + truck2.length();

            // size() counts the depot twice so take 2 off.
            int houses1 = truck1.size() - 2;
            int houses2 = truck2.size() - 2;
            if (houses1 > houses2)
                sum_bigger += houses1;
            else
                sum_bigger += houses2;

            sum_saved += 100 * (1 - after / result.get_before());
            sum_swaps += result.get_swaps();
            sum_candidates += result.get_evaluated();
            sum_time += time.count();
        }

        println("{:<32} | {:13.1f}% | {:5.1f} | {:20.0f} | {:19.0f} | {:26.1f}", names[k], sum_saved / seeds,
                sum_swaps / seeds, sum_candidates / seeds, sum_time / seeds, sum_bigger / seeds);
    }

    return 0;
}

// equal lengths with reversal saved 21% compared to 10.8% for just swapping single stops. it looks
// at about 10 times more candidates and takes about 10 times longer, but that's still only a couple
// milliseconds, so the extra flexibility does pay off.
// free lengths saved the most (26%) but only because it puts about 58 of the 60 houses on one truck.
// one long trip is shorter than two trips that both go out from the depot and back, so if the only
// goal is total distance it just gives everything to one truck. that isn't a real answer for two
// trucks out on the same day, which is why prime.cpp uses equal lengths.
