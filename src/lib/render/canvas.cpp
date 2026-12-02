#include "render/canvas.hpp"
#include <algorithm>

Canvas::Canvas(Window *window)
    : width_(window->width() / SIZE_SCALE), height_(window->height() / SIZE_SCALE),
      pixels_(width_ * height_, Color(0, 0, 0, 255)), window_(window), renderer_(nullptr), texture_(nullptr) {
  this->renderer_ = SDL_CreateRenderer(this->window_->get(), -1, SDL_RENDERER_PRESENTVSYNC);

  SDL_RenderSetLogicalSize(this->renderer_, this->width_, this->height_);
  this->texture_ =
      SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, this->width_, this->height_);

  this->window_->setEventListener(SDL_WINDOWEVENT, [this](const SDL_Event &e) {
    if (e.window.event == SDL_WINDOWEVENT_RESIZED) {
      this->width_ = e.window.data1 / SIZE_SCALE;
      this->height_ = e.window.data2 / SIZE_SCALE;
      this->pixels_.resize(this->width_ * this->height_, Color(0, 0, 0, 255));

      SDL_DestroyTexture(this->texture_);
      this->texture_ = SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, this->width_,
                                         this->height_);

      SDL_RenderSetLogicalSize(this->renderer_, this->width_, this->height_);
    }
  });
}

uint32_t Canvas::width() const { return this->width_; }
uint32_t Canvas::height() const { return this->height_; }
std::vector<Color> &Canvas::pixels() { return this->pixels_; }

void Canvas::clear(const Color &color) { std::fill(this->pixels_.begin(), this->pixels_.end(), color); }

void Canvas::put(uint32_t x, uint32_t y, const Color &color) {
  x = x / SIZE_SCALE;
  y = y / SIZE_SCALE;
  if (x < this->width_ && y < this->height_) {
    this->pixels_[y * this->width_ + x] = color;
  }
}

void Canvas::rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, const Color &color, bool fill, int border_width) {
  if (fill) {
    for (uint32_t i = 0; i < h; ++i) {
      for (uint32_t j = 0; j < w; ++j) {
        this->put(x + j, y + i, color);
      }
    }
  } else {
    for (int i = 0; i < border_width; ++i) {
      for (uint32_t j = 0; j < w; ++j) {
        this->put(x + j, y + i, color);
        this->put(x + j, y + h - 1 - i, color);
      }
      for (uint32_t j = 0; j < h; ++j) {
        this->put(x + i, y + j, color);
        this->put(x + w - 1 - i, y + j, color);
      }
    }
  }
}

void Canvas::line(uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2, const Color &color, int width) {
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

void Canvas::circle(uint32_t x, uint32_t y, uint32_t r, const Color &color, bool fill, int border_width) {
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

void Canvas::ellipse(uint32_t x, uint32_t y, uint32_t rx, uint32_t ry, const Color &color, bool fill,
                     int border_width) {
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

void Canvas::triangle(uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2, uint32_t x3, uint32_t y3, const Color &color,
                      bool fill, int border_width) {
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

void Canvas::render() {
  SDL_UpdateTexture(this->texture_, nullptr, this->pixels_.data(), this->width_ * sizeof(Color));
  SDL_RenderClear(this->renderer_);
  SDL_RenderCopy(this->renderer_, this->texture_, nullptr, nullptr);
  SDL_RenderPresent(this->renderer_);
}