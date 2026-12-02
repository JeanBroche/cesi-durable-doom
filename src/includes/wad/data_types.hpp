#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace wad {

enum LUMP_INDICIES {
  THINGS = 1,
  LINEDEFS = 2,
  SIDEDEFS = 3,
  VERTEXES = 4,
  SEGS = 5,
  SSECTORS = 6,
  NODES = 7,
  SECTORS = 8,
  REJECTS = 9,
  BLOCKMAPS = 10,
};

enum THING_TYPE {
  ENEMY = 1,
  WEAPON = 2,
  AMMO = 3,
  ARTIFACT = 4,
  POWERUP = 5,
  KEY = 6,
  OBSTACLE = 7,
  DECOR = 8,
  OTHER = 9,
};

struct Thing {
  // 10 bytes
  int16_t xPos;
  int16_t yPos;
  int16_t angle;
  int16_t thingType;
  int16_t flags;
};

struct ThingType {
  THING_TYPE type;
  std::vector<int> thingNumbers;
};

extern std::vector<ThingType> thing_types;
THING_TYPE getThingType(int thing_type);

struct LineDef {
  // 14 bytes total
  int16_t startVertex;
  int16_t endVertex;
  int16_t flags;
  int16_t specialType;
  int16_t sectorTag;
  int16_t frontSidedef;
  int16_t backSidedef;
};

struct SideDef {
  // 30 bytes total
  int16_t xOffset;
  int16_t yOffset;
  std::string upperTexture;
  std::string lowerTexture;
  std::string middleTexture;
  int16_t sectorId;
};

struct Vertex {
  // 4 bytes total
  int16_t x;
  int16_t y;
};

struct Seg {
  // 12 bytes total
  int16_t startVertexId;
  int16_t endVertexId;
  int16_t angle;
  int16_t linedefId;
  int16_t direction;
  int16_t offset;
};

struct Subsector {
  // 4 bytes
  int16_t seg_count;
  int16_t firstSegId;
};

struct BBox {
  // 8 bytes total
  int16_t top;
  int16_t bottom;
  int16_t left;
  int16_t right;
};

struct Node {
  // 28 bytes total
  int16_t xPartition;
  int16_t yPartition;
  int16_t dxPartition;
  int16_t dyPartition;
  BBox leftBbox;
  BBox rightBbox;
  int16_t frontChildId;
  int16_t backChildId;
};

struct Sector {
  // 26 bytes total
  int16_t floorHeight;
  int16_t ceilingHeight;
  std::string floorTexture;
  std::string ceilingTexture;
  int16_t lightLevel;
  int16_t specialType;
  int16_t sectorTag;
};

struct Reject {
  // 4 bytes total
  int16_t numReject;
  int16_t firstReject;
};

struct BlockMap {
  // 4 bytes total
  int16_t originX;
  int16_t originY;
};

struct Header {
  // 12 bytes total
  std::string magic;
  int32_t numLumps;
  int32_t directoryOffset;
};

struct Directory {
  // 16 bytes total
  std::string lumpName;
  int32_t lumpOffset;
  int32_t lumpSize;
};

} // namespace wad
