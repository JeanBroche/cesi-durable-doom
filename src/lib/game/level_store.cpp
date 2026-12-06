#include "game/level_store.hpp"
#include "constants.hpp"
#include "utils/string.hpp"
#include "wad/wad_parser.hpp"
#include <filesystem>
#include <string>

using DirIterator = std::filesystem::directory_iterator;

Level::Level(const std::string &name, const std::string &path, TextureStore &textures)
    : name_(name), path_(path), loaded_(false), renderer_(nullptr), textures_(&textures) {}

Level::~Level() {
  if (this->loaded_)
    this->unload();
}

void Level::load() {
  if (!this->loaded_) {
    wad::WadParser parser = wad::WadParser();
    this->data_ = parser.parse(this->path_);
    this->renderer_ = new BspRenderer(this->data_, *this->textures_);

    this->loaded_ = true;
  }
}

void Level::unload() {
  if (this->loaded_) {
    delete this->renderer_;
    this->renderer_ = nullptr;
    this->data_ = wad::WadData();
    this->loaded_ = false;
  }
}

void Level::reload() {
  this->unload();
  this->load();
}

void Level::setPlayerStart(Player &player) const {
  if (!this->loaded_)
    return;

  for (const wad::Thing &t : this->data_.things) {
    if (t.thingType == 1) {
      player.setPosition(Vec2(t.xPos, -t.yPos));
      player.setAngle(-t.angle * float(M_PI) / 180.0f);
      return;
    }
  }
}

void Level::render(Canvas &canvas, const Player &player) {
  if (!this->loaded_)
    return;

  this->renderer_->render(canvas, player);
}

std::string Level::name() const { return this->name_; }
std::string Level::path() const { return this->path_; }
bool Level::loaded() const { return this->loaded_; }

LevelStore::LevelStore(const std::string &levelsDir, TextureStore &textures) {
  this->levelsDir_ = levelsDir;
  this->textures_ = &textures;
  this->loaded_ = false;
  this->current_ = 0;
  this->load();
}

LevelStore::~LevelStore() {
  for (const std::unique_ptr<Level> &level : this->levels_)
    level->unload();
  this->levels_.clear();
}

Level &LevelStore::load() {
  if (this->loaded_)
    return this->current();
  std::error_code error;

  this->loaded_ = true;
  for (const auto &entry : std::filesystem::recursive_directory_iterator(this->levelsDir_, error)) {
    if (error)
      break;
    if (entry.is_regular_file() && entry.path().extension() == ".wad") {
      std::string name = entry.path().stem().string();
      std::string path = entry.path().string();
      this->levels_.emplace_back(std::make_unique<Level>(name, path, *this->textures_));
    }
  }

  std::string defaultLevelName = string::lowercaseName(DEFAULT_LEVEL_NAME);
  for (size_t i = 0; i < this->levels_.size(); ++i) {
    if (this->levels_[i]->name() == defaultLevelName) {
      this->current_ = static_cast<int>(i);
      break;
    }
  }

  return this->current();
}

void LevelStore::unload() {
  for (const std::unique_ptr<Level> &level : this->levels_)
    level->unload();
  this->loaded_ = false;
  this->levels_.clear();
}

void LevelStore::reload() {
  this->unload();
  this->load();
}

Level &LevelStore::current() {
  if (this->levels_.empty())
    throw std::runtime_error("No levels loaded");
  if (this->current_ < 0 || this->current_ >= static_cast<int>(this->levels_.size()))
    throw std::runtime_error("Current level index is out of bounds");

  const std::unique_ptr<Level> &level = this->levels_[this->current_];
  if (!level->loaded())
    level->load();
  return *level;
}

void LevelStore::renderCurrent(Canvas &canvas, const Player &player) { this->current().render(canvas, player); }

void LevelStore::select(int index) {
  if (index < 0 || index >= static_cast<int>(this->levels_.size()))
    throw std::runtime_error("Level index is out of bounds");
  this->current_ = index;
}

void LevelStore::select(const std::string &name) {
  for (size_t i = 0; i < this->levels_.size(); ++i) {
    if (this->levels_[i]->name() == name) {
      this->current_ = static_cast<int>(i);
      return;
    }
  }
  throw std::runtime_error("Level with name '" + name + "' not found");
}

void LevelStore::next() {
  if (this->levels_.empty())
    return;
  this->current_ = (this->current_ + 1) % static_cast<int>(this->levels_.size());
}

void LevelStore::previous() {
  if (this->levels_.empty())
    return;
  this->current_ =
      (this->current_ - 1 + static_cast<int>(this->levels_.size())) % static_cast<int>(this->levels_.size());
}