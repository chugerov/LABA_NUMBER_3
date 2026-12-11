#include "translator.h"
#include <gtest/gtest.h>

TEST(TTranslator, simple_addition) {
    EXPECT_EQ("a b +", TTranslator::infixToPostfix("a + b"));
}
TEST(TTranslator, simple_multiplication) {
    EXPECT_EQ("a b *", TTranslator::infixToPostfix("a * b"));
}
TEST(TTranslator, precedence_multiplication_over_addition) {
    EXPECT_EQ("a b c * +", TTranslator::infixToPostfix("a + b * c"));
}
TEST(TTranslator, parentheses_change_precedence) {
    EXPECT_EQ("a b + c *", TTranslator::infixToPostfix("(a + b) * c"));
}
TEST(TTranslator, nested_parentheses) {
    EXPECT_EQ("a b c + * d +", TTranslator::infixToPostfix("a * (b + c) + d"));
}
TEST(TTranslator, numbers_as_operands) {
    EXPECT_EQ("2 3 +", TTranslator::infixToPostfix("2 + 3"));
}
TEST(TTranslator, mixed_numbers_and_vars) {
    EXPECT_EQ("x 2 * 3 +", TTranslator::infixToPostfix("x * 2 + 3"));
}
TEST(TTranslator, power_operator) {
    EXPECT_EQ("a b ^", TTranslator::infixToPostfix("a ^ b"));
}
TEST(TTranslator, throws_on_mismatched_parentheses) {
    ASSERT_ANY_THROW(TTranslator::infixToPostfix("(a + b"));
    ASSERT_ANY_THROW(TTranslator::infixToPostfix("a + b)"));
}
TEST(TTranslator, throws_on_empty_expression) {
    ASSERT_ANY_THROW(TTranslator::infixToPostfix(""));
    ASSERT_ANY_THROW(TTranslator::infixToPostfix("   "));
}
TEST(TTranslator, throws_on_invalid_character) {
    ASSERT_ANY_THROW(TTranslator::infixToPostfix("a # b"));
}
TEST(TTranslator, isValid_returns_true) {
    EXPECT_TRUE(TTranslator::isValid("a + b * c"));
    EXPECT_TRUE(TTranslator::isValid("(a + b) / c"));
}
TEST(TTranslator, isValid_returns_false) {
    EXPECT_FALSE(TTranslator::isValid("a + (b * c"));
}
TEST(TTranslator, evaluate_simple) {
    double r = TTranslator::evaluate("2 3 +");
    EXPECT_DOUBLE_EQ(5.0, r);
}
TEST(TTranslator, evaluate_with_precedence) {
    double r = TTranslator::evaluate("2 3 4 * +"); // 2 + 3*4 = 14
    EXPECT_DOUBLE_EQ(14.0, r);
}
TEST(TTranslator, evaluate_with_variables) {
    map<char, double> vars;
    vars['a'] = 5; vars['b'] = 3;
    string post = TTranslator::infixToPostfix("a * b + 2");
    double r = TTranslator::evaluate(post, vars);
    EXPECT_DOUBLE_EQ(17.0, r);
}
TEST(TTranslator, evaluate_division) {
    EXPECT_DOUBLE_EQ(2.5, TTranslator::evaluate("5 2 /"));
}
TEST(TTranslator, evaluate_division_by_zero_throws) {
    ASSERT_ANY_THROW(TTranslator::evaluate("5 0 /"));
}
TEST(TTranslator, evaluate_undefined_variable_throws) {
    ASSERT_ANY_THROW(TTranslator::evaluate("x 1 +"));
}
TEST(TTranslator, full_cycle_infix_to_value) {
    string inf = "(2 + 3) * (4 - 1)";
    string post = TTranslator::infixToPostfix(inf);
    EXPECT_DOUBLE_EQ(15.0, TTranslator::evaluate(post));
}
