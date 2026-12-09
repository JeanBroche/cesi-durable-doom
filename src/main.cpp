#include "constants.hpp"
#include "game/game_thread.hpp"
#include "game/level_store.hpp"
#include "game/player.hpp"
#include "game/player_control.hpp"
#include "input/inputs.hpp"
#include "render/canvas.hpp"
#include "render/texture_store.hpp"
#include "render/window.hpp"
#include "utils/args.hpp"
#include "wad/wad_parser.hpp"
#include <SDL2/SDL.h>
#include <iostream>
#include <string>

int main(const int argc, const char **argv) {
  SDL_SetMainReady();

  try {
    // ╭────────────────────────────────────────────────────────╮
    // │                          ARGS                          │
    // ╰────────────────────────────────────────────────────────╯

    args::Args args = args::parse(argc, argv);
    if (args.helpDisplayed)
      return 0;

    if (!args.wadFileToPrint.empty()) {
      wad::WadParser parser;
      wad::WadData wadData = parser.parse(args.wadFileToPrint);
      wad::printWadData(wadData);
      return 0;
    }

    // ╭────────────────────────────────────────────────────────╮
    // │                          GAME                          │
    // ╰────────────────────────────────────────────────────────╯

    TextureStore textures;
    LevelStore levels(LEVELS_DIR, textures);

    Window window(WIDTH, HEIGHT);
    Canvas canvas(&window);
    Inputs inputs(&window);

    Player player;
    levels.current().setPlayerStart(player);
    PlayerControl playerControl(&player, &inputs);

    GameThread game(player);
    game.addStep([&player] { player.update(); });
    game.addStep([&playerControl] { playerControl.update(); });
    game.start();

    bool running = true;

    window.setEventListener(SDL_QUIT, [&running](const SDL_Event &) { running = false; });

    while (running) {
      // Get the latest snapshot of the game state (player position, angle, etc.)
      Snapshot snapshot = game.snapshot();

      window.handleEvents();
      inputs.update();

      canvas.clear(rgb(0, 0, 0));

      levels.current().render(canvas, snapshot.player);
      canvas.circle(canvas.x(inputs.mouseX()), canvas.y(inputs.mouseY()), 3, rgb(255, 0, 0), true);

      canvas.render();
    }

    game.stop();
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << std::endl;
    return 1;
  }

  return 0;
}