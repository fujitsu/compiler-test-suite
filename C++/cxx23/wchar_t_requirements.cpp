/*
 * FEATURE: C++23 P2460R2 (DR) "Relax requirements on wchar_t to match existing practices"
 * SPEC: P2460R2
 * PURPOSE: Verify that wide string literals can represent characters
 *          outside the Basic Multilingual Plane without requiring
 *          wchar_t to represent every character in a single code unit.
 * RUN: clang++ -std=c++23 -Wall -Wextra -Werror wchar_t_requirements.cpp
 */

#include <cassert>
#include <climits>
#include <cstddef>
#include <cstdlib>
#include <type_traits>

int main()
{
    // wchar_t is a distinct integral type.
    static_assert(std::is_integral_v<wchar_t>);
    static_assert(!std::is_same_v<wchar_t, char>);
    static_assert(!std::is_same_v<wchar_t, char16_t>);
    static_assert(!std::is_same_v<wchar_t, char32_t>);

    // wchar_t is at least 16 bits wide in the supported environments.
    static_assert(sizeof(wchar_t) * CHAR_BIT >= 16);

    // A character outside the Basic Multilingual Plane (U+1F600).
    constexpr wchar_t wide_string[] = L"\U0001F600";

    constexpr std::size_t length =
        sizeof(wide_string) / sizeof(wide_string[0]) - 1;

    // Verify that the wide string contains at least one code unit.
    static_assert(length >= 1);

    // Verify null termination.
    assert(wide_string[length] == L'\0');

    return EXIT_SUCCESS;
}
