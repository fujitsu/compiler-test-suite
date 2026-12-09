/*
 * FEATURE: C++23 P2589R1 "static operator[]"
 * SPEC: P2589R1
 * PURPOSE: Verify that operator[] can be declared static and invoked using
 *          subscript syntax, including value and reference return types.
 * RUN: clang++ -std=c++23 -Wall -Wextra -Werror static_subscript_operator.cpp
 */

#include <cassert>
#include <type_traits>
#include <cstdlib>

struct StaticSubscript {
    static int operator[](int index) {
        return index * 2;
    }
};

struct StaticStorage {
    static inline int values[3] = {10, 20, 30};

    static int& operator[](int index) {
        return values[index];
    }
};

static_assert(std::is_same_v<decltype(&StaticSubscript::operator[]), int (*)(int)>);
static_assert(std::is_same_v<decltype(&StaticStorage::operator[]), int& (*)(int)>);

int main() {
    [[maybe_unused]] StaticSubscript a;
    [[maybe_unused]] StaticSubscript b;

    assert(a[0] == 0);
    assert(a[3] == 6);
    assert(b[5] == 10);

    [[maybe_unused]] StaticStorage first;
    [[maybe_unused]] StaticStorage second;

    assert(first[0] == 10);
    assert(first[1] == 20);
    assert(first[2] == 30);

    first[1] = 99;
    assert(second[1] == 99);

    second[1] = 20;
    assert(first[1] == 20);

    return EXIT_SUCCESS;
}
