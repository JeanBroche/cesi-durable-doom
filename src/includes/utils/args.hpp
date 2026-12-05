#pragma once

#include <CLI/CLI.hpp>

namespace args {
struct Args {
  std::string wadFileToPrint;
  bool helpDisplayed = false;
};

Args parse(const int argc, const char **argv);
} // namespace args