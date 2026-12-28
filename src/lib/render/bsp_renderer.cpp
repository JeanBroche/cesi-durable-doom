#include "render/bsp_renderer.hpp"
#include "constants.hpp"
#include <algorithm>
#include <cmath>

namespace {

inline float cross(const Vec2 &a, const Vec2 &b) { return a.x * b.y - a.y * b.x; }
inline float dot(const Vec2 &a, const Vec2 &b) { return a.x * b.x + a.y * b.y; }

inline int lightFactor(int light, float dist) {
  float falloff = std::clamp(1.0f - dist / 2000.0f, 0.25f, 1.0f);
  float l = std::clamp(light / 255.0f * falloff, 0.0f, 1.0f);
  int level = int(l * 31.0f + 0.5f); // 0..31
  return level * 256 / 31;           // 0..256
}

inline uint32_t shade(uint32_t c, int f) {
  uint32_t r = (((c >> 16) & 0xFF) * f) >> 8;
  uint32_t g = (((c >> 8) & 0xFF) * f) >> 8;
  uint32_t b = ((c & 0xFF) * f) >> 8;
  return 0xFF000000u | (r << 16) | (g << 8) | b;
}

inline uint32_t skyColor(int y, int h) {
  float k = std::clamp(float(y) / (h * 0.5f), 0.0f, 1.0f);
  int r = int(20 + 80 * k), g = int(40 + 100 * k), b = int(110 + 100 * k);
  return 0xFF000000u | (uint32_t(r) << 16) | (uint32_t(g) << 8) | uint32_t(b);
}

inline int toInt(float v) { return int(std::clamp(v, -100000.0f, 100000.0f)); }

// std::floor / std::lround are library calls without -msse4.1; these compile to a few instructions
inline int fastFloor(float v) {
  const int i = int(v);
  return i - (v < float(i));
}
inline int fastRound(float v) { return int(v >= 0.0f ? v + 0.5f : v - 0.5f); }

// Same result as the modulo in Texture::at, but uses a bit mask for power-of-two sizes
inline int wrap(int i, int size) {
  if ((size & (size - 1)) == 0)
    return i & (size - 1);
  i %= size;
  return i < 0 ? i + size : i;
}

} // namespace

BspRenderer::BspRenderer(const wad::WadData &wad, TextureStore &textures, unsigned threads)
    : wad_(wad), pool_(threads), topPerWorker_(pool_.size()), botPerWorker_(pool_.size()) {
  // Segs -> donnees precalculees dans le repere y inverse
  for (const wad::Seg &seg : wad.segs) {
    const wad::LineDef &ld = wad.linedefs[seg.linedefId];
    const wad::Vertex &v1 = wad.vertices[seg.startVertexId];
    const wad::Vertex &v2 = wad.vertices[seg.endVertexId];
    SegInfo g;
    g.p = Vec2(v1.x, -v1.y);
    g.d = Vec2(v2.x - v1.x, -(v2.y - v1.y));
    g.len = g.d.length();
    // Cote visible = droite du seg. Apres inversion de y : (-dy, dx)
    g.normal = g.len > 0.0f ? Vec2(-g.d.y, g.d.x) / g.len : Vec2(0, 0);
    g.offset = float(uint16_t(seg.offset));
    g.near = seg.direction ? ld.backSidedef : ld.frontSidedef;
    g.far = seg.direction ? ld.frontSidedef : ld.backSidedef;
    g.flags = ld.flags;
    this->segs_.push_back(g);
  }

  for (const wad::SideDef &sd : wad.sidedefs)
    this->sideTex_.push_back(
        {textures.wall(sd.upperTexture), textures.wall(sd.lowerTexture), textures.wall(sd.middleTexture)});

  for (const wad::Sector &s : wad.sectors)
    this->sectorTex_.push_back(
        {textures.flat(s.floorTexture), textures.flat(s.ceilingTexture), s.ceilingTexture == "F_SKY1"});
}

int BspRenderer::sectorAt(const Vec2 &p) const {
  if (this->wad_.subsectors.empty())
    return -1;

  // Descente dans le BSP, en coordonnees WAD (y vers le haut)
  const float x = p.x, y = -p.y;
  size_t subsector = 0;
  if (!this->wad_.nodes.empty()) {
    uint16_t id = uint16_t(this->wad_.nodes.size() - 1); // la racine est le dernier node
    while (!(id & 0x8000)) {
      if (id >= this->wad_.nodes.size())
        return -1;
      const wad::Node &n = this->wad_.nodes[id];
      float dx = x - n.xPartition, dy = y - n.yPartition;
      bool front = dx * n.dyPartition - dy * n.dxPartition > 0;
      id = uint16_t(front ? n.frontChildId : n.backChildId);
    }
    subsector = id & 0x7FFF;
  }
  if (subsector >= this->wad_.subsectors.size())
    return -1;

  // Le secteur est celui du premier seg du sous secteur, du cote que ce seg regarde
  const wad::Subsector &ss = this->wad_.subsectors[subsector];
  if (ss.firstSegId < 0 || size_t(ss.firstSegId) >= this->segs_.size())
    return -1;
  const int sidedef = this->segs_[ss.firstSegId].near;
  if (sidedef < 0)
    return -1;
  return this->wad_.sidedefs[sidedef].sectorId;
}

