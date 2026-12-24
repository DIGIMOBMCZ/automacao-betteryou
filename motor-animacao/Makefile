CXXFLAGS = -std=c++17 -O3 -march=native -fno-math-errno -fno-trapping-math -Wall -Wextra -pthread
quadro: src/quadro.cpp $(shell find src biblioteca -name '*.hpp')
	$(CXX) $(CXXFLAGS) $< -o $@
