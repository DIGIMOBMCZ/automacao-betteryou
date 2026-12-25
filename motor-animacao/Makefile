# make VIDEO=<nome>  compila videos/<nome>/filme (padrão: o piloto)
VIDEO ?= piloto-chave
CXXFLAGS = -std=c++17 -O3 -march=native -fno-math-errno -fno-trapping-math -Wall -Wextra -pthread
CAB = $(shell find src biblioteca -name '*.hpp')
videos/$(VIDEO)/filme: src/filme.cpp videos/$(VIDEO)/planos.hpp $(CAB)
	$(CXX) $(CXXFLAGS) -DPASTA='"videos/$(VIDEO)"' -DPLANOS='"../videos/$(VIDEO)/planos.hpp"' $< -o $@
quadro: src/quadro.cpp $(CAB)
	$(CXX) $(CXXFLAGS) $< -o $@
# ficha de personagem: make elenco QUEM='donaCida()' && ./elenco ficha.png
QUEM ?= Visual{}
elenco: src/elenco.cpp $(CAB) FORCE
	$(CXX) $(CXXFLAGS) -DQUEM='$(QUEM)' $< -o $@
FORCE:
