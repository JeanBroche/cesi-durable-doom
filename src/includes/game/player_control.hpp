#pragma once
#include "input/inputs.hpp"
#include "player.hpp"

class PlayerControl {
public:
  PlayerControl(Player *player, Inputs *inputs);

  void update();

private:
  Player *player_;
  Inputs *inputs_;
};