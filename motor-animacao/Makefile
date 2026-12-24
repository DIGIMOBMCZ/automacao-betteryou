CXXFLAGS = -std=c++17 -O3 -march=native -fno-math-errno -fno-trapping-math -Wall -Wextra -pthread
CAB = $(shell find src biblioteca videos -name '*.hpp')
todos: quadro filme
quadro: src/quadro.cpp $(CAB)
	$(CXX) $(CXXFLAGS) $< -o $@
filme: src/filme.cpp $(CAB)
	$(CXX) $(CXXFLAGS) $< -o $@
