//===-- consteval_propagation.cpp -----------------------------------------===//
//
// C++23 P2564R3 (DR): consteval needs to propagate up
//
// Feature:
//   Propagation of immediate function requirements from consteval calls
//   to enclosing constexpr function template specializations and lambdas.
//
// Purpose:
//   Verify that:
//   1. A consteval function can be evaluated at compile time.
//   2. A constexpr function template specialization is promoted to an
//      immediate function when it contains a non-constant consteval call.
//   3. A constexpr function template specialization is not promoted when
//      the consteval call is already a constant expression.
//   4. A lambda can be promoted to an immediate function.
//   5. A promoted immediate function can be used in constant expressions.
//
// Run:
//   clang++ -std=c++23 -Wall -Wextra -Werror consteval_propagation.cpp
//
//===----------------------------------------------------------------------===//

#include <algorithm>

// Test 1: Basic consteval function evaluation.

consteval int twice(int x)
{
    return x * 2;
}

static_assert(twice(5) == 10);
static_assert(twice(10) == 20);

// Test 2: Propagation to a constexpr function template specialization.

template <typename T>
constexpr int calculate(T x)
{
    return twice(x);
}

static_assert(calculate(5) == 10);
static_assert(calculate(10) == 20);

// Test 3: No propagation when the consteval call is a constant expression.

template <typename T>
constexpr int calculate_with_constant(T x)
{
    return x + twice(10);
}

static_assert(calculate_with_constant(5) == 25);

// Test 4: Propagation to a lambda.

constexpr auto lambda = [](int x)
{
    return twice(x);
};

static_assert(lambda(5) == 10);
static_assert(lambda(10) == 20);

// Test 5: Propagation through a standard library algorithm.

consteval bool is_even(int x)
{
    return x % 2 == 0;
}

constexpr int odd_values[] = {1, 3, 5, 7, 9};

static_assert(
    std::ranges::none_of(
        odd_values,
        [](int x)
        {
            return is_even(x);
        }
    )
);

int main()
{
    // Verify that a non-promoted constexpr function can run at runtime.
    int value = 5;
    int result = calculate_with_constant(value);

    if (result != 25)
        return 1;

    return 0;
}
