#include "render/canvas.hpp"
#include "constants.hpp"
#include <algorithm>
#include <shared_mutex>
#include <stdexcept>

Canvas::Canvas(Window *window)
    : quality_(DEFAULT_QUALITY), width_(int(window->width() * quality_)),
      height_(this->width_ * window->height() / window->width()), pixels_(width_ * height_, Color(0, 0, 0, 255)),
      window_(window), renderer_(nullptr), texture_(nullptr) {
  if (TTF_Init() != 0)
    throw std::runtime_error(std::string("TTF_Init failed: ") + TTF_GetError());

  this->renderer_ = SDL_CreateRenderer(this->window_->get(), -1, SDL_RENDERER_PRESENTVSYNC);

  SDL_RenderSetLogicalSize(this->renderer_, this->width_, this->height_);
  this->texture_ =
      SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, this->width_, this->height_);

  this->window_->setEventListener(SDL_WINDOWEVENT, [this](const SDL_Event &e) {
    if (e.window.event == SDL_WINDOWEVENT_RESIZED) {
      this->width_ = int(e.window.data1 * this->quality_);
      this->height_ = this->width_ * e.window.data2 / e.window.data1;
      this->pixels_.resize(this->width_ * this->height_, Color(0, 0, 0, 255));

      SDL_DestroyTexture(this->texture_);
      this->texture_ = SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, this->width_,
                                         this->height_);

      SDL_RenderSetLogicalSize(this->renderer_, this->width_, this->height_);
    }
  });
}

Canvas::~Canvas() {
  for (auto &[size, font] : this->fonts_)
    TTF_CloseFont(font);
  this->fonts_.clear();
  if (this->texture_)
    SDL_DestroyTexture(this->texture_);
  if (this->renderer_)
    SDL_DestroyRenderer(this->renderer_);
  TTF_Quit();
}

TTF_Font *Canvas::font(int size) {
  auto it = this->fonts_.find(size);
  if (it != this->fonts_.end())
    return it->second;

  TTF_Font *f = TTF_OpenFont(FONT_PATH, size);
  if (f)
    TTF_SetFontHinting(f, TTF_HINTING_MONO); // crisp pixel-art glyphs
  this->fonts_[size] = f;                    // cache nullptr too, so a missing font does not retry every frame
  return f;
}

int Canvas::width() const { return this->width_; }
int Canvas::height() const { return this->height_; }
std::vector<Color> &Canvas::pixels() { return this->pixels_; }

void Canvas::clear(const Color &color) { std::fill(this->pixels_.begin(), this->pixels_.end(), color); }

void Canvas::put(int x, int y, const Color &color) {
  std::shared_lock lock(this->mutex_);
  if (x >= 0 && x < this->width_ && y >= 0 && y < this->height_)
    this->pixels_[y * this->width_ + x] = color;
}

void Canvas::rect(int x, int y, int w, int h, const Color &color, bool fill, int border_width) {
  if (fill) {
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        this->put(x + j, y + i, color);
      }
    }
  } else {
    for (int i = 0; i < border_width; ++i) {
      for (int j = 0; j < w; ++j) {
        this->put(x + j, y + i, color);
        this->put(x + j, y + h - 1 - i, color);
      }
      for (int j = 0; j < h; ++j) {
        this->put(x + i, y + j, color);
        this->put(x + w - 1 - i, y + j, color);
      }
    }
  }
}

void Canvas::line(int x1, int y1, int x2, int y2, const Color &color, int width) {
  // Bresenham's line algorithm
  int dx = abs(int(x2) - int(x1));
  int dy = abs(int(y2) - int(y1));
  int sx = (x1 < x2) ? 1 : -1;
  int sy = (y1 < y2) ? 1 : -1;
  int err = dx - dy;

  while (true) {
    for (int i = -width / 2; i <= width / 2; ++i) {
      for (int j = -width / 2; j <= width / 2; ++j) {
        this->put(x1 + i, y1 + j, color);
      }
    }

    if (x1 == x2 && y1 == y2)
      break;
    int e2 = err * 2;
    if (e2 > -dy) {
      err -= dy;
      x1 += sx;
    }
    if (e2 < dx) {
      err += dx;
      y1 += sy;
    }
  }
}

void Canvas::circle(int x, int y, int r, const Color &color, bool fill, int border_width) {
  int x0 = x;
  int y0 = y;
  int radius = r;

  if (fill) {
    for (int w = 0; w < radius * 2; w++) {
      for (int h = 0; h < radius * 2; h++) {
        int dx = radius - w; // horizontal offset
        int dy = radius - h; // vertical offset
        if ((dx * dx + dy * dy) <= (radius * radius)) {
          this->put(x0 + dx, y0 + dy, color);
        }
      }
    }
  } else {
    for (int i = 0; i < border_width; ++i) {
      int r_outer = radius - i;
      int r_inner = radius - i - 1;
      for (int w = -r_outer; w <= r_outer; w++) {
        for (int h = -r_outer; h <= r_outer; h++) {
          int dx = w;
          int dy = h;
          if ((dx * dx + dy * dy) <= (r_outer * r_outer) && (dx * dx + dy * dy) >= (r_inner * r_inner)) {
            this->put(x0 + dx, y0 + dy, color);
          }
        }
      }
    }
  }
}

