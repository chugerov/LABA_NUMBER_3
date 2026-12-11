#include "translator.h"
#include <gtest/gtest.h>

TEST(TQueue, can_create_queue) {
    ASSERT_NO_THROW(TQueue<int> q);
    ASSERT_NO_THROW(TQueue<int> q(10));
}
TEST(TQueue, cant_create_zero_capacity) {
    ASSERT_ANY_THROW(TQueue<int> q(0));
}
TEST(TQueue, new_queue_is_empty) {
    TQueue<int> q;
    EXPECT_TRUE(q.isEmpty());
    EXPECT_EQ(0u, q.size());
}
TEST(TQueue, can_enqueue_and_peek) {
    TQueue<int> q;
    q.enqueue(1); q.enqueue(2); q.enqueue(3);
    EXPECT_EQ(1, q.peek());
    EXPECT_EQ(3u, q.size());
}
TEST(TQueue, fifo_order) {
    TQueue<int> q;
    for (int i = 0; i < 5; ++i) q.enqueue(i);
    for (int i = 0; i < 5; ++i) EXPECT_EQ(i, q.dequeue());
    EXPECT_TRUE(q.isEmpty());
}
TEST(TQueue, dequeue_on_empty_throws) {
    TQueue<int> q;
    ASSERT_ANY_THROW(q.dequeue());
    ASSERT_ANY_THROW(q.peek());
}
TEST(TQueue, enqueue_on_full_throws) {
    TQueue<int> q(3);
    q.enqueue(1); q.enqueue(2); q.enqueue(3);
    EXPECT_TRUE(q.isFull());
    ASSERT_ANY_THROW(q.enqueue(4));
}
TEST(TQueue, mixed_operations) {
    TQueue<int> q(5);
    q.enqueue(1); q.enqueue(2);
    EXPECT_EQ(1, q.dequeue());
    q.enqueue(3);
    EXPECT_EQ(2, q.dequeue());
    EXPECT_EQ(3, q.dequeue());
    EXPECT_TRUE(q.isEmpty());
}
TEST(TQueue, can_copy_queue) {
    TQueue<int> q(5);
    q.enqueue(10); q.enqueue(20);
    TQueue<int> q2(q);
    EXPECT_EQ(q, q2);
    EXPECT_EQ(10, q2.dequeue());
    EXPECT_EQ(10, q.peek()); // оригинал не изменился
}
TEST(TQueue, can_assign_queue) {
    TQueue<int> q1(5), q2(10);
    q1.enqueue(1); q1.enqueue(2);
    q2 = q1;
    EXPECT_EQ(q1, q2);
}
TEST(TQueue, can_clear) {
    TQueue<int> q;
    q.enqueue(1); q.enqueue(2);
    q.clear();
    EXPECT_TRUE(q.isEmpty());
    EXPECT_EQ(0u, q.size());
}
