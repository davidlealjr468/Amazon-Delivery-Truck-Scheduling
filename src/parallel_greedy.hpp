#pragma once

#include "address.hpp"

#include <vector>

std::vector<Address> greedy_order_parallel(const std::vector<Address>& points, const Address& start);
std::vector<Address> greedy_order_strips(const std::vector<Address>& points, int number_of_strips);
