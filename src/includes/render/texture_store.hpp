#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

struct Texture {
  int w = 0;
  int h = 0;
  std::vector<uint32_t> px; // ARGB8888, ligne par ligne, ligne 0 = haut

  uint32_t at(int u, int v) const {
    u %= w;
    if (u < 0)
      u += w;
    v %= h;
    if (v < 0)
      v += h;
    return px[v * w + u];
  }
};

// Fournit les textures par nom (celui des SIDEDEFS / SECTORS du WAD).
// Tant qu'une texture n'a pas ete ajoutee avec addWall / addFlat, un placeholder
// (briques / damier colore selon le nom) est genere automatiquement.
class TextureStore {
public:
  // nullptr si name vaut "-" (pas de texture)
  const Texture *wall(const std::string &name);
  const Texture *flat(const std::string &name);

  void addWall(const std::string &name, Texture texture);
  void addFlat(const std::string &name, Texture texture);

private:
  std::unordered_map<std::string, Texture> walls_;
  std::unordered_map<std::string, Texture> flats_;
};
