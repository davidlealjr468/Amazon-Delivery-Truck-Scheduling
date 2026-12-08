#!/bin/bash
# Runs every program and saves its output in results/. Run it from the repo root, after "make".
# Use the same computer you used for the numbers in the report.
# (amazon_project, parallel_opt2 and complexity take a while.)
mkdir -p results
./test_all          > results/test_all.txt
./amazon_project    > results/amazon_project.txt
./greedy_vs_opt2    > results/greedy_vs_opt2.txt
./complexity        > results/complexity.txt
./list_vs_vector    > results/list_vs_vector.txt
./two_trucks        > results/two_trucks.txt
./two_route_payoff  > results/two_route_payoff.txt
./prime             > results/prime.txt
./dynamic 20        > results/dynamic.txt
./parallel_opt2     > results/parallel_opt2.txt
./parallel_greedy 20000 8 > results/parallel_greedy.txt
echo "done, see results/"
