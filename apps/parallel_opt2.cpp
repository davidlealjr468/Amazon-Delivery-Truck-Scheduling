// Sec 52.7 bonus: speedup of Route::opt2_parallel (OpenMP tasks) on 1 to 16 threads.
// 400 houses, greedy route first. Same seed every time so the route is always the same.
//   OMP_PROC_BIND=true ./parallel_opt2     (on a computer with at least 16 threads)
#include "address.hpp"
#include "route.hpp"
#include "utils.hpp"

#include <omp.h>
#include <cmath>
#include <print>

using std::abs;
using std::println;

int main() {
  int n = 400;
  int counts[5] = {1, 2, 4, 8, 16};

  seed_rng(1);
  Route start = random_route(n).greedy_route();
  println("{} houses, greedy route has length {:.1f}", n, start.length());
  println("this computer: {} threads available\n", omp_get_max_threads());

  // the serial Opt2, for comparison
  Route serial = start;
  Timer timer;
  serial.opt2();
  double t_serial = timer.seconds();
  println("serial Opt2: {:.2f} s, final length {:.1f}\n", t_serial, serial.length());

  println("threads | time (s) | speedup | efficiency | final length");
  double t_one = 0.0;
  double first_length = 0.0;
  bool all_same = true;
  for (int c = 0; c < 5; c++) {
    int p = counts[c];
    omp_set_num_threads(p);
    Route route = start;
    timer.restart();
    route.opt2_parallel();
    double t = timer.seconds();

    if (c == 0) {
      t_one = t;
      first_length = route.length();
    }
    if (abs(route.length() - first_length) > 1e-6) {
      all_same = false;
    }
    double speedup = t_one / t;
    println("{:7} | {:8.2f} | {:7.2f} | {:10.2f} | {:.1f}", p, t, speedup, speedup / p, route.length());
  }

  println("\nevery run ends at the same length: {}", all_same ? "yes" : "NO");
  println("(the speedup is the time on 1 thread divided by the time on p threads, the efficiency is the speedup divided by p)");
  return 0;
}
