#include "translator.h"
#include <gtest/gtest.h>

TEST(TVector, can_create_vector_with_positive_length) {
    ASSERT_NO_THROW(TVector<int> v(5));
}
TEST(TVector, cant_create_too_large_vector) {
    ASSERT_ANY_THROW(TVector<int> v(MAX_VECTOR_SIZE + 1));
}
TEST(TVector, cant_create_zero_vector) {
    ASSERT_ANY_THROW(TVector<int> v(0));
}
TEST(TVector, can_create_copied_vector) {
    TVector<int> v(10);
    ASSERT_NO_THROW(TVector<int> v1(v));
}
TEST(TVector, copied_vector_is_equal_to_source_one) {
    TVector<int> v(5);
    for (size_t i = 0; i < 5; ++i) v[i] = i;
    TVector<int> v1(v);
    EXPECT_EQ(v, v1);
}
TEST(TVector, copied_vector_has_its_own_memory) {
    TVector<int> v(5); v[0] = 42;
    TVector<int> v1(v); v1[0] = 100;
    EXPECT_EQ(42, v[0]);
    EXPECT_EQ(100, v1[0]);
}
TEST(TVector, can_get_size) {
    TVector<int> v(4);
    EXPECT_EQ(4u, v.size());
}
TEST(TVector, can_set_and_get_element) {
    TVector<int> v(4); v[0] = 7;
    EXPECT_EQ(7, v[0]);
}
TEST(TVector, throws_when_set_element_with_too_large_index) {
    TVector<int> v(4);
    ASSERT_ANY_THROW(v[10] = 1);
    ASSERT_ANY_THROW(v.at(10));
}
TEST(TVector, can_assign_vector_to_itself) {
    TVector<int> v(4); v[0] = 5;
    v = v;
    EXPECT_EQ(5, v[0]);
}
TEST(TVector, can_assign_vectors_of_different_size) {
    TVector<int> v1(2), v2(5);
    v1[0] = 1; v1[1] = 2;
    v2 = v1;
    EXPECT_EQ(2u, v2.size());
    EXPECT_EQ(1, v2[0]); EXPECT_EQ(2, v2[1]);
}
TEST(TVector, compare_equal_vectors_return_true) {
    TVector<int> a(3), b(3);
    for (int i = 0; i < 3; ++i) { a[i] = i; b[i] = i; }
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
}
TEST(TVector, vectors_with_different_size_are_not_equal) {
    TVector<int> a(3), b(4);
    EXPECT_FALSE(a == b);
}
