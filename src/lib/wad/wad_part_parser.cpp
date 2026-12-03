#include "wad/data_types.hpp"
#include "wad/helper.hpp"
#include "wad/wad_part_parsers.hpp"

wad::WadPartParser<wad::Thing> *wad::getThingParser() {
  return new WadPartParser<Thing>([](const std::string &buffer) {
    wad::Thing thing;
    thing.xPos = bufferToInt16(buffer, 0);
    thing.yPos = bufferToInt16(buffer, 2);
    thing.angle = bufferToInt16(buffer, 4);
    thing.thingType = bufferToInt16(buffer, 6);
    thing.flags = bufferToInt16(buffer, 8);
    return thing;
  });
}

wad::WadPartParser<wad::Vertex> *wad::getVertexParser() {
  return new WadPartParser<Vertex>([](const std::string &buffer) {
    wad::Vertex vertex;
    vertex.x = bufferToInt16(buffer, 0);
    vertex.y = bufferToInt16(buffer, 2);
    return vertex;
  });
}

wad::WadPartParser<wad::LineDef> *wad::getLinedefParser() {
  return new WadPartParser<LineDef>([](const std::string &buffer) {
    wad::LineDef linedef;
    linedef.startVertex = bufferToInt16(buffer, 0);
    linedef.endVertex = bufferToInt16(buffer, 2);
    linedef.flags = bufferToInt16(buffer, 4);
    linedef.specialType = bufferToInt16(buffer, 6);
    linedef.sectorTag = bufferToInt16(buffer, 8);
    linedef.frontSidedef = bufferToInt16(buffer, 10);
    linedef.backSidedef = bufferToInt16(buffer, 12);
    return linedef;
  });
}

wad::WadPartParser<wad::SideDef> *wad::getSidedefParser() {
  return new WadPartParser<SideDef>([](const std::string &buffer) {
    wad::SideDef sidedef;
    sidedef.xOffset = bufferToInt16(buffer, 0);
    sidedef.yOffset = bufferToInt16(buffer, 2);
    sidedef.upperTexture = bufferToString(buffer, 4, 8);
    sidedef.lowerTexture = bufferToString(buffer, 12, 8);
    sidedef.middleTexture = bufferToString(buffer, 20, 8);
    sidedef.sectorId = bufferToInt16(buffer, 28);
    return sidedef;
  });
}

wad::WadPartParser<wad::Sector> *wad::getSectorParser() {
  return new WadPartParser<Sector>([](const std::string &buffer) {
    wad::Sector sector;
    sector.floorHeight = bufferToInt16(buffer, 0);
    sector.ceilingHeight = bufferToInt16(buffer, 2);
    sector.floorTexture = bufferToString(buffer, 4, 8);
    sector.ceilingTexture = bufferToString(buffer, 12, 8);
    sector.lightLevel = bufferToInt16(buffer, 20);
    sector.specialType = bufferToInt16(buffer, 22);
    sector.sectorTag = bufferToInt16(buffer, 24);
    return sector;
  });
}

wad::WadPartParser<wad::Seg> *wad::getSegParser() {
  return new WadPartParser<Seg>([](const std::string &buffer) {
    wad::Seg seg;
    seg.startVertexId = bufferToInt16(buffer, 0);
    seg.endVertexId = bufferToInt16(buffer, 2);
    seg.angle = bufferToInt16(buffer, 4);
    seg.linedefId = bufferToInt16(buffer, 6);
    seg.direction = bufferToInt16(buffer, 8);
    seg.offset = bufferToInt16(buffer, 10);
    return seg;
  });
}

wad::WadPartParser<wad::Subsector> *wad::getSubsectorParser() {
  return new WadPartParser<Subsector>([](const std::string &buffer) {
    wad::Subsector subsector;
    subsector.seg_count = bufferToInt16(buffer, 0);
    subsector.firstSegId = bufferToInt16(buffer, 2);
    return subsector;
  });
}

wad::WadPartParser<wad::Node> *wad::getNodeParser() {
  return new WadPartParser<Node>([](const std::string &buffer) {
    wad::Node node;
    node.xPartition = bufferToInt16(buffer, 0);
    node.yPartition = bufferToInt16(buffer, 2);
    node.dxPartition = bufferToInt16(buffer, 4);
    node.dyPartition = bufferToInt16(buffer, 6);
    // Dans le WAD, la bbox du fils droit (front) vient avant celle du fils gauche (back)
    node.rightBbox.top = bufferToInt16(buffer, 8);
    node.rightBbox.bottom = bufferToInt16(buffer, 10);
    node.rightBbox.left = bufferToInt16(buffer, 12);
    node.rightBbox.right = bufferToInt16(buffer, 14);
    node.leftBbox.top = bufferToInt16(buffer, 16);
    node.leftBbox.bottom = bufferToInt16(buffer, 18);
    node.leftBbox.left = bufferToInt16(buffer, 20);
    node.leftBbox.right = bufferToInt16(buffer, 22);
    node.frontChildId = bufferToInt16(buffer, 24);
    node.backChildId = bufferToInt16(buffer, 26);
    return node;
  });
}

wad::WadPartParser<wad::Header> *wad::getHeaderParser() {
  return new WadPartParser<Header>([](const std::string &buffer) {
    wad::Header header;
    header.magic = bufferToString(buffer, 0, 4);
    header.numLumps = bufferToInt32(buffer, 4);
    header.directoryOffset = bufferToInt32(buffer, 8);
    return header;
  });
}

wad::WadPartParser<wad::Directory> *wad::getDirectoryParser() {
  return new WadPartParser<Directory>([](const std::string &buffer) {
    wad::Directory directory;
    directory.lumpOffset = bufferToInt32(buffer, 0);
    directory.lumpSize = bufferToInt32(buffer, 4);
    directory.lumpName = bufferToString(buffer, 8, 8);
    return directory;
  });
}
