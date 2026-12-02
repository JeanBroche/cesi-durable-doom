#pragma once

#include <cstdint>
#include <string>

int16_t bufferToInt16(const std::string &buffer, int offset);
int32_t bufferToInt32(const std::string &buffer, int offset);
std::string bufferToString(const std::string &buffer, int offset, int length);
