/*
 * FEATURE: C++23 P1774R8 "Portable assumptions"
 * SPEC: P1774R8
 * PURPOSE: Verify C++23 portable assumptions using the [[assume]] attribute.
 * RUN: clang++ -std=c++23 -Wall -Wextra -Werror portable_assumptions.cpp
 */

#include <cstdlib>

// Express that value is non-negative so that the compiler may use this
// condition as an optimization assumption.
int divide_by_32(int value)
{
  [[assume(value >= 0)]];
  return value / 32;
}

int main()
{
  // Use only values that satisfy the assumption. Reaching the assumption
  // with a negative value would result in undefined behavior.
  if (divide_by_32(64) != 2)
    return EXIT_FAILURE;

  if (divide_by_32(96) != 3)
    return EXIT_FAILURE;

  return EXIT_SUCCESS;
}
