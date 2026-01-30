#include "test/test.h"
#include "int_generator/int_generator.h"
#include <cppcoro/generator.hpp> // from https://github.com/lewissbaker/cppcoro
#include <iostream>
#include <vector>

namespace // anonymous
{

int recursive_fibonacci(int n)
{
    if (n <= 1) return n;
    else
    {
        int n_2 = recursive_fibonacci(n - 2);
        int n_1 = recursive_fibonacci(n - 1);
        return n_1 + n_2;
    }
}

bool recursive_fibonacci_max(int n, int const max, int& f)
{
    if (n <= 1)
    {
        f = n;
        return f <= max;
    }
    else
    {
        int n_2 = recursive_fibonacci(n - 2);
        int n_1 = recursive_fibonacci(n - 1);
        f = n_1 + n_2;
        return n_2 < max - n_1;
    }
}

std::vector<int> make_reference()
{
    std::vector<int> ret;
    for (int f, n = 0; recursive_fibonacci_max(n, 10'000, f); ++n)
    {
        ret.push_back(f);
    }
    return ret;
}

int_generator::int_generator_t fibonacci_my_int_generator(int max)
{
    int n_2 = 0;
    if (max < n_2) co_return;
    co_yield n_2;
    int n_1 = 1;
    if (max < n_1) co_return;
    co_yield n_1;
    while (true)
    {
        if (max - n_1 < n_2) co_return;
        int n_0 = n_2 + n_1;
        co_yield n_0;
        n_2 = n_1;
        n_1 = n_0;
    }
}

void test_my_int_generator(TEST_FUNCTION_ARGUEMENTS, std::vector<int> const& ref)
{
    TEST_OS << "- " << __func__ << "()" << std::endl;
    GIVEN << "a fibonacci generator using int_generator_t" << PERIOD;
    THEN << "the generated numbers up to 10'000 are identical to the reference sequence" << PERIOD;
    int i = 0;
    for (auto f : fibonacci_my_int_generator(10'000))
    {
        ASSERT_COMP(i, < , static_cast<int>(ref.size()));
        EXPECT_COMP(ref[i], == , f);
        ++i;
    }
    AND << "length of the generated sequence is identical to the length of the reference sequence" << PERIOD;
    EXPECT_COMP(i, == , static_cast<int>(ref.size()));
}

cppcoro::generator<int> fibonacci_generator_cppcoro(int max)
{
    int n_2 = 0;
    if (max < n_2) co_return;
    co_yield n_2;
    int n_1 = 1;
    if (max < n_1) co_return;
    co_yield n_1;
    while (true)
    {
        if (max - n_1 < n_2) co_return;
        int n_0 = n_2 + n_1;
        co_yield n_0;
        n_2 = n_1;
        n_1 = n_0;
    }
}

void test_generator_cppcoro(TEST_FUNCTION_ARGUEMENTS, std::vector<int> const& ref)
{
    TEST_OS << "- " << __func__ << "()" << std::endl;
    GIVEN << "a fibonacci generator using cppcoro::generator<int>" << PERIOD;
    THEN << "the generated numbers up to 10'000 are identical to the reference sequence" << PERIOD;
    int i = 0;
    for (auto f : fibonacci_generator_cppcoro(10'000))
    {
        ASSERT_COMP(i, < , static_cast<int>(ref.size()));
        EXPECT_COMP(ref[i], == , f);
        ++i;
    }
    AND << "length of the generated sequence is identical to the length of the reference sequence" << PERIOD;
    EXPECT_COMP(i, == , static_cast<int>(ref.size()));
}

} // namespace anonymous

DLSO_EXPORT void test_int_generator(TEST_FUNCTION_ARGUEMENTS)
{
    TEST_OS << "begin " << __func__ << std::endl;
    std::vector<int> ref = make_reference();
    test_my_int_generator(TEST_PASS_ARGUEMENTS, ref);
    test_generator_cppcoro(TEST_PASS_ARGUEMENTS, ref);
    TEST_OS << "end   " << __func__ << std::endl;
}
