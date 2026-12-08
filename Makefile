# Simple build for the whole project. Usage:
#   make            builds Person A's test program and all experiment programs
#   make test       builds and runs Person A's test program
# If your compiler does not have <print> yet (needs g++ 14 or newer) this will not compile.
CXX = g++
CXXFLAGS = -std=c++23 -O2 -Wall -Wextra -fopenmp -Isrc $(EXTRA)

LIB = src/address.cpp src/address_list.cpp src/linked_address_list.cpp src/route.cpp \
      src/opt2_fast.cpp src/opt2_inplace.cpp src/multi_route.cpp \
      src/dynamic.cpp src/parallel_greedy.cpp src/utils.cpp
APPS = two_trucks complexity list_vs_vector dynamic parallel_greedy prime two_route_payoff

all: amazon_project $(APPS)

amazon_project: apps/main.cpp $(LIB)
	$(CXX) $(CXXFLAGS) apps/main.cpp $(LIB) -o amazon_project

$(APPS): %: apps/%.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $< $(LIB) -o $@

test: amazon_project
	./amazon_project

clean:
	rm -f amazon_project $(APPS)
