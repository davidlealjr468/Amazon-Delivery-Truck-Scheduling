cmake_minimum_required(VERSION 3.20)
project(AmazonDelivery LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

# all the shared code in one library
add_library(delivery
  src/address.cpp
  src/address_list.cpp
  src/linked_address_list.cpp
  src/route.cpp
  src/opt2_fast.cpp
  src/opt2_inplace.cpp
  src/multi_route.cpp
  src/dynamic.cpp
  src/parallel_greedy.cpp
  src/utils.cpp)
target_include_directories(delivery PUBLIC src)
target_compile_options(delivery PUBLIC -Wall -Wextra)

# OpenMP is needed for the parallel bonus (parallel Opt2 and parallel greedy)
find_package(OpenMP REQUIRED)
target_link_libraries(delivery PUBLIC OpenMP::OpenMP_CXX)

# one program for every experiment
foreach(app two_trucks complexity list_vs_vector dynamic parallel_greedy prime two_route_payoff
            greedy_vs_opt2 parallel_opt2)
  add_executable(${app} apps/${app}.cpp)
  target_link_libraries(${app} PRIVATE delivery)
endforeach()

# prime checks with assert that no prime address changes truck, so keep assert() on
target_compile_options(prime PRIVATE -UNDEBUG)

# amazon_project: the chapter's tests for Address, AddressList, Route, greedy and Opt2, one Ex 52.7
# case and a 500 house parallel Opt2 timing (slow). -UNDEBUG keeps assert() on in a Release build.
add_executable(amazon_project apps/main.cpp)
target_link_libraries(amazon_project PRIVATE delivery)
target_compile_options(amazon_project PRIVATE -UNDEBUG)

# test_all: the fast tests (plain C++, no test library)
add_executable(test_all tests/test_all.cpp)
target_link_libraries(test_all PRIVATE delivery)

# the tests
enable_testing()
add_test(NAME test_all COMMAND test_all)
add_test(NAME amazon_project COMMAND amazon_project)
