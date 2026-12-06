#include "wad/helper.hpp"
#include <cstring>

int16_t bufferToInt16(const std::string &buffer, int offset) {
  int16_t value;
  std::memcpy(&value, buffer.data() + offset, sizeof(int16_t));
  return value;
}

int32_t bufferToInt32(const std::string &buffer, int offset) {
  int32_t value;
  std::memcpy(&value, buffer.data() + offset, sizeof(int32_t));
  return value;
}

std::string bufferToString(const std::string &buffer, int offset, int length) {
  std::string s = buffer.substr(offset, length);
  s.resize(s.find('\0') == std::string::npos ? s.size() : s.find('\0'));
  return s;
}
