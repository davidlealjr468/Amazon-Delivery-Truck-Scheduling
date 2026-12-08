.RECIPEPREFIX = >
CXX = g++
CXXFLAGS = -std=c++23 -O2 -Wall -Wextra -fopenmp -Isrc $(EXTRA)

SRC = src/address.cpp src/address_list.cpp src/linked_address_list.cpp src/route.cpp \
      src/opt2_fast.cpp src/opt2_inplace.cpp src/multi_route.cpp \
      src/dynamic.cpp src/parallel_greedy.cpp src/utils.cpp
OBJ = $(SRC:.cpp=.o)
HDR = $(wildcard src/*.hpp)
APPS = two_trucks complexity list_vs_vector dynamic parallel_greedy prime two_route_payoff \
       greedy_vs_opt2 parallel_opt2

all: test_all amazon_project $(APPS)

src/%.o: src/%.cpp $(HDR)
> $(CXX) $(CXXFLAGS) -c $< -o $@

amazon_project: src/apps/main.cpp $(OBJ) $(HDR)
> $(CXX) $(CXXFLAGS) src/apps/main.cpp $(OBJ) -o amazon_project

test_all: src/tests/test_all.cpp $(OBJ) $(HDR)
> $(CXX) $(CXXFLAGS) src/tests/test_all.cpp $(OBJ) -o test_all

$(APPS): %: src/apps/%.cpp $(OBJ) $(HDR)
> $(CXX) $(CXXFLAGS) $< $(OBJ) -o $@

test: test_all
> ./test_all

test_long: test_all amazon_project
> ./test_all
> ./amazon_project

clean:
> rm -f test_all amazon_project $(APPS) src/*.o
