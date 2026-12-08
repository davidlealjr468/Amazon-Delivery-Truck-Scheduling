cmake_minimum_required(VERSION 3.20)
project(AmazonDelivery LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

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

find_package(OpenMP REQUIRED)
target_link_libraries(delivery PUBLIC OpenMP::OpenMP_CXX)

foreach(app two_trucks complexity list_vs_vector dynamic parallel_greedy prime two_route_payoff
            greedy_vs_opt2 parallel_opt2)
  add_executable(${app} src/apps/${app}.cpp)
  target_link_libraries(${app} PRIVATE delivery)
endforeach()

target_compile_options(prime PRIVATE -UNDEBUG)

add_executable(amazon_project src/apps/main.cpp)
target_link_libraries(amazon_project PRIVATE delivery)
target_compile_options(amazon_project PRIVATE -UNDEBUG)

add_executable(test_all src/tests/test_all.cpp)
target_link_libraries(test_all PRIVATE delivery)

enable_testing()
add_test(NAME test_all COMMAND test_all)
add_test(NAME amazon_project COMMAND amazon_project)
