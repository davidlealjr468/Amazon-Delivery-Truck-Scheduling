#include "address_list.hpp"
#include <algorithm>
#include <iostream>
using namespace std;
#include <print>

double path_length(const vector<Address> &points) {
    double total = 0;
    int n = points.size();
    for (int i = 0; i < n - 1; i++) {
        total += points[i].distance(points[i + 1]);
    }
    return total;
}

AddressList::AddressList() {
}

// add them one at a time with add_address so a house that's in the vector twice only gets added once.
AddressList::AddressList(vector<Address> v) {
    int n = v.size();
    for (int i = 0; i < n; i++) {
        add_address(v[i]);
    }
}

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

// gives back a copy of the whole vector of addresses.
vector<Address> AddressList::get_items() {
    return addresses;
}

int AddressList::size() {
    return addresses.size();
}

// add up the distance between every address and the one after it.
double AddressList::length() {
    return path_length(addresses);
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

// greedy route that starts at the depot.
AddressList AddressList::greedy_route() {
    return greedy_route(depot_address());
}

/* This function starts at the address start and keeps going to the closest house that
 * hasn't been visited yet, then returns the houses in that new order.*/
AddressList AddressList::greedy_route(Address start) {
    // copy the list so we can take houses out once we visit them. this list already has no
    // repeats so i copy the vector straight over instead of checking every house again.
    AddressList unvisited;
    unvisited.addresses = addresses;

    vector<Address> new_order;
    Address we_are_here = start; // where the truck is right now.

    // keep going until every house has been visited.
    while (unvisited.size() > 0) {
        int closest = unvisited.index_closest_to(we_are_here);
        we_are_here = unvisited.get_address(closest);
        new_order.push_back(we_are_here);
        unvisited.remove_address(closest);
    }

    // same thing here, the new order has the same houses so there's nothing to check.
    AddressList new_list;
    new_list.addresses = new_order;
    return new_list;
}

// another version of greedy: instead of taking houses out of a copy, every house gets a
// done flag. it should give the exact same route so it's a good way to double check.
AddressList AddressList::greedy_route_flags(Address start) {
    int n = addresses.size();
    vector<bool> done(n, false);
    vector<Address> new_order;
    Address we_are_here = start;

    for (int step = 0; step < n; step++) {
        int closest = -1;
        double shortest = 0;
        for (int i = 0; i < n; i++) {
            if (done[i])
                continue;
            double dist = addresses[i].distance(we_are_here);
            if (closest == -1 || dist < shortest) {
                shortest = dist;
                closest = i;
            }
        }
        done[closest] = true;
        we_are_here = addresses[closest];
        new_order.push_back(we_are_here);
    }

    // same thing here, the new order has the same houses so there's nothing to check.
    AddressList new_list;
    new_list.addresses = new_order;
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
