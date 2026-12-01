# Amazon Delivery Truck Scheduling

COE 322 final project (Project 52 from Victor Eijkhout's *Introduction to Scientific Programming*), written in C++23.

> **Status: not started.** As of this commit the repository contains only this README. Everything below describes what we plan to build. Sections marked **TODO** get filled in once the code exists, so nothing here should be read as already working.

## Overview

A delivery truck has to visit a list of addresses and come back to the depot. We want to make the route as short as possible. Finding the best route is the Traveling Salesman Problem (TSP), which is NP-hard, so for long lists we settle for good heuristics instead of the exact answer.

The project starts with a basic route and adds pieces one at a time: a greedy route, a route-improvement heuristic, multiple trucks, Amazon Prime next-day constraints, and new deliveries arriving over time. At each step we want to measure how much shorter the route gets and how much longer the program takes to run.

## Problem statement

The chapter points out two ways Amazon's version differs from the plain TSP:

- A customer is promised a *window* of days for delivery, so a truck can split its list into sublists and drive shorter tours instead of one long sweep.
- Prime customers are guaranteed delivery the next day, which limits which addresses can be moved between days or trucks.

## Goals

These follow the exercises in the chapter:

1. Represent addresses, address lists, and routes that start and end at a depot at (0,0).
2. Build a route with a greedy (nearest-neighbour) strategy.
3. Improve a route with the Opt2 heuristic (reverse part of the route when that makes it shorter).
4. Work out the runtime complexity of Opt2 compared with trying every possible route.
5. Compare greedy and Opt2 on realistic numbers of addresses.
6. Extend Opt2 to two routes at once.
7. Add Prime addresses that cannot be moved to the other truck, and see how much total distance that costs.
8. Handle new deliveries being added every day.
9. Optional/bonus: try a linked-list version, parallelize Opt2 with OpenMP, and write up some thoughts on the ethics of driver workload.

## Planned design

This is the plan, not the finished design. Names may change.

| Piece | What it should do |
|---|---|
| `Address` | Hold (i, j) coordinates, compute distance to another address, and store a last-possible-delivery date |
| `AddressList` | Hold a list of addresses; add an address, compute the total length of visiting them in order, and find the address closest to a given one |
| `Route` | An `AddressList` that keeps the depot as its first and last element, even when the rest is reordered |
| Greedy | Start at the depot and repeatedly go to the closest address not yet visited |
| Opt2 | For every pair of positions m < n, reverse the stretch between them and keep the new route if it is shorter |

**TODO:** after the code is written, replace this table with what we actually implemented and explain the choices we made (for example, inheriting from a container versus holding one, and how distance is measured).

## Technology and dependencies

- Language: C++23 (decided)
- **TODO:** build system (we expect CMake, since the assignment asks for a `CMakeLists.txt`; confirm the minimum version)
- **TODO:** unit testing library (the chapter suggests Catch2 in a related project; confirm what we use)
- **TODO:** OpenMP, only if we do the parallel bonus
- **TODO:** compiler and version we tested with

## Repository structure

**TODO:** add the real file tree once it exists. Right now it is just:

```
.
`-- README.md
```

## Build and run

**TODO:** fill in after the code compiles. Each command here must be one we actually ran.

## Inputs and outputs

**TODO:** describe how addresses are given to the programs (generated randomly, read from a file, or hardcoded in tests) and what each program prints, with a real example output.

## Testing and validation

**TODO:** how to run the tests.

The chapter prints some sample results that we can use as checks once the code exists:

| Check | Expected value from the chapter |
|---|---|
| Distance from (1,1) to (2,2) | 1.41421 |
| Route (0,0), (2,0), (1,0), (3,0), (0,0) in that order | length 8 |
| Greedy on those same addresses | length 6 |
| Square with (0,5), (5,0), (5,5) visited in input order | length 24.1421 |
| Greedy on that square | length 20 |
| Route (0,0) (-2,0) (1,0) (-1,0) (2,0) (0,0) | length 12 after swapping the middle two, 10 after the better ordering |
| Two-route example from the chapter | total 19.6251 before, 18.389 after optimizing |

We have not run any of these yet. **TODO:** mark which ones pass.

## Results

**TODO:** greedy vs Opt2 numbers, the effect of Prime addresses, and any timing or speedup results. Only real measurements go here.

## Limitations and assumptions

**TODO:** fill in from what we end up doing. Things to decide and write down: how distance is measured, how big a route we tested, and anything we skipped.

## Team

**TODO:** add names if wanted.

## Reference

Victor Eijkhout, *Introduction to Scientific Programming*, Chapter 52: Amazon delivery truck scheduling.



