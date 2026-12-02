#pragma once

#include <functional>
#include <string>

#include "wad/data_types.hpp"

namespace wad {
template <typename T> class WadPartParser {
private:
  std::function<T(const std::string &)> parser_;

public:
  WadPartParser(std::function<T(const std::string &)> parser) : parser_(std::move(parser)) {}

  T parse(const std::string &data) { return parser_(data); }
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
