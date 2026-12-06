#pragma once

#include "constants.hpp"
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

struct Texture {
  int w = 0;
  int h = 0;
  std::vector<uint32_t> px; // ARGB8888, row by row, with row 0 at the top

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

// Provides textures by name (as used by the WAD's SIDEDEFS / SECTORS).
// A texture is loaded from TEXTURE_DIR (recursively) from a .png file whose name matches
// the lowercase texture name.
// If a texture has not been added with addWall / addFlat and no matching file is found,
// a placeholder (bricks / a checkerboard colored according to the name) is generated.
class TextureStore {
public:
  TextureStore(const std::string &textureDir = TEXTURE_DIR);

  // Returns nullptr if name is "-" (no texture).
  const Texture *wall(const std::string &name);
  const Texture *flat(const std::string &name);

  void addWall(const std::string &name, Texture texture);
  void addFlat(const std::string &name, Texture texture);

private:
  const std::string textureDir_;

  const Texture *getTexture(const std::string &name, bool wall);

  std::unordered_map<std::string, Texture> walls_;
  std::unordered_map<std::string, Texture> flats_;
};
