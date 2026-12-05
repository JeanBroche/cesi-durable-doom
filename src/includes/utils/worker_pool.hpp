#pragma once

#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <functional>
#include <mutex>
#include <thread>
#include <vector>

// Pool of persistent threads for distributing a loop across multiple cores.
class WorkerPool {
public:
  // Default thread count: available cores - 1 (at least 1).
  static unsigned defaultThreadCount();

  explicit WorkerPool(unsigned threads = defaultThreadCount());
  ~WorkerPool();
  WorkerPool(const WorkerPool &) = delete;
  WorkerPool &operator=(const WorkerPool &) = delete;

  unsigned size() const;

  // Calls fn(begin, end, worker) on chunks of `chunk` elements in [0, count),
  // dynamically distributed across the threads. worker is the thread index (0..size()-1),
  // useful for maintaining a work buffer per thread. Blocks until all work is complete.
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
