#include "render/texture_store.hpp"
#include "constants.hpp"
#define STB_IMAGE_IMPLEMENTATION
#include "third_party/stb_image.h"
#include <cctype>
#include <filesystem>
#include <functional>
#include <unordered_map>
#include <utility>

namespace {

uint32_t argb(int r, int g, int b) { return 0xFF000000u | (uint32_t(r) << 16) | (uint32_t(g) << 8) | uint32_t(b); }

std::string lowercaseName(const std::string &name) {
  std::string result = name;
  for (char &c : result)
    c = char(std::tolower(static_cast<unsigned char>(c)));
  return result;
}

std::unordered_map<std::string, std::filesystem::path> &textureIndex() {
  static std::unordered_map<std::string, std::filesystem::path> index;
  static bool built = false;
  if (built)
    return index;
  built = true;

  std::error_code error;
  if (!std::filesystem::exists(TEXTURE_DIR, error) || error)
    return index;

  for (const auto &entry : std::filesystem::recursive_directory_iterator(TEXTURE_DIR, error)) {
    if (error)
      break;
    if (!entry.is_regular_file(error) || error)
      continue;
    if (entry.path().extension() != ".png")
      continue;

    const std::string key = lowercaseName(entry.path().stem().string());
    if (!key.empty())
      index.try_emplace(key, entry.path());
  }
  return index;
}

bool loadTextureFileByPath(const std::filesystem::path &path, Texture &texture) {
  std::error_code error;
  if (!std::filesystem::is_regular_file(path, error) || error)
    return false;

  int w = 0, h = 0, channels = 0;
  unsigned char *data = stbi_load(path.string().c_str(), &w, &h, &channels, 4);
  if (!data || w <= 0 || h <= 0) {
    if (data)
      stbi_image_free(data);
    return false;
  }

  Texture loaded;
  loaded.w = w;
  loaded.h = h;
  loaded.px.resize(size_t(w) * size_t(h));
  for (size_t i = 0; i < loaded.px.size(); ++i) {
    const uint32_t r = data[i * 4 + 0];
    const uint32_t g = data[i * 4 + 1];
    const uint32_t b = data[i * 4 + 2];
    const uint32_t a = data[i * 4 + 3];
    loaded.px[i] = (a << 24) | (r << 16) | (g << 8) | b;
  }
  stbi_image_free(data);

  texture = std::move(loaded);
  return true;
}

// Charge TEXTURE_DIR/**/<nom en minuscules>.png dans texture. Retourne false si absent ou illisible.
bool loadTextureFile(const std::string &name, Texture &texture) {
  const std::string key = lowercaseName(name);
  auto &index = textureIndex();
  const auto it = index.find(key);
  if (it == index.end())
    return false;
  return loadTextureFileByPath(it->second, texture);
}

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

const Texture *TextureStore::getTexture(const std::string &name, bool wall) {
  if (name.empty() || name == "-")
    return nullptr;

  auto &cache = wall ? this->walls_ : this->flats_;
  auto it = cache.find(name);
  if (it != cache.end())
    return &it->second;

  Texture texture;
  if (!loadTextureFile(name, texture)) {
    if (wall)
      texture = placeholderWall(name);
    else
      texture = placeholderFlat(name);
  }
  return &cache.emplace(name, std::move(texture)).first->second;
}

const Texture *TextureStore::wall(const std::string &name) { return this->getTexture(name, true); }

const Texture *TextureStore::flat(const std::string &name) { return this->getTexture(name, false); }

void TextureStore::addWall(const std::string &name, Texture texture) { this->walls_[name] = std::move(texture); }
void TextureStore::addFlat(const std::string &name, Texture texture) { this->flats_[name] = std::move(texture); }
