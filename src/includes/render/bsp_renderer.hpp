#pragma once

#include "game/player.hpp"
#include "render/canvas.hpp"
#include "render/texture_store.hpp"
#include "utils/vec2.hpp"
#include "utils/worker_pool.hpp"
#include "wad/wad_data.hpp"
#include <cstdint>
#include <vector>

// Rendu pseudo 3D d'une map WAD en parcourant l'arbre BSP, comme le Doom original.
//
// Le BSP donne directement l'ordre des murs du plus proche au plus lointain : on descend dans
// l'arbre en visitant d'abord le cote ou se trouve le joueur. Chaque seg (morceau de linedef)
// tourne vers le joueur est projete a l'ecran, puis dessine colonne par colonne :
//  - mur a un seul cote : mur plein, la colonne est fermee
//  - mur a deux cotes   : murs haut / bas (marches, linteaux), la fenetre visible [top, bot) de la
//    colonne se reduit et les segs suivants ne dessinent que dans cette fenetre
// Une fois toutes les colonnes fermees, le parcours s'arrete. Aucun test rayon / linedef.
//
// Multithread : l'ecran est coupe en bandes de colonnes, chaque thread parcourt le BSP pour sa
// bande (les noeuds hors de la bande sont elimines tout de suite).
//
// Repere : meme convention que Raycaster, le WAD est utilise avec y inverse (y' = -y).
class BspRenderer {
public:
  // threads : nombre de threads de rendu (par defaut : coeurs disponibles - 1)
  BspRenderer(const wad::WadData &wad, TextureStore &textures, unsigned threads = WorkerPool::defaultThreadCount());

  unsigned threads() const { return this->pool_.size(); }

  // Dessine la vue du joueur dans pixels (width * height, ligne par ligne)
  void render(Canvas &canvas, const Player &player);

  // Index du secteur contenant p (repere Player), -1 si introuvable
  int sectorAt(const Vec2 &p) const;

private:
  struct SegInfo {
    Vec2 p;      // sommet de depart (repere y inverse)
    Vec2 d;      // depart -> arrivee
    Vec2 normal; // normale unitaire du cote visible (droite du seg)
    float len;
    float offset; // distance le long de la linedef jusqu'au depart du seg
    int near;     // sidedef du cote visible
    int far;      // sidedef de l'autre cote, -1 pour un mur plein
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
    Vec2 pos;    // repere Player
    Vec2 posWad; // repere WAD (y vers le haut), pour descendre dans le BSP
    Vec2 dir;
    Vec2 right;
    float planeLen;
    float eyeZ;
    float focal;
    float horizon;
  };
  // Bande de colonnes [x0, x1) traitee par un thread
  struct Strip {
    int x0, x1;
    int *top; // fenetre visible de chaque colonne : lignes [top, bot)
    int *bot;
    int open; // colonnes pas encore fermees
    float tanL, tanR;
  };

  void renderStrip(const View &v, int x0, int x1, unsigned worker);
  void visitNode(const View &v, Strip &s, uint16_t id) const;
  bool boxVisible(const View &v, const Strip &s, const wad::BBox &box) const;
  void drawSubsector(const View &v, Strip &s, size_t index) const;
  void drawSeg(const View &v, Strip &s, const SegInfo &g) const;
  void drawColumn(const View &v, Strip &s, int x, const SegInfo &g, float t, float u) const;
  void drawWall(const View &v, int x, int y0, int y1, const Texture *tex, float t, float u, float zTop,
                int light) const;
  void drawPlane(const View &v, int x, int y0, int y1, const Texture *tex, bool sky, float planeZ, int light,
                 const Vec2 &ray) const;

  const wad::WadData &wad_;
  std::vector<SegInfo> segs_;
  std::vector<SideTex> sideTex_;
  std::vector<SectorTex> sectorTex_;
  WorkerPool pool_;
  std::vector<std::vector<int>> topPerWorker_; // tampons de fenetre, un par thread
  std::vector<std::vector<int>> botPerWorker_;
};
