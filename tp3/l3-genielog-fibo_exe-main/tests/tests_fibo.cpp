#include <gtest/gtest.h>

#include <fibo.h> // attention chevron car includepath!!!



TEST(FibonacciTest, BaseCases)
{
    ASSERT_EQ(fibo(0), 0u);
    ASSERT_EQ(fibo(1), 1u);
}

TEST(FibonacciTest, KnownValues)
{
    ASSERT_EQ(fibo(10), 55u);
    ASSERT_EQ(fibo(20), 6765u);
}

#ifdef FIBOEXE_RECURSIVE
TEST(FibonacciTest, RecursiveBaseCases)
{
    ASSERT_EQ(fibo_recursive(0), 0u);
    ASSERT_EQ(fibo_recursive(1), 1u);
}

TEST(FibonacciTest, RecursiveKnownValues)
{
    ASSERT_EQ(fibo_recursive(10), 55u);
    ASSERT_EQ(fibo_recursive(20), 6765u);
}
#endif
