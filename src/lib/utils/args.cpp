#include "utils/args.hpp"
#include "constants.hpp"

args::Args args::parse(const int argc, const char **argv) {
  CLI::App app(std::string(NAME) + " " + VERSION);
  args::Args args;

  app.description("A simple Doom-like game engine written in C++ using SDL2.");
  app.add_option("-w,--wad", args.wadFileToPrint, "WAD file to print");

  try {
    app.parse(argc, argv);
  } catch (const CLI::ParseError &e) {
    if (e.get_exit_code() == static_cast<int>(CLI::ExitCodes::Success)) {
      std::cout << app.help() << std::endl;
      args.helpDisplayed = true;
      return args;
    }
    throw;
  }

  return args;
}