#pragma once

#include <string_view>
#include <vector>

#include "wad/data_types.hpp"
#include "wad/wad_data.hpp"
#include "wad/wad_part_parsers.hpp"

namespace wad {
class WadParser {
private:
  WadPartParser<Header> *headerParser_;
  WadPartParser<Directory> *directoryParser_;

  WadPartParser<Thing> *thingParser_;
  WadPartParser<LineDef> *linedefParser_;
  WadPartParser<SideDef> *sidedefParser_;
  WadPartParser<Vertex> *vertexParser_;
  WadPartParser<Seg> *segParser_;
  WadPartParser<Subsector> *subsectorParser_;
  WadPartParser<Node> *nodeParser_;
  WadPartParser<Sector> *sectorParser_;

  template <typename T> std::vector<T> parseLump(std::string_view data, wad::Directory, WadPartParser<T> *parser, int recordSize);

public:
  WadParser();
  ~WadParser();

  WadData parse(const std::string &filepath);
};
} // namespace wad