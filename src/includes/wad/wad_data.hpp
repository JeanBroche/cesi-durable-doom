#pragma once

#include <vector>

#include "wad/data_types.hpp"

namespace wad {
struct WadData {
  Header header;
  std::vector<Directory> directories;
  std::vector<Thing> things;
  std::vector<LineDef> linedefs;
  std::vector<SideDef> sidedefs;
  std::vector<Vertex> vertices;
  std::vector<Seg> segs;
  std::vector<Subsector> subsectors;
  std::vector<BBox> bboxes;
  std::vector<Node> nodes;
  std::vector<Sector> sectors;
};

void printWadData(const WadData &wadData);

} // namespace wad