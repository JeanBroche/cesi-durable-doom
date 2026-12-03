#pragma once

#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <functional>
#include <mutex>
#include <thread>
#include <vector>

// Pool de threads persistants pour repartir une boucle sur plusieurs coeurs.
class WorkerPool {
public:
  // Nombre de threads par defaut : coeurs disponibles - 1 (au moins 1)
  static unsigned defaultThreadCount();

  explicit WorkerPool(unsigned threads = defaultThreadCount());
  ~WorkerPool();
  WorkerPool(const WorkerPool &) = delete;
  WorkerPool &operator=(const WorkerPool &) = delete;

  unsigned size() const;

  // Appelle fn(begin, end, worker) sur des morceaux de `chunk` elements de [0, count),
  // repartis dynamiquement entre les threads. worker est l'index du thread (0..size()-1),
  // utile pour avoir un tampon de travail par thread. Bloque jusqu'a la fin de tout.
  void parallelFor(int count, int chunk, const std::function<void(int begin, int end, unsigned worker)> &fn);

private:
  void workerLoop(unsigned index);

  std::vector<std::thread> threads_;
  std::mutex mutex_;
  std::condition_variable workCv_;
  std::condition_variable doneCv_;
  uint64_t generation_ = 0;
  unsigned pending_ = 0;
  bool stop_ = false;

  const std::function<void(int, int, unsigned)> *job_ = nullptr;
  int count_ = 0;
  int chunk_ = 1;
  std::atomic<int> next_{0};
};
