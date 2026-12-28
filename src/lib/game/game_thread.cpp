#include "game/game_thread.hpp"
#include "constants.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>

GameThread::GameThread(Player &player)
    : player_(player), published_(Snapshot{player, 0}), previous_(Snapshot{player, 0}) {}

GameThread::~GameThread() { this->stop(); }

void GameThread::addStep(std::function<void()> step) { this->steps_.push_back(std::move(step)); }

void GameThread::start() {
  if (!this->thread_.joinable())
    this->thread_ = std::jthread([this](std::stop_token st) { this->run(st); });
}

void GameThread::stop() {
  if (this->thread_.joinable()) {
    this->thread_.request_stop();
    this->thread_.join();
  }
}

Snapshot GameThread::snapshot() const {
  std::lock_guard<std::mutex> lock(this->mutex_);

  // Interpolation between two ticks
  // Because the game thread runs at a fixed tick rate, the rendering thread may read the player state in between two
  // ticks. To avoid jitter, we interpolate the player state between the previous and published snapshots based on the
  // elapsed time since the last tick.
  const double elapsed =
      std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(Clock::now() - this->published_.time)
          .count();
  const float alpha = std::clamp(float(elapsed / TIC_MS), 0.0f, 1.0f);

  Player p = this->previous_.player;
  p.setPosition(this->previous_.player.position() * (1.0f - alpha) + this->published_.player.position() * alpha);
  p.setAngle(this->previous_.player.angle() * (1.0f - alpha) + this->published_.player.angle() * alpha);
  p.setSpeed(this->previous_.player.speed() * (1.0f - alpha) + this->published_.player.speed() * alpha);
  p.setFov(std::llround(this->previous_.player.fov() * (1.0f - alpha) + this->published_.player.fov() * alpha));

  // Return the interpolated player state along with the current tick count and time
  return Snapshot{p, this->published_.tics, this->published_.time};
}

void GameThread::run(std::stop_token stop) {
  const auto tic = std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double, std::milli>(TIC_MS));
  auto next = Clock::now();

  while (!stop.stop_requested()) {
    for (auto &step : this->steps_)
      step();
    {
      std::lock_guard<std::mutex> lock(this->mutex_);
      this->previous_ = this->published_;
      this->published_ = Snapshot{this->player_, this->tics_.load(), Clock::now()};
    }
    this->tics_.fetch_add(1);

    next += tic;
    const auto now = Clock::now();
    if (now - next > tic * MAX_LAG_TICS)
      next = now;
    std::this_thread::sleep_until(next);
  }
}