void Canvas::ellipse(int x, int y, int rx, int ry, const Color &color, bool fill, int border_width) {
  int x0 = x;
  int y0 = y;

  if (fill) {
    for (int w = -rx; w <= rx; w++) {
      for (int h = -ry; h <= ry; h++) {
        if ((w * w) * (ry * ry) + (h * h) * (rx * rx) <= (rx * rx) * (ry * ry)) {
          this->put(x0 + w, y0 + h, color);
        }
      }
    }
  } else {
    for (int i = 0; i < border_width; ++i) {
      int rx_outer = rx - i;
      int ry_outer = ry - i;
      int rx_inner = rx - i - 1;
      int ry_inner = ry - i - 1;
      for (int w = -rx_outer; w <= rx_outer; w++) {
        for (int h = -ry_outer; h <= ry_outer; h++) {
          if ((w * w) * (ry_outer * ry_outer) + (h * h) * (rx_outer * rx_outer) <=
                  (rx_outer * rx_outer) * (ry_outer * ry_outer) &&
              (w * w) * (ry_inner * ry_inner) + (h * h) * (rx_inner * rx_inner) >=
                  (rx_inner * rx_inner) * (ry_inner * ry_inner)) {
            this->put(x0 + w, y0 + h, color);
          }
        }
      }
    }
  }
}

void Canvas::triangle(int x1, int y1, int x2, int y2, int x3, int y3, const Color &color, bool fill, int border_width) {
  if (fill) {
    // Barycentric coordinates method
    int minX = std::min({x1, x2, x3});
    int maxX = std::max({x1, x2, x3});
    int minY = std::min({y1, y2, y3});
    int maxY = std::max({y1, y2, y3});

    for (int y = minY; y <= maxY; ++y) {
      for (int x = minX; x <= maxX; ++x) {
        int w0 = (x2 - x1) * (y - y1) - (y2 - y1) * (x - x1);
        int w1 = (x3 - x2) * (y - y2) - (y3 - y2) * (x - x2);
        int w2 = (x1 - x3) * (y - y3) - (y1 - y3) * (x - x3);

        if ((w0 >= 0 && w1 >= 0 && w2 >= 0) || (w0 <= 0 && w1 <= 0 && w2 <= 0)) {
          this->put(x, y, color);
        }
      }
    }
  } else {
    this->line(x1, y1, x2, y2, color, border_width);
    this->line(x2, y2, x3, y3, color, border_width);
    this->line(x3, y3, x1, y1, color, border_width);
  }
}

void Canvas::bulk(Pixels &pixels, int x, int y, int w, int h) {
  for (int j = 0; j < h; ++j) {
    for (int i = 0; i < w; ++i) {
      this->put(x + i, y + j, pixels[j * w + i]);
    }
  }
}

void Canvas::text(const std::string &str, Color color, int x, int y, int size) {
  if (str.empty())
    return;
  TTF_Font *f = this->font(size);
  if (!f)
    return;

  SDL_Color sc{color.r(), color.g(), color.b(), 255};
  SDL_Surface *raw = TTF_RenderUTF8_Blended(f, str.c_str(), sc);
  if (!raw)
    return;
  SDL_Surface *surf = SDL_ConvertSurfaceFormat(raw, SDL_PIXELFORMAT_ARGB8888, 0);
  SDL_FreeSurface(raw);
  if (!surf)
    return;

  // Glyphs are drawn directly in canvas pixels (1 glyph pixel = 1 canvas pixel).
  const int cx = x / this->window_->width() * this->width_;
  const int cy = y / this->window_->height() * this->height_;

  for (int j = 0; j < surf->h; ++j) {
    const uint32_t *row =
        reinterpret_cast<const uint32_t *>(static_cast<const uint8_t *>(surf->pixels) + j * surf->pitch);
    const int py = cy + j;
    if (py < 0 || py >= this->height_)
      continue;
    for (int i = 0; i < surf->w; ++i) {
      const int px = cx + i;
      if (px < 0 || px >= this->width_)
        continue;
      const uint32_t a = ((row[i] >> 24) * color.a()) / 255;
      if (a == 0)
        continue;
      Color &dst = this->pixels_[py * this->width_ + px];
      const uint32_t inv = 255 - a;
      dst = Color((color.r() * a + dst.r() * inv) / 255, (color.g() * a + dst.g() * inv) / 255,
                  (color.b() * a + dst.b() * inv) / 255, 255);
    }
  }
  SDL_FreeSurface(surf);
}

void Canvas::render() {
  SDL_UpdateTexture(this->texture_, nullptr, this->pixels_.data(), this->width_ * sizeof(Color));
  SDL_RenderClear(this->renderer_);
  SDL_RenderCopy(this->renderer_, this->texture_, nullptr, nullptr);
  SDL_RenderPresent(this->renderer_);
}

void Canvas::setQuality(float quality) {
  std::lock_guard<std::shared_mutex> lock(this->mutex_);
  this->quality_ = std::clamp(quality, 0.1f, 1.0f);
  this->width_ = int(this->window_->width() * this->quality_);
  this->height_ = this->width_ * this->window_->height() / this->window_->width();
  this->pixels_.resize(this->width_ * this->height_, Color(0, 0, 0, 255));

  SDL_DestroyTexture(this->texture_);
  this->texture_ =
      SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, this->width_, this->height_);

  SDL_RenderSetLogicalSize(this->renderer_, this->width_, this->height_);
}

float Canvas::quality() const { return this->quality_; }

int Canvas::x(int x) const { return x / float(this->window_->width()) * this->width_; }
int Canvas::y(int y) const { return y / float(this->window_->height()) * this->height_; }
int Canvas::px(int x) const { return x / 100.0f * this->width_; }
int Canvas::py(int y) const { return y / 100.0f * this->height_; }

void Canvas::adjustBrightness(float factor) {
  std::lock_guard<std::shared_mutex> lock(this->mutex_);
  for (auto &pixel : this->pixels_) {
    pixel = Color(std::clamp(int(pixel.r() * factor), 0, 255), std::clamp(int(pixel.g() * factor), 0, 255),
                  std::clamp(int(pixel.b() * factor), 0, 255), pixel.a());
  }
}