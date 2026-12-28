#pragma once

#include <cstdint>
#include <string>
#include <string_view>

int16_t bufferToInt16(std::string_view buffer, int offset);
int32_t bufferToInt32(std::string_view buffer, int offset);
std::string bufferToString(std::string_view buffer, int offset, int length);
