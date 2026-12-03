#include "game/game_thread.hpp"
#include "game/player.hpp"
#include "game/player_control.hpp"
#include "input/game_controller.hpp"
#include "input/keybinds.hpp"
#include "input/keyboard.hpp"
#include "input/mouse.hpp"
#include "render/bsp_renderer.hpp"
#include "render/canvas.hpp"
#include "render/texture_store.hpp"
#include "render/window.hpp"
#include "wad/wad_parser.hpp"
#include <SDL2/SDL.h>
#include <string>

constexpr int WIDTH = 1920 / 2, HEIGHT = 1080 / 2;
constexpr double TIC_MS = 1000.0 / 35.0;

// Position et angle du joueur 1 (thing de type 1), converties dans le repere du Player (y inverse)
static bool findPlayerStart(const wad::WadData &wad, Vec2 &pos, float &angle) {
  for (const wad::Thing &t : wad.things) {
    if (t.thingType == 1) {
      pos = Vec2(t.xPos, -t.yPos);
      angle = -t.angle * float(M_PI) / 180.0f;
      return true;
    }
  }
  return false;
}

int main(int argc, char **argv) {
  const std::string wadPath = argc > 1 ? argv[1] : DEFAULT_WAD;
  wad::WadParser wadParser;
  wad::WadData wadData = wadParser.parse(wadPath);
  TextureStore textures;
  BspRenderer renderer(wadData, textures);

  Window window(WIDTH, HEIGHT);
  Canvas canvas(&window);
  Keyboard keyboard;
  GameController gameController;
  Mouse mouse(&window);
  Keybinds keybinds(&keyboard, &gameController, &mouse);

  Player player;
  Vec2 start;
  float startAngle = 0.0f;
  if (findPlayerStart(wadData, start, startAngle)) {
    player.setPosition(start);
    player.setAngle(startAngle);
  }
  PlayerControl playerControl(&player, &keybinds);

  GameThread game(player);
  game.addStep([&player] { player.update(); });
  game.addStep([&playerControl] { playerControl.update(); });
  // game.addStep([&keybinds, &canvas] {
  //   if (keybinds.isActionPressed(KeybindAction::IncreaseQuality))
  //     canvas.setQuality(canvas.quality() + 0.05f);
  //   if (keybinds.isActionPressed(KeybindAction::DecreaseQuality))
  //     canvas.setQuality(canvas.quality() - 0.05f);
  // });
  game.start();

  bool running = true;

  window.setEventListener(SDL_QUIT, [&running](const SDL_Event &) { running = false; });

  while (running) {
    window.handleEvents();
    keybinds.update();

    canvas.clear(rgb(0, 0, 0));

    renderer.render(canvas, game.snapshot());
    canvas.text(std::string("Hello, World!"), rgb(255, 255, 255), 50, 50);
    canvas.circle(canvas.x(mouse.x()), canvas.y(mouse.y()), 10, rgb(255, 0, 0), true);

    canvas.render();
  }
}