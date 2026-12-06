#include "utils/string.hpp"
#include <cctype>

std::string string::lowercaseName(const std::string &name) {
  std::string result = name;
  for (char &c : result)
    c = char(std::tolower(static_cast<unsigned char>(c)));
  return result;
}