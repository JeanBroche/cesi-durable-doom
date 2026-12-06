#pragma once

#include "game/player.hpp"
#include <atomic>
#include <cstdint>
#include <functional>
#include <mutex>
#include <thread>
#include <vector>

using Clock = std::chrono::steady_clock;

struct Snapshot {
  Player player;
  uint64_t tics;
  Clock::time_point time;
};

// Boucle de jeu dans son propre thread, a 35 tics par seconde.
// A chaque tic, les etapes ajoutees avec addStep sont appelees dans l'ordre, puis une copie du
// joueur est publiee. Le thread de rendu lit cette copie avec snapshot() : il ne touche jamais
// au Player que modifient les etapes.
class GameThread {
public:
  explicit GameThread(Player &player);
  ~GameThread();
  GameThread(const GameThread &) = delete;
  GameThread &operator=(const GameThread &) = delete;

  // A appeler avant start()
  void addStep(std::function<void()> step);

  void start();
  void stop();

  Snapshot snapshot() const;
  uint64_t tics() const { return this->tics_.load(); }

private:
  void run(std::stop_token stop);

  Player &player_;
  std::vector<std::function<void()>> steps_;
  std::jthread thread_;

  mutable std::mutex mutex_;
  Snapshot previous_;
  Snapshot published_;
  std::atomic<uint64_t> tics_{0};
};
