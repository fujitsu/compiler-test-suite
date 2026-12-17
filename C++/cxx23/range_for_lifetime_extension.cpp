/*
 * FEATURE: C++23: P2718R0 "Lifetime extension in range-based for loops"
 * SPEC: P2718R0
 * PURPOSE: Verify that temporaries created in a range-based for initializer remain
 *          alive until the loop ends, including temporaries used through a subobject
 *          and a function taking its argument by const reference.
 * RUN: clang++ -std=c++23 -Wall -Wextra -Werror range_for_lifetime_extension.cpp
 */

#include <cstdlib>
#include <vector>

namespace {

int destruction_count = 0;

struct Owner {
    std::vector<int> values;

    explicit Owner(std::vector<int> v) : values(static_cast<std::vector<int>&&>(v)) {}

    Owner(const Owner&) = delete;
    Owner& operator=(const Owner&) = delete;

    ~Owner() { ++destruction_count; }
};

Owner make_owner()
{
    return Owner{{1, 2, 3}};
}

const std::vector<int>& select_values(const Owner& owner)
{
    return owner.values;
}

bool test_subobject_lifetime()
{
    destruction_count = 0;
    int sum = 0;
    int iterations = 0;

    for (int value : make_owner().values) {
        if (destruction_count != 0)
            return false;
        sum += value;
        ++iterations;
    }

    return destruction_count == 1 && sum == 6 && iterations == 3;
}

bool test_reference_parameter_lifetime()
{
    destruction_count = 0;
    int sum = 0;
    int iterations = 0;

    for (int value : select_values(make_owner())) {
        if (destruction_count != 0)
            return false;
        sum += value;
        ++iterations;
    }

    return destruction_count == 1 && sum == 6 && iterations == 3;
}

bool test_break_lifetime()
{
    destruction_count = 0;
    int iterations = 0;

    for (int value : make_owner().values) {
        if (destruction_count != 0 || value != 1)
            return false;
        ++iterations;
        break;
    }

    return destruction_count == 1 && iterations == 1;
}

} // namespace

int main()
{
    if (!test_subobject_lifetime())
        return EXIT_FAILURE;
    if (!test_reference_parameter_lifetime())
        return EXIT_FAILURE;
    if (!test_break_lifetime())
        return EXIT_FAILURE;

    return EXIT_SUCCESS;
}
