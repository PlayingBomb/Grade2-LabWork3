// тесты для стека

#include "stack.h"
#include <gtest.h>

TEST(TStack, can_create_stack_with_positive_length) {
    ASSERT_NO_THROW(TStack<int> stack(5));
}

TEST(TStack, can_create_stack_with_zero_length) {
    ASSERT_NO_THROW(TStack<int> stack(0));

    TStack<int> stack(0);

    EXPECT_TRUE(stack.isEmpty());
    EXPECT_EQ(0, stack.getAmount());
    EXPECT_EQ(0, stack.getSize());
}

TEST(TStack, created_stack_is_empty) {
    TStack<int> stack(5);

    EXPECT_TRUE(stack.isEmpty());
    EXPECT_FALSE(stack.isFull());
    EXPECT_EQ(0, stack.getAmount());
    EXPECT_EQ(5, stack.getSize());
}

TEST(TStack, can_push_and_top_element_correctly_without_removing) {
    TStack<int> stack(5);
    stack.push(42);

    EXPECT_FALSE(stack.isEmpty());
    EXPECT_EQ(1, stack.getAmount());
    EXPECT_EQ(42, stack.top());
    EXPECT_EQ(1, stack.getAmount());
}

TEST(TStack, can_push_and_pop_elements_and_lifo_order_works) {
    TStack<int> stack(5);
    stack.push(42);
    stack.push(52);
    stack.push(62);

    EXPECT_EQ(3, stack.getAmount());
    EXPECT_EQ(62, stack.pop());
    EXPECT_EQ(52, stack.pop());
    EXPECT_EQ(42, stack.pop());
    EXPECT_TRUE(stack.isEmpty());
    EXPECT_EQ(0, stack.getAmount());
}

TEST(TStack, exception_on_top_and_pop_with_empty_stack) {
    TStack<int> stack(5);

    EXPECT_ANY_THROW(stack.top());
    EXPECT_ANY_THROW(stack.pop());
}

TEST(TStack, mem_reallocation_works) {
    TStack<int> stack(2);
    stack.push(1);
    stack.push(2);

    EXPECT_TRUE(stack.isFull());
    EXPECT_EQ(2, stack.getSize());

    ASSERT_NO_THROW(stack.push(3));
    EXPECT_LT(2, stack.getSize());
    EXPECT_EQ(3, stack.getAmount());
    EXPECT_EQ(3, stack.top());

    EXPECT_EQ(3, stack.pop());
    EXPECT_EQ(2, stack.pop());
    EXPECT_EQ(1, stack.pop());
    EXPECT_TRUE(stack.isEmpty());
}

TEST(TStack, mem_reallocation_works_with_zero_size) {
    TStack<int> stack(0);

    ASSERT_NO_THROW(stack.push(1));
    EXPECT_EQ(1, stack.getSize());

    ASSERT_NO_THROW(stack.push(2));
    EXPECT_EQ(2, stack.getAmount());
    EXPECT_LE(2, stack.getSize());

    EXPECT_EQ(2, stack.pop());
    EXPECT_EQ(1, stack.pop());
    EXPECT_TRUE(stack.isEmpty());
}

TEST(TStack, can_clear_stack_and_it_works_afterwards) {
    TStack<int> stack(5);
    stack.push(1);
    stack.push(2);
    stack.push(3);

    stack.clear();

    EXPECT_TRUE(stack.isEmpty());
    EXPECT_EQ(0, stack.getAmount());
    EXPECT_ANY_THROW(stack.top());
    EXPECT_ANY_THROW(stack.pop());

    stack.push(4);

    EXPECT_FALSE(stack.isEmpty());
    EXPECT_EQ(1, stack.getAmount());
    EXPECT_EQ(4, stack.top());
}

TEST(TStack, can_copy_stack_independently) {
    TStack<int> origin(5);
    origin.push(1);
    origin.push(2);

    TStack<int> stack(origin);

    EXPECT_EQ(origin.getAmount(), stack.getAmount());
    EXPECT_EQ(origin.getSize(), stack.getSize());
    EXPECT_EQ(2, stack.top());

    stack.pop();
    stack.push(3);

    EXPECT_EQ(3, stack.top());
    EXPECT_EQ(2, origin.top());
}

TEST(TStack, can_assign_stack_independently) {
    TStack<int> src(5);
    src.push(5);
    src.push(10);

    TStack<int> dst(3);
    dst.push(1);

    dst = src;

    EXPECT_EQ(src.getAmount(), dst.getAmount());
    EXPECT_EQ(src.getSize(), dst.getSize());
    EXPECT_EQ(10, dst.pop());
    EXPECT_EQ(5, dst.pop());
    EXPECT_TRUE(dst.isEmpty());

    EXPECT_EQ(2, src.getAmount());
    EXPECT_EQ(10, src.top());
}

TEST(TStack, self_assignment_works) {
    TStack<int> stack(5);
    stack.push(5);
    stack.push(10);

    stack = stack;

    EXPECT_FALSE(stack.isEmpty());
    EXPECT_EQ(2, stack.getAmount());
    EXPECT_EQ(10, stack.pop());
    EXPECT_EQ(5, stack.pop());
}