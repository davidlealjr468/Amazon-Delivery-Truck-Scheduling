#include "multi_route.hpp"

#include <algorithm>

// Swap a piece of route 1 with a piece of route 2. Start points and lengths are picked
// independently, and each piece can go in reversed (4 candidates per pair of pieces).
// A piece keeps its inside length when reversed, so only the 4 edges at the cuts matter.
// The depot at the start and end of each route never moves.

using std::min;
using std::reverse;
using std::vector;

TwoRouteOptions::TwoRouteOptions()
  : allow_reversal(true), equal_lengths(false), max_segment(1000000), pin_prime(false), min_gain(1e-9) {}

bool TwoRouteOptions::get_allow_reversal() const { return allow_reversal; }
void TwoRouteOptions::set_allow_reversal(bool value) { allow_reversal = value; }
bool TwoRouteOptions::get_equal_lengths() const { return equal_lengths; }
void TwoRouteOptions::set_equal_lengths(bool value) { equal_lengths = value; }
int TwoRouteOptions::get_max_segment() const { return max_segment; }
void TwoRouteOptions::set_max_segment(int value) { max_segment = value; }
bool TwoRouteOptions::get_pin_prime() const { return pin_prime; }
void TwoRouteOptions::set_pin_prime(bool value) { pin_prime = value; }
double TwoRouteOptions::get_min_gain() const { return min_gain; }
void TwoRouteOptions::set_min_gain(double value) { min_gain = value; }

TwoRouteResult::TwoRouteResult() : before(0.0), after(0.0), swaps(0), evaluated(0) {}

double TwoRouteResult::get_before() const { return before; }
void TwoRouteResult::set_before(double value) { before = value; }
double TwoRouteResult::get_after() const { return after; }
void TwoRouteResult::set_after(double value) { after = value; }
int TwoRouteResult::get_swaps() const { return swaps; }
void TwoRouteResult::add_swap() { ++swaps; }
long TwoRouteResult::get_evaluated() const { return evaluated; }
void TwoRouteResult::add_evaluated() { ++evaluated; }

// Can the piece r[start] ... r[start+len-1] be moved?
static bool piece_can_move(const vector<Address>& r, int start, int len, bool pin_prime) {
  if (!pin_prime) {
    return true;
  }
  for (int k = 0; k < len; ++k) {
    if (r[start + k].is_prime()) {
      return false;
    }
  }
  return true;
}

// Looks for one swap that makes the total shorter and does it. Returns false if there is none.
static bool do_one_swap(vector<Address>& a, vector<Address>& b,
                        const TwoRouteOptions& options, TwoRouteResult& result) {
  int na = (int)a.size();
  int nb = (int)b.size();

  // the pieces never include the depot at position 0 and the last position
  for (int i = 1; i < na - 1; ++i) {
    int max_len1 = min(options.get_max_segment(), na - 1 - i);
    for (int len1 = 1; len1 <= max_len1; ++len1) {
      if (!piece_can_move(a, i, len1, options.get_pin_prime())) {
        continue;
      }
      for (int j = 1; j < nb - 1; ++j) {
        int max_len2 = min(options.get_max_segment(), nb - 1 - j);
        int low2 = 1;
        int high2 = max_len2;
        if (options.get_equal_lengths()) {
          low2 = len1;
          high2 = min(len1, max_len2);
        }
        for (int len2 = low2; len2 <= high2; ++len2) {
          if (!piece_can_move(b, j, len2, options.get_pin_prime())) {
            continue;
          }

          // the stops around and at the ends of both pieces
          Address a_before = a[i - 1];
          Address a_first = a[i];
          Address a_last = a[i + len1 - 1];
          Address a_after = a[i + len1];
          Address b_before = b[j - 1];
          Address b_first = b[j];
          Address b_last = b[j + len2 - 1];
          Address b_after = b[j + len2];

          double old_cost = a_before.distance(a_first) + a_last.distance(a_after) +
                            b_before.distance(b_first) + b_last.distance(b_after);

          // try the 4 combinations of "reversed or not"
          double best_gain = options.get_min_gain();
          bool found = false;
          bool best_rev_a = false;
          bool best_rev_b = false;
          int max_rev = 0;
          if (options.get_allow_reversal()) {
            max_rev = 1;
          }
          for (int rev_a = 0; rev_a <= max_rev; ++rev_a) {
            for (int rev_b = 0; rev_b <= max_rev; ++rev_b) {
              result.add_evaluated();
              // the piece of b goes into route a, the piece of a goes into route b
              Address into_a_first = b_first;
              Address into_a_last = b_last;
              if (rev_b == 1) {
                into_a_first = b_last;
                into_a_last = b_first;
              }
              Address into_b_first = a_first;
              Address into_b_last = a_last;
              if (rev_a == 1) {
                into_b_first = a_last;
                into_b_last = a_first;
              }
              double new_cost = a_before.distance(into_a_first) + into_a_last.distance(a_after) +
                                b_before.distance(into_b_first) + into_b_last.distance(b_after);
              double gain = old_cost - new_cost;
              if (gain > best_gain) {
                best_gain = gain;
                best_rev_a = (rev_a == 1);
                best_rev_b = (rev_b == 1);
                found = true;
              }
            }
          }
          if (!found) {
            continue;
          }

          // do the swap
          vector<Address> piece_a(a.begin() + i, a.begin() + i + len1);
          vector<Address> piece_b(b.begin() + j, b.begin() + j + len2);
          if (best_rev_a) {
            reverse(piece_a.begin(), piece_a.end());
          }
          if (best_rev_b) {
            reverse(piece_b.begin(), piece_b.end());
          }
          a.erase(a.begin() + i, a.begin() + i + len1);
          a.insert(a.begin() + i, piece_b.begin(), piece_b.end());
          b.erase(b.begin() + j, b.begin() + j + len2);
          b.insert(b.begin() + j, piece_a.begin(), piece_a.end());
          return true;
        }
      }
    }
  }
  return false;
}

TwoRouteResult optimize_two_routes(Route& route1, Route& route2, const TwoRouteOptions& options) {
  vector<Address> a = route1.get_items();
  vector<Address> b = route2.get_items();

  TwoRouteResult result;
  result.set_before(path_length(a) + path_length(b));

  // keep swapping until no swap helps. Every swap makes the total shorter, so this stops.
  while (do_one_swap(a, b, options, result)) {
    result.add_swap();
  }

  route1.replace(a);
  route2.replace(b);
  result.set_after(route1.length() + route2.length());
  return result;
}
