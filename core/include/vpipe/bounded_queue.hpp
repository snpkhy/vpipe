#pragma once

#include <condition_variable>
#include <cstddef>
#include <mutex>
#include <optional>
#include <queue>

namespace vpipe {

enum class OverflowPolicy {
    Block,       // producer waits while the queue is full
    DropOldest,  // oldest item is discarded: keeps latency low for live video
};

// Thread-safe bounded FIFO used between pipeline stages (capture -> inference -> output).
//
// Exercise: implement the methods marked TODO. The expected behaviour is pinned down in
// tests/test_bounded_queue.cpp; remove the DISABLED_ prefix there once you are done,
// and run the tests under ThreadSanitizer as well.
template <typename T>
class BoundedQueue {
public:
    explicit BoundedQueue(std::size_t capacity, OverflowPolicy policy = OverflowPolicy::DropOldest)
        : capacity_(capacity), policy_(policy) {}

    BoundedQueue(const BoundedQueue&) = delete;
    BoundedQueue& operator=(const BoundedQueue&) = delete;

    // Adds an item, following the overflow policy when full.
    // Returns false if the queue is closed.
    bool push(T item) {
        // TODO: lock, handle `closed_`, apply `policy_` when full (wait on not_full_ or drop the
        // oldest and count it in dropped_), push, notify one consumer on not_empty_.
        (void)item;
        return false;
    }

    // Waits for an item. After close(), keeps returning the remaining items,
    // then std::nullopt once the queue is empty.
    std::optional<T> pop() {
        // TODO: wait on not_empty_ until there is an item or the queue is closed.
        return std::nullopt;
    }

    // Like pop(), but never waits.
    std::optional<T> try_pop() {
        // TODO
        return std::nullopt;
    }

    // Wakes every waiting thread; later pushes fail.
    void close() {
        // TODO: set closed_ under the lock, then notify_all on both condition variables.
    }

    [[nodiscard]] std::size_t size() const {
        std::lock_guard lock(mutex_);
        return items_.size();
    }

    [[nodiscard]] std::size_t dropped() const {
        std::lock_guard lock(mutex_);
        return dropped_;
    }

    [[nodiscard]] std::size_t capacity() const noexcept { return capacity_; }
    [[nodiscard]] OverflowPolicy policy() const noexcept { return policy_; }

private:
    const std::size_t capacity_;
    const OverflowPolicy policy_;

    mutable std::mutex mutex_;
    std::condition_variable not_empty_;
    std::condition_variable not_full_;
    std::queue<T> items_;
    bool closed_ = false;
    std::size_t dropped_ = 0;
};

}  // namespace vpipe
