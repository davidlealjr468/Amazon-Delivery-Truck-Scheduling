// B8 (Sec 52.7 bonus): serial greedy against the two OpenMP versions.
// Usage: ./parallel_greedy [N] [strips]      threads: OMP_NUM_THREADS=4 ./parallel_greedy 20000 8
#include "address_list.hpp"
#include "parallel_greedy.hpp"
#include "utils.hpp"

#include <print>
#include <string>
#ifdef _OPENMP
#include <omp.h>
#endif

using std::println;
using std::stoi;
using std::vector;

// length of the whole trip: depot, all the addresses in this order, depot
double trip_length(const vector<Address>& order) {
  vector<Address> trip;
  trip.push_back(depot_address());
  for (int i = 0; i < (int)order.size(); ++i) {
    trip.push_back(order[i]);
  }
  trip.push_back(depot_address());
  return path_length(trip);
}

int main(int argc, char** argv) {
  int n = 20000;
  int strips = 8;
  if (argc > 1) {
    n = stoi(argv[1]);
  }
  if (argc > 2) {
    strips = stoi(argv[2]);
  }

  int threads = 1;
#ifdef _OPENMP
  threads = omp_get_max_threads();
#endif

  seed_rng(1);
  vector<Address> pts = random_addresses(n, 200.0);

  // The first run of anything is slower (memory has to be set up), so run each version once
  // without timing it. Otherwise whoever goes first looks slow.
  AddressList(pts).greedy_route();
  greedy_order_parallel(pts, depot_address());
  greedy_order_strips(pts, strips);

  // the plain serial greedy, no OpenMP in it
  // the list is built before the timer starts, so only the greedy itself is timed
  AddressList serial_list(pts);
  Timer timer;
  vector<Address> serial = serial_list.greedy_route().get_items();
  double t_serial = timer.seconds();

  // The OpenMP code with 1 thread, then with all the threads. A speedup is always against the
  // SAME code on 1 thread, otherwise we would be comparing different programs.
#ifdef _OPENMP
  omp_set_num_threads(1);
#endif
  timer.restart();
  vector<Address> scan1 = greedy_order_parallel(pts, depot_address());
  double t_scan1 = timer.seconds();
  timer.restart();
  vector<Address> strips1 = greedy_order_strips(pts, strips);
  double t_strips1 = timer.seconds();

#ifdef _OPENMP
  omp_set_num_threads(threads);
#endif
  timer.restart();
  vector<Address> scanN = greedy_order_parallel(pts, depot_address());
  double t_scanN = timer.seconds();
  timer.restart();
  vector<Address> stripsN = greedy_order_strips(pts, strips);
  double t_stripsN = timer.seconds();

  bool identical = (serial.size() == scanN.size());
  for (int i = 0; identical && i < (int)serial.size(); ++i) {
    if (!(serial[i] == scanN[i])) {
      identical = false;
    }
  }

  double L = trip_length(serial);
  println("N = {}, max threads = {}, strips = {}\n", n, threads, strips);
  println("version                          | threads | seconds  | route length | length vs serial | speedup vs same code on 1 thread");
  println("serial greedy                    |       - | {:8.4f} | {:12.1f} | {:16.3f} | -", t_serial, L, 1.0);
  println("parallel scan                    | {:7} | {:8.4f} | {:12.1f} | {:16.3f} | 1.00 (reference)", 1, t_scan1,
          trip_length(scan1), trip_length(scan1) / L);
  println("parallel scan                    | {:7} | {:8.4f} | {:12.1f} | {:16.3f} | {:.2f}", threads, t_scanN,
          trip_length(scanN), trip_length(scanN) / L, t_scan1 / t_scanN);
  println("strips                           | {:7} | {:8.4f} | {:12.1f} | {:16.3f} | 1.00 (reference)", 1, t_strips1,
          trip_length(strips1), trip_length(strips1) / L);
  println("strips                           | {:7} | {:8.4f} | {:12.1f} | {:16.3f} | {:.2f}", threads, t_stripsN,
          trip_length(stripsN), trip_length(stripsN) / L, t_strips1 / t_stripsN);

  println("\nparallel scan gives the same route as serial greedy: {}", identical ? "yes" : "NO");
  println("strips on 1 thread vs serial greedy: {:.2f}x faster (less work, not parallelism: greedy is O(N^2) and a strip has only N/strips addresses)",
          t_serial / t_strips1);
  return 0;
}
