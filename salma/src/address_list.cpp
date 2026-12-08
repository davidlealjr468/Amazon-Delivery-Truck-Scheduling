#include "address_list.hpp"
#include <algorithm>
#include <iostream>
using namespace std;
#include <print>

// go through the list and return true if the address is already on it.
bool AddressList::contains(Address a) {
    int n = addresses.size();
    for (int i = 0; i < n; i++) {
        if (addresses[i] == a)
            return true;
    }
    return false;
}

// only add the address if it's not already on the list.
// having it twice would mean two deliveries to the same house.
void AddressList::add_address(Address a) {
    if (contains(a)) {
        println("Address {} is already on the list", a.as_string());
        return;
    }
    addresses.push_back(a);
}

void AddressList::remove_address(int index) {
    addresses.erase(addresses.begin() + index);
}

Address AddressList::get_address(int index) {
    return addresses[index];
}

int AddressList::size() {
    return addresses.size();
}

// add up the distance between every address and the one after it.
double AddressList::length() {
    double total = 0; // keeps track of the total distance traveled.
    int n = addresses.size();
    for (int i = 0; i < n - 1; i++) {
        total += addresses[i].distance(addresses[i + 1]);
    }
    return total;
}

/* This function takes an address a and checks every address on the list to find
 * which one is closest to a. Then returns the index of the closest one, or -1 if
 * the list is empty.*/
int AddressList::index_closest_to(Address a) {
    int n = addresses.size();
    if (n == 0)
        return -1;

    int closest = 0; // index of the closest address so far.
    double shortest = a.distance(addresses[0]); // distance to the closest address so far.
    for (int i = 1; i < n; i++) {
        double dist = a.distance(addresses[i]);
        if (dist < shortest) {
            shortest = dist;
            closest = i;
        }
    }
    return closest;
}

/* This function starts at the depot and keeps going to the closest house that
 * hasn't been visited yet, then returns the houses in that new order.*/
AddressList AddressList::greedy_route() {
    // copy the list so we can take houses out once we visit them.
    AddressList unvisited;
    int n = addresses.size();
    for (int i = 0; i < n; i++) {
        unvisited.add_address(addresses[i]);
    }

    AddressList new_list;
    Address we_are_here(0, 0); // the truck starts at the depot.

    // keep going until every house has been visited.
    while (unvisited.size() > 0) {
        int closest = unvisited.index_closest_to(we_are_here);
        we_are_here = unvisited.get_address(closest);
        new_list.add_address(we_are_here);
        unvisited.remove_address(closest);
    }

    return new_list;
}

// flip the order of the addresses from index first to index last.
void AddressList::Reverse(int first, int last) {
    int n = addresses.size();
    if (first >= 0 && first < last && last < n) {
        // reverse stops right before the end so i had to add 1 to include last.
        reverse(addresses.begin() + first, addresses.begin() + last + 1);
    }
}

// put every address into one string with spaces in between.
string AddressList::as_string() {
    string s = "";
    int n = addresses.size();
    for (int i = 0; i < n; i++) {
        s += addresses[i].as_string() + " ";
    }
    return s;
}
