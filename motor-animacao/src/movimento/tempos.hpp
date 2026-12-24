// Lê tempos.json: cenas com início, fim e o tempo de cada palavra falada.
#pragma once
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
struct Palavra { std::string p; float i = 0, f = 0; };
struct CenaT { float i = 0, f = 0; std::vector<Palavra> w; };
struct Tempos {
  std::vector<CenaT> c; float total = 0;
  bool abrir(const std::string& arq) {
    std::ifstream e(arq); if (!e) return false; std::stringstream ss; ss << e.rdbuf(); std::string s = ss.str(); bool dentro = false; size_t p = 0;
    while ((p = s.find('"', p)) != std::string::npos) {
      size_t q = s.find('"', p + 1); if (q == std::string::npos) break; std::string k = s.substr(p + 1, q - p - 1); p = s.find(':', q); if (p == std::string::npos) break; size_t val = s.find_first_not_of(" \n", p + 1); p = val;
      if (s[val] == '"') { size_t g = s.find('"', val + 1); if (k == "p") { c.back().w.push_back({s.substr(val + 1, g - val - 1)}); dentro = true; } p = g + 1; continue; }
      if (s[val] == '[') continue;
      float x = std::strtof(s.c_str() + val, nullptr);
      if (k == "total") total = x; else if (k == "cena") c.push_back({}); else if (k == "i") (dentro ? c.back().w.back().i : c.back().i) = x; else if (k == "f") { (dentro ? c.back().w.back().f : c.back().f) = x; dentro = false; }
    }
    return !c.empty();
  }
  float w(int cena, int palavra) const { return c[cena - 1].w[palavra - 1].i; }   // 1 = primeira
};
