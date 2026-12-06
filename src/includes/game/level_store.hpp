#pragma once

#include "game/player.hpp"
#include "render/bsp_renderer.hpp"
#include "render/texture_store.hpp"
#include "wad/wad_data.hpp"
#include <memory>
#include <string>

class Level {
public:
  Level(const std::string &name, const std::string &path, TextureStore &textures);
  ~Level();

  void load();
  void unload();
  void reload();
  void setPlayerStart(Player &player) const;
  void render(Canvas &canvas, const Player &player);

  std::string name() const;
  std::string path() const;
  bool loaded() const;

private:
  std::string name_;
  std::string path_;
  bool loaded_;
  wad::WadData data_;
  TextureStore *textures_;
  BspRenderer *renderer_;
};

class LevelStore {
public:
  LevelStore(const std::string &levelsDir, TextureStore &textures);
  ~LevelStore();

  Level &load();
  void unload();
  void reload();
  Level &current();
  void renderCurrent(Canvas &canvas, const Player &player);
  void select(int index);
  void select(const std::string &name);
  void next();
  void previous();

private:
  std::string levelsDir_;
  std::vector<std::unique_ptr<Level>> levels_;
  int current_;
  bool loaded_;

  TextureStore *textures_;
};