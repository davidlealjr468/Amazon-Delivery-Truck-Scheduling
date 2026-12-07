# Simple build for Person B's code. Usage:
#   make            builds the tests and all experiment programs
#   make test       builds and runs the tests
# If your compiler does not have <print> yet (needs g++ 14 or newer) this will not compile.
CXX = g++
CXXFLAGS = -std=c++23 -O2 -Wall -Wextra -fopenmp -Isrc $(EXTRA)

LIB = src/address.cpp src/address_list.cpp src/linked_address_list.cpp src/route.cpp \
      src/opt2.cpp src/opt2_fast.cpp src/opt2_inplace.cpp src/multi_route.cpp \
      src/dynamic.cpp src/parallel_greedy.cpp src/utils.cpp
APPS = two_trucks complexity list_vs_vector dynamic parallel_greedy

all: test_all $(APPS)

test_all: tests/test_all.cpp $(LIB)
	$(CXX) $(CXXFLAGS) tests/test_all.cpp $(LIB) -o test_all

$(APPS): %: apps/%.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $< $(LIB) -o $@

test: test_all
	./test_all

clean:
	rm -f test_all $(APPS)
