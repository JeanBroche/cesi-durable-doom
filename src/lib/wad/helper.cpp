#include "wad/helper.hpp"

int16_t bufferToInt16(const std::string &buffer, int offset) {
  return *reinterpret_cast<const int16_t *>(buffer.data() + offset);
}

int32_t bufferToInt32(const std::string &buffer, int offset) {
  return *reinterpret_cast<const int32_t *>(buffer.data() + offset);
}

std::string bufferToString(const std::string &buffer, int offset, int length) {
  std::string s = buffer.substr(offset, length);
  s.resize(s.find('\0') == std::string::npos ? s.size() : s.find('\0'));
  return s;
}
