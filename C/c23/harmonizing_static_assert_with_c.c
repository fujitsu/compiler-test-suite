/*
 * FEATURE: Harmonizing static_assert with C++
 * SPEC:    C23 N2265
 * PURPOSE: Verify that static assertions without diagnostic messages
 *          are accepted, that message-bearing forms remain valid, and
 *          that assertions work in permitted declaration contexts.
 * RUN:     clang -std=c23 -Wall -Wextra -Werror harmonizing_static_assert_with_c.c -o harmonizing_static_assert_with_c
 */

#include <stdlib.h>

/* File scope: the message is optional (N2265). */
_Static_assert(1);
_Static_assert(2 + 3 == 5);
_Static_assert(sizeof(char) == 1);

/* The pre-existing message-bearing form remains valid. */
_Static_assert(1, "file-scope assertion");

/* C23 keyword spelling, tested as an additional compatibility check. */
static_assert(1);
static_assert(3 > 2, "keyword assertion");

struct example_struct {
    int value;
    _Static_assert(sizeof(int) >= 2);
    static_assert(1, "struct assertion");
};

union example_union {
    int value;
    unsigned int other;
    _Static_assert(sizeof(unsigned int) >= 2);
    static_assert(1);
};

static int check_block_scope(void)
{
    _Static_assert(1);
    _Static_assert(10 / 2 == 5, "block assertion");
    static_assert(sizeof(char) == 1);
    return 1;
}

int main(void)
{
    struct example_struct s = { 1 };
    union example_union u = { .value = 2 };

    if (!check_block_scope() || s.value != 1 || u.value != 2) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
