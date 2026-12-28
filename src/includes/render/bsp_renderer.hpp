#pragma once

#include "game/player.hpp"
#include "render/canvas.hpp"
#include "render/texture_store.hpp"
#include "utils/vec2.hpp"
#include "utils/worker_pool.hpp"
#include "wad/wad_data.hpp"
#include <cstdint>
#include <vector>

// Pseudo-3D rendering of a WAD map by traversing the BSP tree, as in the original Doom.
//
// The BSP provides the walls directly in near-to-far order: traverse the tree, visiting the side
// containing the player first. Each seg (part of a linedef) facing the player is projected onto
// the screen, then drawn column by column:
//  - one-sided wall: solid wall; the column is closed
//  - two-sided wall: upper/lower walls (steps, lintels) shrink the visible column window [top, bot),
//    and subsequent segs are drawn only within that window
// Traversal stops once all columns are closed. No ray/linedef tests are performed.
//
// Multithreading: the screen is split into column strips, and each thread traverses the BSP for its
// strip (nodes outside the strip are culled immediately).
//
// Coordinates: same convention as Raycaster; the WAD uses an inverted y-axis (y' = -y).
class BspRenderer {
public:
  // threads: number of rendering threads (defaults to available cores - 1)
  BspRenderer(const wad::WadData &wad, TextureStore &textures, unsigned threads = WorkerPool::defaultThreadCount());

  unsigned threads() const { return this->pool_.size(); }

  // Draws the player's view into pixels (width * height, row by row).
  void render(Canvas &canvas, const Player &player);

  // Returns the index of the sector containing p (Player coordinates), or -1 if not found.
  int sectorAt(const Vec2 &p) const;

private:
  struct SegInfo {
    Vec2 p;      // Start vertex (in inverted-y coordinates)
    Vec2 d;      // Start-to-end vector
    Vec2 normal; // Unit normal of the visible side (right side of the seg)
    float len;
    float offset; // Distance along the linedef to the start of the seg
    int near;     // Sidedef on the visible side
    int far;      // Sidedef on the opposite side; -1 for a solid wall
    int flags;
  };
  struct SideTex {
    const Texture *upper;
    const Texture *lower;
    const Texture *middle;
  };
  struct SectorTex {
    const Texture *floor;
    const Texture *ceil;
    bool skyCeil;
  };
  struct View {
    Canvas *cv;
    int w;
    int h;
    Vec2 pos;    // Player coordinates
    Vec2 posWad; // WAD coordinates (y points up), used to traverse the BSP
    Vec2 dir;
    Vec2 right;
    float planeLen;
    float eyeZ;
    float focal;
    float horizon;
    Color *pixels; // Direct access to the framebuffer (w * h)
  };
  // Column strip [x0, x1) processed by one thread
  struct Strip {
    int x0, x1;
    int *top; // Visible window for each column: rows [top, bot)
    int *bot;
    int open; // Number of columns not yet closed
    float tanL, tanR;
  };

  void renderStrip(const View &v, int x0, int x1, unsigned worker);
  void visitNode(const View &v, Strip &s, uint16_t id) const;
  bool boxVisible(const View &v, const Strip &s, const wad::BBox &box) const;
  void drawSubsector(const View &v, Strip &s, size_t index) const;
  void drawSeg(const View &v, Strip &s, const SegInfo &g) const;
  void drawColumn(const View &v, Strip &s, int x, const SegInfo &g, float t, float u, const Vec2 &ray) const;
  void drawWall(const View &v, int x, int y0, int y1, const Texture *tex, float t, float u, float zTop,
                int light) const;
  void drawPlane(const View &v, int x, int y0, int y1, const Texture *tex, bool sky, float planeZ, int light,
                 const Vec2 &ray) const;

  const wad::WadData &wad_;
  std::vector<SegInfo> segs_;
  std::vector<SideTex> sideTex_;
  std::vector<SectorTex> sectorTex_;
  WorkerPool pool_;
  std::vector<std::vector<int>> topPerWorker_; // Window buffers, one per thread
  std::vector<std::vector<int>> botPerWorker_;
  // Per-row tables, rebuilt once per frame and read by all threads
  std::vector<float> rowDist_;   // focal / (row - horizon), 0 on the horizon row
  std::vector<uint32_t> skyRow_; // Sky color of each row
};
