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
  src/opt2.cpp
  src/opt2_fast.cpp
  src/opt2_inplace.cpp
  src/multi_route.cpp
  src/dynamic.cpp
  src/parallel_greedy.cpp
  src/utils.cpp)
target_include_directories(delivery PUBLIC src)
target_compile_options(delivery PUBLIC -Wall -Wextra)

# OpenMP is only needed for the parallel bonus
find_package(OpenMP)
if(OpenMP_CXX_FOUND)
  target_link_libraries(delivery PUBLIC OpenMP::OpenMP_CXX)
endif()

# one program for every experiment
foreach(app two_trucks complexity list_vs_vector dynamic parallel_greedy)
  add_executable(${app} apps/${app}.cpp)
  target_link_libraries(${app} PRIVATE delivery)
endforeach()

# the tests
enable_testing()
add_executable(test_all tests/test_all.cpp)
target_link_libraries(test_all PRIVATE delivery)
add_test(NAME test_all COMMAND test_all)
