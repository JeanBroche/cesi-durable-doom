#include "utils/worker_pool.hpp"
#include <algorithm>

unsigned WorkerPool::defaultThreadCount() {
  unsigned hw = std::thread::hardware_concurrency();
  return hw > 1 ? hw - 1 : 1;
}

WorkerPool::WorkerPool(unsigned threads) {
  threads = std::max(1u, threads);
  for (unsigned i = 0; i < threads; ++i)
    this->threads_.emplace_back([this, i] { this->workerLoop(i); });
}

WorkerPool::~WorkerPool() {
  {
    std::lock_guard<std::mutex> lock(this->mutex_);
    this->stop_ = true;
  }
  this->workCv_.notify_all();
  for (std::thread &t : this->threads_)
    t.join();
}

unsigned WorkerPool::size() const { return unsigned(this->threads_.size()); }

void WorkerPool::parallelFor(int count, int chunk, const std::function<void(int, int, unsigned)> &fn) {
  if (count <= 0)
    return;
  std::unique_lock<std::mutex> lock(this->mutex_);
  this->job_ = &fn;
  this->count_ = count;
  this->chunk_ = std::max(1, chunk);
  this->next_.store(0);
  this->pending_ = unsigned(this->threads_.size());
  ++this->generation_;
  lock.unlock();
  this->workCv_.notify_all();

  lock.lock();
  this->doneCv_.wait(lock, [this] { return this->pending_ == 0; });
  this->job_ = nullptr;
}

void WorkerPool::workerLoop(unsigned index) {
  uint64_t seen = 0;
  while (true) {
    std::unique_lock<std::mutex> lock(this->mutex_);
    this->workCv_.wait(lock, [&] { return this->stop_ || this->generation_ != seen; });
    if (this->stop_)
      return;
    seen = this->generation_;
    const auto *job = this->job_;
    const int count = this->count_;
    const int chunk = this->chunk_;
    lock.unlock();

    while (true) {
      int begin = this->next_.fetch_add(chunk);
      if (begin >= count)
        break;
      (*job)(begin, std::min(begin + chunk, count), index);
    }

    lock.lock();
    if (--this->pending_ == 0)
      this->doneCv_.notify_one();
  }
}
