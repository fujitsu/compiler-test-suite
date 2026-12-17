/*
 * FEATURE: C++23 P2736R2 Referencing The Unicode Standard
 * SPEC: P2736R2
 * PURPOSE: Verify Unicode character representations using
 *          UTF-8, UTF-16, UTF-32, and universal character names.
 * RUN: clang++ -std=c++23 -Wall -Wextra -Werror unicode_standard_reference.cpp
 */

#include <cstdlib>
#include <string_view>

int main()
{
    // Check Unicode scalar values using universal character names.
    constexpr char32_t latin = U'\u00E9';
    constexpr char32_t hiragana = U'\u3042';
    constexpr char32_t emoji = U'\U0001F600';

    if (latin != 0x00E9 ||
        hiragana != 0x3042 ||
        emoji != 0x1F600) {
        return EXIT_FAILURE;
    }

    // Check UTF-8 encoding.
    constexpr std::u8string_view utf8 = u8"\u00E9\u3042\U0001F600";

    if (utf8.size() != 9 ||
        utf8[0] != char8_t{0xC3} ||
        utf8[1] != char8_t{0xA9} ||
        utf8[2] != char8_t{0xE3} ||
        utf8[3] != char8_t{0x81} ||
        utf8[4] != char8_t{0x82} ||
        utf8[5] != char8_t{0xF0} ||
        utf8[6] != char8_t{0x9F} ||
        utf8[7] != char8_t{0x98} ||
        utf8[8] != char8_t{0x80}) {
        return EXIT_FAILURE;
    }

    // Check UTF-16 encoding and surrogate pairs.
    constexpr std::u16string_view utf16 = u"\u00E9\u3042\U0001F600";

    if (utf16.size() != 4 ||
        utf16[0] != 0x00E9 ||
        utf16[1] != 0x3042 ||
        utf16[2] != 0xD83D ||
        utf16[3] != 0xDE00) {
        return EXIT_FAILURE;
    }

    // Check UTF-32 encoding.
    constexpr std::u32string_view utf32 = U"\u00E9\u3042\U0001F600";

    if (utf32.size() != 3 ||
        utf32[0] != 0x00E9 ||
        utf32[1] != 0x3042 ||
        utf32[2] != 0x1F600) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
