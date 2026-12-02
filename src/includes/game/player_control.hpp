#pragma once
#include "input/keybinds.hpp"
#include "player.hpp"

class PlayerControl {
public:
  PlayerControl(Player* player, Keybinds* keybinds);

  void update();

private:
  Player* player_;
  Keybinds* keybinds_;
};