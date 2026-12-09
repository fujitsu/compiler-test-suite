/*
 * FEATURE: C++23 P2647R1 "Permitting static constexpr variables in constexpr functions"
 * SPEC: P2647R1
 * PURPOSE: Verify that static constexpr variables and arrays can be used
 *          during constant evaluation of constexpr functions.
 * RUN: clang++ -std=c++23 -Wall -Wextra -Werror static_constexpr_in_constexpr.cpp
 */

#include <cassert>
#include <cstdlib>

#if !defined(__cpp_constexpr) || __cpp_constexpr < 202211L
#error "P2647R1 requires __cpp_constexpr >= 202211L"
#endif

constexpr int get_constant()
{
    static constexpr int value = 42;
    return value;
}

constexpr char hex_digit(unsigned int n)
{
    static constexpr char digits[] = "0123456789abcdef";
    return digits[n];
}

constexpr int lookup(unsigned int n)
{
    static constexpr int values[] = {2, 3, 5, 7, 11};
    return values[n];
}

constexpr int conditional_value(bool use_static)
{
    if (use_static) {
        static constexpr int value = 17;
        return value;
    }
    return 23;
}

static_assert(get_constant() == 42);
static_assert(hex_digit(0) == '0');
static_assert(hex_digit(10) == 'a');
static_assert(hex_digit(15) == 'f');
static_assert(lookup(0) == 2);
static_assert(lookup(4) == 11);
static_assert(conditional_value(true) == 17);
static_assert(conditional_value(false) == 23);

int main()
{
    assert(get_constant() == 42);
    assert(hex_digit(10) == 'a');
    assert(hex_digit(15) == 'f');
    assert(lookup(2) == 5);
    assert(conditional_value(true) == 17);
    assert(conditional_value(false) == 23);
    return EXIT_SUCCESS;
}
