#include <fstream>
#include <string>
#include <vector>
#include <iostream>

#include "wad/wad_parser.hpp"
#include "wad/data_types.hpp"

wad::WadParser::WadParser() {
  this->headerParser_ = getHeaderParser();
  this->directoryParser_ = getDirectoryParser();
  this->thingParser_ = getThingParser();
  this->linedefParser_ = getLinedefParser();
  this->sidedefParser_ = getSidedefParser();
  this->vertexParser_ = getVertexParser();
  this->segParser_ = getSegParser();
  this->subsectorParser_ = getSubsectorParser();
  this->nodeParser_ = getNodeParser();
  this->sectorParser_ = getSectorParser();
}

wad::WadParser::~WadParser() {
  delete this->headerParser_;
  delete this->directoryParser_;
  delete this->thingParser_;
  delete this->linedefParser_;
  delete this->sidedefParser_;
  delete this->vertexParser_;
  delete this->segParser_;
  delete this->subsectorParser_;
  delete this->nodeParser_;
  delete this->sectorParser_;
}

wad::WadData wad::WadParser::parse(const std::string &filepath) {
  wad::WadData wadData;

  std::ifstream file(filepath, std::ios::binary);
  if (!file.is_open()) {
    throw std::runtime_error("Failed to open WAD file: " + filepath);
  }

  std::string fileData((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
  file.close();

  const std::string_view view(fileData); // substr on a view does not copy

  std::string_view headerSubStr = view.substr(0, 12);
  wadData.header = this->headerParser_->parse(headerSubStr);

  std::string_view directoriesSubStr = view.substr(wadData.header.directoryOffset, wadData.header.numLumps * 16);

  for (int i = 0; i < wadData.header.numLumps; ++i) {
    std::string_view directorySubStr = directoriesSubStr.substr(i * 16, 16);
    wad::Directory directory = this->directoryParser_->parse(directorySubStr);
    wadData.directories.push_back(directory);
  }

  wadData.things =
      this->parseLump<wad::Thing>(view, wadData.directories[LUMP_INDICIES::THINGS], this->thingParser_, 10);
  wadData.linedefs =
      this->parseLump<wad::LineDef>(view, wadData.directories[LUMP_INDICIES::LINEDEFS], this->linedefParser_, 14);
  wadData.sidedefs =
      this->parseLump<wad::SideDef>(view, wadData.directories[LUMP_INDICIES::SIDEDEFS], this->sidedefParser_, 30);
  wadData.vertices =
      this->parseLump<wad::Vertex>(view, wadData.directories[LUMP_INDICIES::VERTEXES], this->vertexParser_, 4);
  wadData.segs = this->parseLump<wad::Seg>(view, wadData.directories[LUMP_INDICIES::SEGS], this->segParser_, 12);
  wadData.subsectors =
      this->parseLump<wad::Subsector>(view, wadData.directories[LUMP_INDICIES::SSECTORS], this->subsectorParser_, 4);
  wadData.nodes = this->parseLump<wad::Node>(view, wadData.directories[LUMP_INDICIES::NODES], this->nodeParser_, 28);
  wadData.sectors =
      this->parseLump<wad::Sector>(view, wadData.directories[LUMP_INDICIES::SECTORS], this->sectorParser_, 26);

  return wadData;
}

template <typename T>
std::vector<T> wad::WadParser::parseLump(std::string_view data, wad::Directory directory, WadPartParser<T> *parser, int recordSize) {
  std::vector<T> lumps;
  lumps.reserve(directory.lumpSize > 0 ? directory.lumpSize / recordSize : 0);
  for (int i = 0; i < directory.lumpSize; i += recordSize) {
    std::string_view lumpSubStr = data.substr(directory.lumpOffset + i, recordSize);
    T lump = parser->parse(lumpSubStr);
    lumps.push_back(lump);
  }
  return lumps;
}
