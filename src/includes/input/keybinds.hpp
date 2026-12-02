#pragma once
#include "keyboard.hpp"
#include "game_controller.hpp"
#include "mouse.hpp"
#include <map>

enum class KeybindAction {
  MoveForward,
  MoveBackward,
  MoveLeft,
  MoveRight,
  TurnLeft,
  TurnRight,
  Shoot,
  OpenMenu,
};

using KeyboardKeybinds = std::map<KeybindAction, SDL_Keycode>;
using GameControllerKeybinds = std::map<KeybindAction, int>;

const KeyboardKeybinds DEFAULT_KEYBOARD_BINDS = {
  { KeybindAction::MoveForward, SDLK_z },
  { KeybindAction::MoveBackward, SDLK_s },
  { KeybindAction::MoveLeft, SDLK_q },
  { KeybindAction::MoveRight, SDLK_d },
  { KeybindAction::TurnLeft, SDLK_a },
  { KeybindAction::TurnRight, SDLK_e },
  { KeybindAction::Shoot, SDLK_SPACE },
  { KeybindAction::OpenMenu, SDLK_ESCAPE },
};

const GameControllerKeybinds DEFAULT_GAME_CONTROLLER_BINDS = {
  { KeybindAction::MoveForward, 0 },
  { KeybindAction::MoveBackward, 1 },
  { KeybindAction::MoveLeft, 2 },
  { KeybindAction::MoveRight, 3 },
  { KeybindAction::TurnLeft, 4 },
  { KeybindAction::TurnRight, 5 },
  { KeybindAction::Shoot, 6 },
  { KeybindAction::OpenMenu, 7 },
};

class Keybinds {
public:
  Keybinds(Keyboard* keyboard, GameController* gameController, Mouse* mouse);

  void update();
  bool isActionPressed(KeybindAction action) const;

  Keyboard* keyboard() const;
  Mouse* mouse() const;
  GameController* gameController() const;

private:
  Keyboard* keyboard_;
  GameController* gameController_;
  Mouse* mouse_;

  KeyboardKeybinds keyboard_keybinds_ = DEFAULT_KEYBOARD_BINDS;
  GameControllerKeybinds game_controller_keybinds_ = DEFAULT_GAME_CONTROLLER_BINDS;
};