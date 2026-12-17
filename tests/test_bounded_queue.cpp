// Specification for vpipe::BoundedQueue.
// Remove the DISABLED_ prefixes once the queue is implemented (core/include/vpipe/bounded_queue.hpp).

#include <gtest/gtest.h>

#include <atomic>
#include <chrono>
#include <thread>
#include <vector>

#include "vpipe/bounded_queue.hpp"

using vpipe::BoundedQueue;
using vpipe::OverflowPolicy;

TEST(BoundedQueue, DISABLED_KeepsFifoOrder) {
    BoundedQueue<int> queue(4);
    for (int i = 0; i < 3; ++i) ASSERT_TRUE(queue.push(i));
    for (int i = 0; i < 3; ++i) {
        const auto value = queue.try_pop();
        ASSERT_TRUE(value.has_value());
        EXPECT_EQ(*value, i);
    }
    EXPECT_FALSE(queue.try_pop().has_value());
}

TEST(BoundedQueue, DISABLED_DropsOldestWhenFull) {
    BoundedQueue<int> queue(2, OverflowPolicy::DropOldest);
    EXPECT_TRUE(queue.push(1));
    EXPECT_TRUE(queue.push(2));
    EXPECT_TRUE(queue.push(3));
    EXPECT_EQ(queue.size(), 2u);
    EXPECT_EQ(queue.dropped(), 1u);
    EXPECT_EQ(queue.try_pop().value_or(-1), 2);
    EXPECT_EQ(queue.try_pop().value_or(-1), 3);
}

TEST(BoundedQueue, DISABLED_CloseWakesWaitingConsumer) {
    BoundedQueue<int> queue(2);
    std::thread consumer([&] { EXPECT_FALSE(queue.pop().has_value()); });
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    queue.close();
    consumer.join();
    EXPECT_FALSE(queue.push(1));
}

TEST(BoundedQueue, DISABLED_DrainsRemainingItemsAfterClose) {
    BoundedQueue<int> queue(4);
    queue.push(1);
    queue.push(2);
    queue.close();
    EXPECT_EQ(queue.pop().value_or(-1), 1);
    EXPECT_EQ(queue.pop().value_or(-1), 2);
    EXPECT_FALSE(queue.pop().has_value());
}

TEST(BoundedQueue, DISABLED_ManyProducersManyConsumers) {
    constexpr int kProducers = 4;
    constexpr int kConsumers = 4;
    constexpr int kItems = 10'000;

    BoundedQueue<int> queue(64, OverflowPolicy::Block);
    std::atomic<long long> sum{0};
    std::atomic<int> received{0};

    std::vector<std::thread> consumers;
    for (int c = 0; c < kConsumers; ++c) {
        consumers.emplace_back([&] {
            while (const auto value = queue.pop()) {
                sum += *value;
                ++received;
            }
        });
    }

    std::vector<std::thread> producers;
    for (int p = 0; p < kProducers; ++p) {
        producers.emplace_back([&] {
            for (int i = 1; i <= kItems; ++i) queue.push(i);
        });
    }

    for (auto& t : producers) t.join();
    queue.close();
    for (auto& t : consumers) t.join();

    EXPECT_EQ(received.load(), kProducers * kItems);
    EXPECT_EQ(sum.load(), static_cast<long long>(kProducers) * kItems * (kItems + 1) / 2);
    EXPECT_EQ(queue.dropped(), 0u);
}
