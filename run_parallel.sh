#!/bin/bash
# Speedup runs for parallel_greedy on 1, 2, 4, 8 and 16 threads. Run on a computer with 16 threads
# (or a compute node of the cluster). parallel_opt2 does its own 1 to 16 threads, so run it directly.
export OMP_PROC_BIND=true   # keep each thread on its own core
mkdir -p results
for t in 1 2 4 8 16; do
  echo "=== OMP_NUM_THREADS=$t"
  OMP_NUM_THREADS=$t ./parallel_greedy 20000 8
done | tee results/parallel_greedy_threads.txt
