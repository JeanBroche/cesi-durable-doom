#pragma once

#include <cstdint>
constexpr const char *NAME = "RecycleDOOM";
constexpr const char *VERSION = "1.0";

constexpr const int WIDTH = 1920 / 2;
constexpr const int HEIGHT = 1080 / 2;
constexpr const double TIC_MS = 1000.0 / 35.0;
constexpr const int MAX_LAG_TICS = 5;

constexpr const char *DEFAULT_LEVEL_NAME = "E1M1";

constexpr const char *LEVELS_DIR = "assets/levels";
constexpr const char *TEXTURE_DIR = "assets/textures";

constexpr const float PLAYER_DEFAULT_SPEED = 10.0f;
constexpr const float PLAYER_TURN_SPEED = 0.2f;
constexpr const float PLAYER_DEFAULT_FOV = 110.0f;

constexpr const float DEFAULT_QUALITY = 0.5f;

constexpr const char *FONT_PATH = "assets/fonts/Silkscreen/Silkscreen-Regular.ttf";

constexpr const float EYE_HEIGHT = 41.0f; // eye height above the ground (Doom units)
constexpr const float NEAR_PLANE = 1.0f;
constexpr const int MIN_STRIP_WIDTH = 16;
constexpr const int ML_DONTPEGTOP = 0x0008;
constexpr const int ML_DONTPEGBOTTOM = 0x0010;
constexpr const uint32_t MISSING_TEXTURE = 0xFF404040;