void BspRenderer::render(Canvas &canvas, const Player &player) {
  View v;
  v.cv = &canvas;
  v.w = canvas.width();
  v.h = canvas.height();
  v.pos = player.position();
  v.posWad = Vec2(v.pos.x, -v.pos.y);
  v.horizon = v.h * 0.5f;

  // Camera : dir = direction de visee (longueur 1), right = perpendiculaire. Un point en
  // coordonnees camera (cx, cz) = (dot(rel, right), dot(rel, dir)) tombe sur la colonne
  // width / 2 + cx * focal / cz.
  v.planeLen = std::tan(player.fov() * float(M_PI) / 360.0f);
  v.focal = (v.w * 0.5f) / v.planeLen;
  v.dir = Vec2::fromAngle(player.angle());
  v.right = Vec2(-v.dir.y, v.dir.x);

  const int sector = this->sectorAt(v.pos);
  v.eyeZ = (sector >= 0 ? this->wad_.sectors[sector].floorHeight : 0) + EYE_HEIGHT;

  v.pixels = canvas.pixels().data();

  // Everything that only depends on the row is computed once per frame instead of once per pixel
  this->rowDist_.resize(v.h);
  this->skyRow_.resize(v.h);
  for (int y = 0; y < v.h; ++y) {
    const float dy = y + 0.5f - v.horizon;
    this->rowDist_[y] = std::fabs(dy) < 0.01f ? 0.0f : v.focal / dy;
    this->skyRow_[y] = skyColor(y, v.h);
  }

  // Une bande par paquet de colonnes ; plusieurs bandes par thread pour equilibrer la charge
  const int threads = int(this->pool_.size());
  const int strips = threads == 1 ? 1 : std::clamp(threads * 2, 1, std::max(1, v.w / MIN_STRIP_WIDTH));
  this->pool_.parallelFor(strips, 1, [&](int begin, int end, unsigned worker) {
    for (int k = begin; k < end; ++k)
      this->renderStrip(v, k * v.w / strips, (k + 1) * v.w / strips, worker);
  });
}

void BspRenderer::renderStrip(const View &v, int x0, int x1, unsigned worker) {
  std::vector<int> &topBuf = this->topPerWorker_[worker];
  std::vector<int> &botBuf = this->botPerWorker_[worker];
  topBuf.assign(x1 - x0, 0);
  botBuf.assign(x1 - x0, v.h);

  Strip s;
  s.x0 = x0;
  s.x1 = x1;
  s.top = topBuf.data();
  s.bot = botBuf.data();
  s.open = x1 - x0;
  s.tanL = (x0 - v.w * 0.5f) / v.focal; // bords gauche / droit de la bande, en tangente
  s.tanR = (x1 - v.w * 0.5f) / v.focal;

  if (this->wad_.nodes.empty())
    this->drawSubsector(v, s, 0);
  else
    this->visitNode(v, s, uint16_t(this->wad_.nodes.size() - 1));
}

// Parcours du BSP du plus proche au plus lointain
void BspRenderer::visitNode(const View &v, Strip &s, uint16_t id) const {
  if (s.open == 0)
    return;
  if (id & 0x8000) {
    this->drawSubsector(v, s, id & 0x7FFF);
    return;
  }
  if (id >= this->wad_.nodes.size())
    return;

  const wad::Node &n = this->wad_.nodes[id];
  const float dx = v.posWad.x - n.xPartition, dy = v.posWad.y - n.yPartition;
  const bool front = dx * n.dyPartition - dy * n.dxPartition > 0;

  // Le cote du joueur d'abord (plus proche), l'autre seulement s'il peut etre visible
  this->visitNode(v, s, uint16_t(front ? n.frontChildId : n.backChildId));
  const wad::BBox &farBox = front ? n.leftBbox : n.rightBbox;
  if (this->boxVisible(v, s, farBox))
    this->visitNode(v, s, uint16_t(front ? n.backChildId : n.frontChildId));
}

