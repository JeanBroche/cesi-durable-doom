#include "render/texture_store.hpp"
#include <functional>

namespace {

uint32_t argb(int r, int g, int b) { return 0xFF000000u | (uint32_t(r) << 16) | (uint32_t(g) << 8) | uint32_t(b); }

// Couleur de base stable pour un nom donne
void baseColor(const std::string &name, int &r, int &g, int &b) {
  size_t h = std::hash<std::string>{}(name);
  r = 70 + int(h & 0x7F);
  g = 70 + int((h >> 8) & 0x7F);
  b = 70 + int((h >> 16) & 0x7F);
}

// 64x128 : briques de 32x16, carre blanc en haut a gauche (repere de l'origine u=0, v=0)
Texture placeholderWall(const std::string &name) {
  int r, g, b;
  baseColor(name, r, g, b);
  Texture t;
  t.w = 64;
  t.h = 128;
  t.px.resize(t.w * t.h);
  for (int y = 0; y < t.h; ++y) {
    for (int x = 0; x < t.w; ++x) {
      int row = y / 16;
      int bx = (x + (row % 2) * 16) % 32;
      bool mortar = (y % 16 == 0) || (bx == 0);
      int k = mortar ? 50 : 100;
      uint32_t c = argb(r * k / 100, g * k / 100, b * k / 100);
      if (x < 8 && y < 8)
        c = argb(255, 255, 255);
      t.px[y * t.w + x] = c;
    }
  }
  return t;
}

// 64x64 : damier 32x32
Texture placeholderFlat(const std::string &name) {
  int r, g, b;
  baseColor(name, r, g, b);
  Texture t;
  t.w = 64;
  t.h = 64;
  t.px.resize(t.w * t.h);
  for (int y = 0; y < t.h; ++y) {
    for (int x = 0; x < t.w; ++x) {
      bool dark = ((x / 32) + (y / 32)) % 2 == 0;
      int k = dark ? 70 : 100;
      if (x == 0 || y == 0)
        k = 40;
      t.px[y * t.w + x] = argb(r * k / 100, g * k / 100, b * k / 100);
    }
  }
  return t;
}

} // namespace

const Texture *TextureStore::wall(const std::string &name) {
  if (name.empty() || name == "-")
    return nullptr;
  auto it = this->walls_.find(name);
  if (it == this->walls_.end())
    it = this->walls_.emplace(name, placeholderWall(name)).first;
  return &it->second;
}

const Texture *TextureStore::flat(const std::string &name) {
  if (name.empty() || name == "-")
    return nullptr;
  auto it = this->flats_.find(name);
  if (it == this->flats_.end())
    it = this->flats_.emplace(name, placeholderFlat(name)).first;
  return &it->second;
}

void TextureStore::addWall(const std::string &name, Texture texture) { this->walls_[name] = std::move(texture); }
void TextureStore::addFlat(const std::string &name, Texture texture) { this->flats_[name] = std::move(texture); }
