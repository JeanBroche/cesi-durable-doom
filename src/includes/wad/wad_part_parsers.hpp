#pragma once

#include <functional>
#include <string>
#include <string_view>

#include "wad/data_types.hpp"

namespace wad {
template <typename T> class WadPartParser {
private:
  std::function<T(std::string_view)> parser_;

public:
  WadPartParser(std::function<T(std::string_view)> parser) : parser_(std::move(parser)) {}

  T parse(std::string_view data) { return parser_(data); }
};

WadPartParser<Thing> *getThingParser();
WadPartParser<LineDef> *getLinedefParser();
WadPartParser<SideDef> *getSidedefParser();
WadPartParser<Vertex> *getVertexParser();
WadPartParser<Seg> *getSegParser();
WadPartParser<Subsector> *getSubsectorParser();
// WadPartParser<BBox> *getBBoxParser();
WadPartParser<Node> *getNodeParser();
WadPartParser<Sector> *getSectorParser();
// WadPartParser<Reject> *getRejectParser();
// WadPartParser<BlockMap> *getBlockmapParser();

WadPartParser<Header> *getHeaderParser();
WadPartParser<Directory> *getDirectoryParser();
} // namespace wad
