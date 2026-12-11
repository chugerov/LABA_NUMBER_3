#include "translator.h"
#include <gtest/gtest.h>

TEST(TStack, can_create_stack) {
    ASSERT_NO_THROW(TStack<int> s);
    ASSERT_NO_THROW(TStack<int> s(10));
}
TEST(TStack, cant_create_zero_capacity) {
    ASSERT_ANY_THROW(TStack<int> s(0));
}
TEST(TStack, new_stack_is_empty) {
    TStack<int> s;
    EXPECT_TRUE(s.isEmpty());
    EXPECT_EQ(0u, s.size());
}
TEST(TStack, can_push_and_peek) {
    TStack<int> s;
    s.push(1); s.push(2);
    EXPECT_EQ(2, s.peek());
    EXPECT_EQ(2u, s.size());
    EXPECT_FALSE(s.isEmpty());
}
TEST(TStack, can_pop) {
    TStack<int> s;
    s.push(10); s.push(20); s.push(30);
    EXPECT_EQ(30, s.pop());
    EXPECT_EQ(20, s.pop());
    EXPECT_EQ(10, s.pop());
    EXPECT_TRUE(s.isEmpty());
}
TEST(TStack, pop_on_empty_throws) {
    TStack<int> s;
    ASSERT_ANY_THROW(s.pop());
    ASSERT_ANY_THROW(s.peek());
}
TEST(TStack, push_on_full_throws) {
    TStack<int> s(2);
    s.push(1); s.push(2);
    EXPECT_TRUE(s.isFull());
    ASSERT_ANY_THROW(s.push(3));
}
TEST(TStack, can_copy_stack) {
    TStack<int> s(5);
    s.push(1); s.push(2);
    TStack<int> s2(s);
    EXPECT_EQ(s, s2);
    s2.push(3);
    EXPECT_NE(s, s2);
}
TEST(TStack, can_assign_stack) {
    TStack<int> s1(5), s2(10);
    s1.push(1); s1.push(2);
    s2 = s1;
    EXPECT_EQ(s1, s2);
}
TEST(TStack, can_clear) {
    TStack<int> s;
    s.push(1); s.push(2);
    s.clear();
    EXPECT_TRUE(s.isEmpty());
    EXPECT_EQ(0u, s.size());
}
TEST(TStack, lifo_order) {
    TStack<int> s;
    for (int i = 0; i < 5; ++i) s.push(i);
    for (int i = 4; i >= 0; --i) EXPECT_EQ(i, s.pop());
}