// Elimine une boite entierement derriere le joueur ou hors de la bande de colonnes
bool BspRenderer::boxVisible(const View &v, const Strip &s, const wad::BBox &box) const {
  const float xs[2] = {float(box.left), float(box.right)};
  const float ys[2] = {float(-box.top), float(-box.bottom)}; // y inverse

  bool allBehind = true, allOutsideLeft = true, allOutsideRight = true;
  for (float x : xs) {
    for (float y : ys) {
      const Vec2 rel = Vec2(x, y) - v.pos;
      const float cx = dot(rel, v.right), cz = dot(rel, v.dir);
      if (cz > 0.0f)
        allBehind = false;
      if (cx - s.tanL * cz >= 0.0f)
        allOutsideLeft = false;
      if (cx - s.tanR * cz <= 0.0f)
        allOutsideRight = false;
    }
  }
  return !(allBehind || allOutsideLeft || allOutsideRight);
}

void BspRenderer::drawSubsector(const View &v, Strip &s, size_t index) const {
  if (index >= this->wad_.subsectors.size())
    return;
  const wad::Subsector &ss = this->wad_.subsectors[index];
  for (int i = 0; i < ss.segCount && s.open > 0; ++i) {
    size_t segIndex = size_t(ss.firstSegId) + i;
    if (segIndex < this->segs_.size())
      this->drawSeg(v, s, this->segs_[segIndex]);
  }
}

void BspRenderer::drawSeg(const View &v, Strip &s, const SegInfo &g) const {
  if (g.len <= 0.0f || g.near < 0)
    return;

  // Seg dos au joueur : ignore
  const Vec2 a = g.p - v.pos;
  if (dot(a, g.normal) >= 0.0f)
    return;

  // Extremites en coordonnees camera
  const Vec2 b = a + g.d;
  float xa = dot(a, v.right), za = dot(a, v.dir);
  float xb = dot(b, v.right), zb = dot(b, v.dir);

  // Coupe au plan proche
  if (za < NEAR_PLANE && zb < NEAR_PLANE)
    return;
  if (za < NEAR_PLANE) {
    float k = (NEAR_PLANE - za) / (zb - za);
    xa += (xb - xa) * k;
    za = NEAR_PLANE;
  } else if (zb < NEAR_PLANE) {
    float k = (NEAR_PLANE - zb) / (za - zb);
    xb += (xa - xb) * k;
    zb = NEAR_PLANE;
  }

  // Colonnes couvertes (centres de colonnes dans [sxa, sxb[), limitees a la bande
  const float sxa = v.w * 0.5f + xa * v.focal / za;
  const float sxb = v.w * 0.5f + xb * v.focal / zb;
  if (sxa >= sxb)
    return;
  const int x0 = std::max(s.x0, toInt(std::ceil(sxa - 0.5f)));
  const int x1 = std::min(s.x1, toInt(std::ceil(sxb - 0.5f)));

  for (int x = x0; x < x1; ++x) {
    if (s.top[x - s.x0] >= s.bot[x - s.x0])
      continue;

    // Intersection exacte du rayon de cette colonne avec la droite du seg
    const float camX = 2.0f * (x + 0.5f) / v.w - 1.0f;
    const Vec2 ray = v.dir + v.right * (camX * v.planeLen);
    const float denom = cross(ray, g.d);
    if (std::fabs(denom) < 1e-6f)
      continue;
    const float t = cross(a, g.d) / denom; // distance perpendiculaire a l'ecran
    if (t <= 0.01f)
      continue;
    const float sAlong = std::clamp(cross(a, ray) / denom, 0.0f, 1.0f);
    this->drawColumn(v, s, x, g, t, g.offset + sAlong * g.len, ray);
  }
}

