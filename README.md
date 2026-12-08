# Amazon Delivery Truck Scheduling

COE 322 final project (Project 52 from Victor Eijkhout's *Introduction to Scientific Programming*), written in C++23.

**Status:** every exercise in the chapter has code and tests, and all programs build and run. The written report is in `writeup/writeup.tex`.

## Overview

A delivery truck has to visit a list of addresses and come back to the depot. We want to make the route as short as possible. Finding the best route is the Traveling Salesman Problem (TSP), which is NP-hard, so for long lists we settle for good heuristics instead of the exact answer.

The project starts with a basic route and adds pieces one at a time: a greedy route, a route-improvement heuristic (Opt2), two trucks, Amazon Prime constraints, and new deliveries arriving over time. At each step we measure how much shorter the route gets and how long the program takes to run.

## Problem statement

The chapter points out two ways Amazon's version differs from the plain TSP:

- A customer is promised a *window* of days for delivery, so a truck can split its list into sublists and drive shorter tours instead of one long sweep.
- Prime customers are guaranteed delivery the next day, which limits which addresses can be moved between days or trucks.

## What each chapter item maps to

| Chapter item | Where |
|---|---|
| Ex 52.1 `Address` (coordinates, distance, last-delivery-date field) | `src/address.*`, tested in `apps/main.cpp` |
| Ex 52.2 `AddressList` (`add_address`, `length`, `index_closest_to`) | `src/address_list.*`, tested in `apps/main.cpp` |
| Sec 52.2.2 `Route` with the depot fixed first and last, no duplicate addresses | `src/route.*`, tested in `apps/main.cpp` |
| Ex 52.3 greedy route for `AddressList` and `Route` | `AddressList::greedy_route`, `Route::greedy_route` (plus `greedy_route_flags`, the done-flag version, as a cross-check) |
| Ex 52.4 Opt2 | `Route::opt2` (flip, recompute the length, flip back if not shorter), tested in `apps/main.cpp` |
| Ex 52.5 complexity of Opt2 vs trying every order | `apps/complexity.cpp`, `src/opt2_fast.*` |
| Ex 52.6 (optional) linked list | `src/linked_address_list.*`, `src/opt2_inplace.*`, `apps/list_vs_vector.cpp` |
| Ex 52.7 Opt2 from the given list vs from greedy | `apps/greedy_vs_opt2.cpp` (6 sizes, 10 random cases each). `apps/main.cpp` also prints one 100 house case |
| Ex 52.8 Opt2 on two routes, figure 52.3 case | `src/multi_route.*`, `apps/two_trucks.cpp` |
| Ex 52.8 "does it pay off?" | `apps/two_route_payoff.cpp` |
| Ex 52.9 Prime | `apps/prime.cpp` (uses the `pin_prime` option of `multi_route`) |
| Ex 52.10 new deliveries every day | `src/dynamic.*`, `apps/dynamic.cpp` |
| Sec 52.7 bonus: OpenMP tasks for Opt2 | `Route::opt2_parallel`, speedup on 1 to 16 threads in `apps/parallel_opt2.cpp` |
| Sec 52.7 bonus: parallel greedy | `src/parallel_greedy.*`, `apps/parallel_greedy.cpp` |
| Sec 52.8 ethics | `writeup/writeup.tex` |
| Tests | `tests/test_all.cpp` (fast), `apps/main.cpp` (chapter cases, asserts) and `apps/prime.cpp` (asserts) |

## Design

| Piece | What it does |
|---|---|
| `Address` | (x, y) coordinates, straight-line distance, a last-delivery-day field (`deadline`, used by the dynamic simulation) and a Prime flag (used by Ex 52.9) |
| `AddressList` | Holds a `vector<Address>` (contains it instead of inheriting from it). `add_address` refuses an address that is already on the list, and the constructor that takes a vector goes through `add_address` too |
| `Route` | Inherits from `AddressList`. The depot (0,0) is put in first and last by the constructor, `add_address` always inserts before the last depot, and `Route` has its own `Reverse` and `remove_address` that refuse to touch the first or last spot. These three are `virtual` in `AddressList` and `override` in `Route`, so the depot stays put even when a `Route` is used as an `AddressList` |
| Greedy | Start at the depot, repeatedly go to the closest address not yet visited (works on a copy and removes visited addresses) |
| Opt2 | For every pair i < k (depots excluded), reverse the stops i..k and keep it if the whole route got shorter, otherwise reverse it back. Repeat until nothing improves |
| `opt2_fast` | Same scan order, but only compares the two edges that change, so it does not recompute the whole length. Ends at the same length as `Route::opt2` |
| `opt2_parallel` | OpenMP tasks, one task per i. Each task finds its best k on its own copy of the route, then the best flip of the whole pass is done after all tasks finish |
| Two routes | Swap a piece of route 1 with a piece of route 2. Options: single stops, equal-length pieces, free lengths, reversed pieces allowed or not, Prime addresses pinned |

## Build and run

Needs a compiler with `<print>` (g++ 14 or newer) and OpenMP.

```
cmake -B build
cmake --build build
cd build
./test_all              # all the tests, a few seconds
./amazon_project        # chapter tests (assert) + one Ex 52.7 case + parallel Opt2 timing (slow)
./greedy_vs_opt2        # Ex 52.7, 6 sizes x 10 random cases
./two_trucks            # Ex 52.8, figure 52.3
./two_route_payoff      # Ex 52.8, does it pay off
./prime                 # Ex 52.9
./complexity            # Ex 52.5   (--quick for a shorter run)
./list_vs_vector        # Ex 52.6   (--quick for a shorter run)
./dynamic [seeds]       # Ex 52.10
./parallel_greedy [N] [strips]
./parallel_opt2         # Sec 52.7 bonus, 400 houses on 1 to 16 threads
ctest                   # runs test_all and amazon_project
```

There is also a plain `Makefile` (`make`, `make test`, `make test_long`) that builds the same programs.

`run_all.sh` runs every program and saves the output in `results/`. `run_parallel.sh` runs `parallel_greedy` on 1 to 16 threads.

## Inputs and outputs

All addresses are generated in the programs, either hardcoded (the chapter's test cases) or random from the one shared generator in `utils` with a fixed seed, so every run gives the same addresses. Each program prints its results as a table.

## Testing and validation

`amazon_project` checks the chapter's sample outputs with `assert`, and `prime` checks with `assert` that no Prime address ever changes truck. `tests/test_all.cpp` (plain C++, no test library, 78 checks) covers `Address`, `AddressList`, `Route` (including that the depot stays put when a `Route` is used as an `AddressList`), both greedy versions, Opt2, `opt2_fast`, the linked list, `opt2_parallel`, the two-route code (figure 52.3, equal lengths, Prime pinned), parallel greedy and the daily-orders simulation.

| Check | Expected (chapter) | Ours |
|---|---|---|
| Distance from (1,1) to (2,2) | 1.41421 | 1.41421 ✅ |
| Route (0,0), (2,0), (1,0), (3,0), (0,0) in order | 8 | 8 ✅ |
| Greedy on those addresses | 6 | 6 ✅ |
| Square (0,5), (5,0), (5,5) in input order | 24.1421 | 24.1421 ✅ |
| Greedy on that square | 20, size 5 | 20, size 5 ✅ |
| (0,0) (-2,0) (-1,0) (1,0) (2,0) (0,0) | 8, flip middle two gives 12 | 8 and 12 ✅, then Opt2 brings it back to 8 |
| Two-route example (figure 52.3) | 19.6251 to 18.389 | 19.6251 ✅. With single stops the first swap gives exactly 18.389 (9.81256 + 8.57649, same as the chapter), then a second swap goes on to 18.3246 |

Cross-checks in `tests/test_all.cpp`: `greedy_route_flags` gives the same route as `greedy_route` (20 random sets and a grid with many ties), `opt2_fast` ends at the same length as `Route::opt2` on 20 out of 20 random routes, Opt2 on the linked list ends at the same length too, and the parallel greedy scan gives the same route as the serial greedy.

## Results

Measured on WSL Ubuntu 22.04, g++ 14.3, 16 threads, Release build. Times will be different on other machines.

**Ex 52.7** (`greedy_vs_opt2`, average of 10 random cases for each size): greedy is 42% shorter than the given order at 10 houses and 87% shorter at 200, and Opt2 shortens the greedy route by another 10 to 16%. For 10 and 25 houses the two starts end at about the same length (greedy start wins 5 and 4 times out of 10). From 50 houses on, starting from greedy wins 8 or 9 times out of 10, the final route is 2 to 4% shorter, and it takes less time. `amazon_project` also prints one 100 house case: in order 5075, Opt2 on the given order 870.4, greedy 997.3, Opt2 on the greedy route 846.0.

**Ex 52.5:** greedy + Opt2 ends on average 0.7 to 1.2% above the best route for 7 to 9 addresses. Trying every order costs about 35 ns per order, so 15 addresses would take about 0.6 days and 20 addresses about 2900 years. The plain Opt2 is about 90 times slower than `opt2_fast` at N = 100 and about 200 times at N = 200.

**Ex 52.6:** reversing by position, the list has to walk to the start first (about 21 µs before it even starts at N = 20000), the vector does not. With the iterators already found both take about the same time. A full Opt2 takes about the same time on both.

**Ex 52.8, figure 52.3:** single stops 18.32, equal lengths with reversal 17.05, free lengths 14.65 (but one truck ends up with a single address).

**Ex 52.8, does it pay off (two trucks, 30 houses each, 10 cases, Opt2 again after swapping):**

| Setting | Distance saved | Time | Houses on the bigger truck |
|---|---|---|---|
| single stops, no reversal | 10.9% | 0.23 ms | 30 |
| equal lengths, reversal allowed | 20.9% | 3.2 ms | 30 |
| free lengths, no reversal | 26.2% | 1.4 ms | 56.0 |
| free lengths, reversal allowed | 25.8% | 0.44 ms | 59.0 |

Equal lengths with reversal pays off: twice the saving for a couple of milliseconds. Free lengths "saves" the most only because it puts almost every house on one truck, since one long trip is shorter than two trips from the depot. That is not a real answer for two trucks on the same day.

**Ex 52.9, Prime (two trucks, 40 houses each, equal-length swaps, 10 cases):**

| Prime % | 0% | 10% | 25% | 50% | 75% | 100% |
|---|---|---|---|---|---|---|
| Extra distance | 0% | +7.1% | +18.4% | +24.7% | +28.9% | +31.0% |

**Ex 52.10 (60 days, 20-40 orders a day, 3-day window, 20 seeds):** Eager and Lazy give exactly the same distance (5724). That is expected: with Lazy, each day's orders all become due on the same day, so every trip is the same as Eager's trip, just 3 days later. LazyFill (also take early orders that are cheap to add) cuts the distance by about 35 to 39%, but makes the number of stops per day much less even (standard deviation 13 to 26 instead of 6, busiest day 78 to 110 stops instead of 40).

**Parallel bonus:**
- `opt2_parallel`, 400 houses (`parallel_opt2`): 11.55 s on 1 thread, 0.94 s on 16 (12.25 times faster, efficiency 0.77). Every run ends at the same length, 1540.6, against 1575.8 for `Route::opt2` (1.82 s).
- `opt2_parallel`, 500 houses (`amazon_project`): 33.8 s on 1 thread, 2.5 s on 16, so about 13.5 times faster on 16 threads. On 1 thread it is much slower than `Route::opt2` (4.3 s) because it only does one flip per pass, but on 16 threads it beats it. It also finds a shorter route (1707 vs 1770) because it always does the best flip of a pass.
- Parallel greedy, N = 20000: the parallel scan gives the same route as serial greedy but is not faster (0.95x on 16 threads), the steps of greedy have to happen in order. The strips version is about 4 times faster on 16 threads but the route is 8.8% longer.

## Limitations and assumptions

- Distance is a straight line (Euclidean). Manhattan distance is not implemented.
- Two-route swapping only optimizes total distance, so with free lengths it gives almost everything to one truck. Prime uses equal-length swaps to keep both trucks at the same number of houses.
- The two-route code takes the first swap that helps, not the best one.
- The tests are plain C++ (`tests/test_all.cpp`) and `assert`, there is no Catch2.
- Library functions print a line when an address that is already on a list is added again, so the tests print a few of those lines on purpose.

## Team

Salma Zobaa and David Leal.

## Reference

Victor Eijkhout, *Introduction to Scientific Programming*, Chapter 52: Amazon delivery truck scheduling.
