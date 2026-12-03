/*
 * FEATURE: C++23 P2295R6 "Support for UTF-8 as a portable source file encoding"
 * SPEC: P2295R6
 * PURPOSE: Verify support for UTF-8 as a portable source file encoding.
 * RUN: clang++ -std=c++23 -Wall -Wextra -Werror utf8_source_encoding.cpp
 */

#include <cstdlib>

int main()
{
    // These identifiers contain characters encoded directly in UTF-8.
    int 日本語 = 1;
    int café = 2;

    return 日本語 + café == 3 ? EXIT_SUCCESS : EXIT_FAILURE;
}