// Une colonne d'un seg a la distance t, abscisse de texture u (avant xOffset du sidedef)
void BspRenderer::drawColumn(const View &v, Strip &s, int x, const SegInfo &g, float t, float u,
                             const Vec2 &ray) const {
  int &top = s.top[x - s.x0];
  int &bot = s.bot[x - s.x0];

  const wad::SideDef &nearSd = this->wad_.sidedefs[g.near];
  const wad::Sector &cur = this->wad_.sectors[nearSd.sectorId];
  const SectorTex &curTex = this->sectorTex_[nearSd.sectorId];
  const SideTex &sideTex = this->sideTex_[g.near];
  u += nearSd.xOffset;

  auto toY = [&](float z) {
    return fastRound(std::clamp(v.horizon - (z - v.eyeZ) * v.focal / t, -20000.0f, 20000.0f));
  };
  const int yc = toY(cur.ceilingHeight); // premiere ligne du mur
  const int yf = toY(cur.floorHeight);   // premiere ligne sous le mur

  // Plafond et sol du secteur du seg, entre la fenetre et ce mur
  this->drawPlane(v, x, top, std::min(yc, bot), curTex.ceil, curTex.skyCeil, cur.ceilingHeight, cur.lightLevel, ray);
  this->drawPlane(v, x, std::max(yf, top), bot, curTex.floor, false, cur.floorHeight, cur.lightLevel, ray);

  // Mur plein : la colonne est fermee
  if (g.far < 0) {
    const Texture *tex = sideTex.middle;
    float zTop = (g.flags & ML_DONTPEGBOTTOM) ? cur.floorHeight + (tex ? tex->h : 0) : cur.ceilingHeight;
    this->drawWall(v, x, std::max(yc, top), std::min(yf, bot), tex, t, u, zTop + nearSd.yOffset, cur.lightLevel);
    top = bot;
    --s.open;
    return;
  }

  // Portail : murs haut et bas, puis la fenetre se reduit a l'ouverture
  const int farSector = this->wad_.sidedefs[g.far].sectorId;
  const wad::Sector &nxt = this->wad_.sectors[farSector];
  const SectorTex &nxtTex = this->sectorTex_[farSector];
  const bool bothSky = curTex.skyCeil && nxtTex.skyCeil; // pas de mur entre deux ciels
  const float nxtCeil = bothSky ? cur.ceilingHeight : nxt.ceilingHeight;
  const int ync = toY(nxtCeil);
  const int ynf = toY(nxt.floorHeight);

  if (nxtCeil < cur.ceilingHeight) {
    const Texture *tex = sideTex.upper;
    float zTop = (g.flags & ML_DONTPEGTOP) ? cur.ceilingHeight : nxtCeil + (tex ? tex->h : 0);
    this->drawWall(v, x, std::max(yc, top), std::min(ync, bot), tex, t, u, zTop + nearSd.yOffset, cur.lightLevel);
  }
  if (nxt.floorHeight > cur.floorHeight) {
    const Texture *tex = sideTex.lower;
    float zTop = (g.flags & ML_DONTPEGBOTTOM) ? cur.ceilingHeight : nxt.floorHeight;
    this->drawWall(v, x, std::max(ynf, top), std::min(yf, bot), tex, t, u, zTop + nearSd.yOffset, cur.lightLevel);
  }

  top = std::max(top, std::max(yc, ync));
  bot = std::min(bot, std::min(yf, ynf));
  if (top >= bot)
    --s.open;
}

// Colonne de mur entre les lignes y0 (inclus) et y1 (exclu).
// zTop = hauteur monde du haut de la texture ; v augmente vers le bas.
void BspRenderer::drawWall(const View &v, int x, int y0, int y1, const Texture *tex, float t, float u, float zTop,
                           int light) const {
  y0 = std::max(y0, 0);
  y1 = std::min(y1, v.h);
  if (y0 >= y1)
    return;

  const int lf = lightFactor(light, t); // constant over a wall column
  const int stride = v.w;
  Color *dst = v.pixels + y0 * stride + x;

  if (!tex) {
    const Color c(shade(MISSING_TEXTURE, lf));
    for (int y = y0; y < y1; ++y, dst += stride)
      *dst = c;
    return;
  }

  // The texture column is constant, and the texture row is a linear function of the screen row
  const float step = t / v.focal;
  const float base = zTop - v.eyeZ - (v.horizon - 0.5f) * step;
  const int th = tex->h, tw = tex->w;
  const uint32_t *column = tex->px.data() + wrap(fastFloor(u), tw);
  for (int y = y0; y < y1; ++y, dst += stride)
    *dst = Color(shade(column[wrap(fastFloor(base + y * step), th) * tw], lf));
}

// Sol ou plafond (plan horizontal a la hauteur planeZ) entre y0 (inclus) et y1 (exclu).
// Pour une ligne d'ecran y, la distance perpendiculaire est d = (eyeZ - planeZ) * focal / (y - horizon),
// le point monde est pos + ray * d.
void BspRenderer::drawPlane(const View &v, int x, int y0, int y1, const Texture *tex, bool sky, float planeZ, int light,
                            const Vec2 &ray) const {
  y0 = std::max(y0, 0);
  y1 = std::min(y1, v.h);
  if (y0 >= y1)
    return;

  const int stride = v.w;
  Color *dst = v.pixels + y0 * stride + x;

  // The sky test is done once, not on every pixel
  if (sky) {
    for (int y = y0; y < y1; ++y, dst += stride)
      *dst = Color(this->skyRow_[y]);
    return;
  }

  const float height = v.eyeZ - planeZ;
  const uint32_t *texels = tex ? tex->px.data() : nullptr;
  const int tw = tex ? tex->w : 0, th = tex ? tex->h : 0;
  for (int y = y0; y < y1; ++y, dst += stride) {
    const float d = height * this->rowDist_[y];
    if (d <= 0.0f)
      continue;
    uint32_t c = MISSING_TEXTURE;
    if (texels)
      c = texels[wrap(fastFloor(v.pos.y + ray.y * d), th) * tw + wrap(fastFloor(v.pos.x + ray.x * d), tw)];
    *dst = Color(shade(c, lightFactor(light, d)));
  }
}
