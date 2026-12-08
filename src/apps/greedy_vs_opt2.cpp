// Ex 52.7: where should Opt2 start? From the given list of houses or from the greedy route?
// Six route sizes, 10 random cases for each size (seeds 1 to 10, so every run gives the same houses).
#include "address.hpp"
#include "route.hpp"
#include "utils.hpp"

#include <print>

using std::println;

int main() {
  int sizes[6] = {10, 25, 50, 100, 150, 200};
  int seeds = 10;

  println("=== Opt2 from the given list vs Opt2 from the greedy route (average of {} random cases) ===", seeds);
  println("the houses are spread over a 100 x 100 square. The time for the greedy start includes building the greedy route.");
  println("    N |  given order |   greedy | Opt2 from given | Opt2 from greedy | greedy start wins | ms (given) | ms (greedy + Opt2)");

  for (int s = 0; s < 6; s++) {
    int n = sizes[s];
    double sum_given = 0;
    double sum_greedy = 0;
    double sum_opt2_given = 0;
    double sum_opt2_greedy = 0;
    double ms_given = 0;
    double ms_greedy = 0;
    int wins = 0;

    for (int seed = 1; seed <= seeds; seed++) {
      // same seed means every size starts from the same random numbers
      seed_rng(seed);
      Route houses = random_route(n);

      // Opt2 on the given order. (copy first so the original order is kept)
      Route from_given = houses;
      Timer timer;
      from_given.opt2();
      ms_given += 1000 * timer.seconds();

      // greedy first and then Opt2. the time counts the greedy part too.
      timer.restart();
      Route greedy = houses.greedy_route();
      Route from_greedy = greedy;
      from_greedy.opt2();
      ms_greedy += 1000 * timer.seconds();

      sum_given += houses.length();
      sum_greedy += greedy.length();
      sum_opt2_given += from_given.length();
      sum_opt2_greedy += from_greedy.length();
      if (from_greedy.length() < from_given.length()) {
        wins++;
      }
    }

    println("{:5} | {:12.1f} | {:8.1f} | {:15.1f} | {:16.1f} | {:14} / {} | {:10.2f} | {:.2f}", n,
            sum_given / seeds, sum_greedy / seeds, sum_opt2_given / seeds, sum_opt2_greedy / seeds, wins,
            seeds, ms_given / seeds, ms_greedy / seeds);
  }
  return 0;
}
