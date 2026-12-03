#include "game/game_thread.hpp"
#include <chrono>

namespace {
using Clock = std::chrono::steady_clock;
constexpr double TIC_MS = 1000.0 / 35.0;
constexpr int MAX_LAG_TICS = 5; // au dela, on abandonne le retard au lieu de le rattraper
} // namespace

GameThread::GameThread(Player &player) : player_(player), published_(player) {}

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

Player GameThread::snapshot() const {
  std::lock_guard<std::mutex> lock(this->mutex_);
  return this->published_;
}

void GameThread::run(std::stop_token stop) {
  const auto tic = std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double, std::milli>(TIC_MS));
  auto next = Clock::now();

  while (!stop.stop_requested()) {
    for (auto &step : this->steps_)
      step();
    {
      std::lock_guard<std::mutex> lock(this->mutex_);
      this->published_ = this->player_;
    }
    this->tics_.fetch_add(1);

    next += tic;
    const auto now = Clock::now();
    if (now - next > tic * MAX_LAG_TICS)
      next = now;
    std::this_thread::sleep_until(next);
  }
}
