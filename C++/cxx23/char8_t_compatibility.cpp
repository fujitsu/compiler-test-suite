/*
 * FEATURE: C++23 P2513R3 (DR) "char8_t Compatibility and Portability Fixes"
 * SPEC: P2513R3
 * PURPOSE: Verify support for initializing char and unsigned char arrays
 *          from UTF-8 string literals.
 * RUN: clang++ -std=c++23 -Wall -Wextra -Werror char8_t_compatibility.cpp
 */

#include <cstddef>
#include <cstdlib>
#include <type_traits>

// Verify that UTF-8 string literals have char8_t element type.
static_assert(
    std::is_same_v<
        std::remove_cv_t<std::remove_reference_t<decltype(u8"Hello"[0])>>,
        char8_t>);

// Verify initialization of char arrays from UTF-8 string literals.
constexpr char char_array[] = u8"Hello";

static_assert(sizeof(char_array) == 6);
static_assert(char_array[0] == 'H');
static_assert(char_array[4] == 'o');
static_assert(char_array[5] == '\0');

// Verify initialization of unsigned char arrays from UTF-8 string literals.
constexpr unsigned char uchar_array[] = u8"Hello";

static_assert(sizeof(uchar_array) == 6);
static_assert(uchar_array[0] == 'H');
static_assert(uchar_array[4] == 'o');
static_assert(uchar_array[5] == '\0');

// Verify initialization of explicitly sized arrays.
constexpr char fixed_char_array[6] = u8"Hello";
constexpr unsigned char fixed_uchar_array[6] = u8"Hello";

static_assert(sizeof(fixed_char_array) == 6);
static_assert(sizeof(fixed_uchar_array) == 6);
static_assert(fixed_char_array[5] == '\0');
static_assert(fixed_uchar_array[5] == '\0');

// Verify that UTF-8 multibyte characters are preserved as byte sequences.
constexpr char utf8_char_array[] = u8"\u00E9";
constexpr unsigned char utf8_uchar_array[] = u8"\u00E9";

static_assert(sizeof(utf8_char_array) == 3);
static_assert(sizeof(utf8_uchar_array) == 3);

static_assert(
    static_cast<unsigned char>(utf8_char_array[0]) == 0xC3);
static_assert(
    static_cast<unsigned char>(utf8_char_array[1]) == 0xA9);
static_assert(utf8_char_array[2] == '\0');

static_assert(utf8_uchar_array[0] == 0xC3);
static_assert(utf8_uchar_array[1] == 0xA9);
static_assert(utf8_uchar_array[2] == '\0');

int main()
{
    // Verify runtime initialization of char and unsigned char arrays.
    char str1[] = u8"Hello";
    unsigned char str2[] = u8"Hello";

    if (sizeof(str1) != 6 || sizeof(str2) != 6)
        return 1;

    for (std::size_t i = 0; i < sizeof(str1); ++i) {
        if (str1[i] != static_cast<char>(str2[i]))
            return 2;
    }

    return EXIT_SUCCESS;
}
