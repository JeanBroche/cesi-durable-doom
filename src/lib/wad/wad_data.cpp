#include "wad/wad_data.hpp"
#include <cmath>
#include <iostream>

void wad::printWadData(const wad::WadData &wadData) {
  std::cout << "Header: " << std::endl;
  std::cout << "  Identification: " << wadData.header.magic << std::endl;
  std::cout << "  NumLumps: " << wadData.header.numLumps << std::endl;
  std::cout << "  InfoTableOffset: " << wadData.header.directoryOffset << std::endl;

  std::cout << "Directories: " << std::endl;
  for (const auto &directory : wadData.directories) {
    std::cout << "  LumpOffset: " << directory.lumpOffset << ", LumpSize: " << directory.lumpSize
              << ", LumpName: " << directory.lumpName << std::endl;
  }

  std::cout << "Things: " << std::endl;
  for (const auto &thing : wadData.things) {
    std::cout << "  X: " << thing.xPos << ", Y: " << thing.yPos << ", Angle: " << thing.angle
              << ", Type: " << thing.thingType << ", Flags: " << thing.flags << std::endl;
  }

  std::cout << "LineDefs: " << std::endl;
  for (const auto &linedef : wadData.linedefs) {
    std::cout << "  StartVertex: " << linedef.startVertex << ", EndVertex: " << linedef.endVertex
              << ", Flags: " << linedef.flags << ", LineType: " << linedef.specialType
              << ", SectorTag: " << linedef.sectorTag << std::endl;
  }

  std::cout << "SideDefs: " << std::endl;
  for (const auto &sidedef : wadData.sidedefs) {
    std::cout << "  XOffset: " << sidedef.xOffset << ", YOffset: " << sidedef.yOffset
              << ", UpperTexture: " << sidedef.upperTexture << ", LowerTexture: " << sidedef.lowerTexture
              << ", MiddleTexture: " << sidedef.middleTexture << std::endl;
  }
}

bool wad::findPlayerStart(const wad::WadData &wad, Vec2 &pos, float &angle) {
  for (const wad::Thing &t : wad.things) {
    if (t.thingType == 1) {
      pos = Vec2(t.xPos, -t.yPos);
      angle = -t.angle * float(M_PI) / 180.0f;
      return true;
    }
  }
  return false;
}