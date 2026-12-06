#pragma once
#include "game_controller.hpp"
#include "keyboard.hpp"
#include "mouse.hpp"
#include "render/window.hpp"
#include <SDL_keycode.h>
#include <map>
#include <mutex>

enum class KeybindAction {
  MoveForward,
  MoveBackward,
  MoveLeft,
  MoveRight,
  TurnLeft,
  TurnRight,
  Shoot,
  OpenMenu,
  IncreaseQuality,
  DecreaseQuality,
  IncreaseFov,
  DecreaseFov,
};

using KeyboardKeybinds = std::map<KeybindAction, SDL_Keycode>;
using GameControllerKeybinds = std::map<KeybindAction, int>;

const KeyboardKeybinds DEFAULT_KEYBOARD_BINDS = {
    {KeybindAction::MoveForward, SDLK_z},     {KeybindAction::MoveBackward, SDLK_s},
    {KeybindAction::MoveLeft, SDLK_q},        {KeybindAction::MoveRight, SDLK_d},
    {KeybindAction::TurnLeft, SDLK_a},        {KeybindAction::TurnRight, SDLK_e},
    {KeybindAction::Shoot, SDLK_SPACE},       {KeybindAction::OpenMenu, SDLK_ESCAPE},
    {KeybindAction::IncreaseQuality, SDLK_p}, {KeybindAction::DecreaseQuality, SDLK_o},
    {KeybindAction::IncreaseFov, SDLK_m},     {KeybindAction::DecreaseFov, SDLK_l},
};

const GameControllerKeybinds DEFAULT_GAME_CONTROLLER_BINDS = {
    {KeybindAction::MoveForward, 0},     {KeybindAction::MoveBackward, 1}, {KeybindAction::MoveLeft, 2},
    {KeybindAction::MoveRight, 3},       {KeybindAction::TurnLeft, 4},     {KeybindAction::TurnRight, 5},
    {KeybindAction::Shoot, 6},           {KeybindAction::OpenMenu, 7},     {KeybindAction::IncreaseQuality, 8},
    {KeybindAction::DecreaseQuality, 9}, {KeybindAction::IncreaseFov, 10}, {KeybindAction::DecreaseFov, 11},
};

class Inputs {
public:
  Inputs(Window *window);
  ~Inputs();

  void update();
  bool isActionPressed(KeybindAction action) const;

  Keyboard *keyboard() const;
  Mouse *mouse() const;
  GameController *gameController() const;

  int mouseX() const;
  int mouseY() const;

private:
  mutable std::recursive_mutex mutex_;

  Window *window_;
  Keyboard *keyboard_;
  GameController *gameController_;
  Mouse *mouse_;

  KeyboardKeybinds keyboardKeybinds_ = DEFAULT_KEYBOARD_BINDS;
  GameControllerKeybinds gameControllerKeybinds_ = DEFAULT_GAME_CONTROLLER_BINDS;
};