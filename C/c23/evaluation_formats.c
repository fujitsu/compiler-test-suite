/*
 * FEATURE: C23 Evaluation formats
 * SPEC: C23 N2186
 * PURPOSE: Verify floating expression types, arithmetic conversions,
 *          assignment and cast rounding, and evaluation precision
 *          without assuming implementation-specific excess precision.
 * RUN: clang -std=c23 -Wall -Wextra -Werror evaluation_formats.c -lm -o evaluation_formats && ./evaluation_formats
 */

#include <fenv.h>
#include <float.h>
#include <stdlib.h>

_Static_assert(_Generic(1.0f + 0.5f, float: 1, default: 0),
               "float expression must have type float");
_Static_assert(_Generic(1.0 + 0.5, double: 1, default: 0),
               "double expression must have type double");
_Static_assert(_Generic(1.0f + 0.5, double: 1, default: 0),
               "usual arithmetic conversions must produce double");
_Static_assert(_Generic((float)(1.0 + 0.5), float: 1, default: 0),
               "cast expression must have type float");

static float return_float(void)
{
    return 1.5f;
}

static double return_double(void)
{
    return 1.5;
}

int main(void)
{
    volatile float a = 1.0f;
    volatile float b = 0.5f;
    volatile double d = 0.5;
    float assigned;
    float casted;
    double mixed;

    if (a + b != 1.5f)
        return EXIT_FAILURE;

    mixed = a + d;
    if (mixed != 1.5)
        return EXIT_FAILURE;

    assigned = a + b;
    casted = (float)(a + d);
    if (assigned != 1.5f || casted != 1.5f)
        return EXIT_FAILURE;

    if (return_float() != 1.5f || return_double() != 1.5)
        return EXIT_FAILURE;

    /* The rounding mode is queried from the floating-point environment,
       not inferred from FLT_ROUNDS, which may be inconsistent on a target. */
#if defined(FE_TONEAREST)
    if (fegetround() == FE_TONEAREST) {
#if FLT_RADIX == 2 && DBL_MANT_DIG > FLT_MANT_DIG + 2
        volatile double wide = 1.0 + (double)FLT_EPSILON / 4.0;
        float rounded_assignment = wide;
        float rounded_cast = (float)wide;

        if (!(wide > 1.0 && wide < 1.0 + (double)FLT_EPSILON))
            return EXIT_FAILURE;
        if (rounded_assignment != 1.0f || rounded_cast != 1.0f)
            return EXIT_FAILURE;
#endif

        /* At FLT_EVAL_METHOD == 0, the addition must round in float
           precision before the subtraction is evaluated. */
#if FLT_EVAL_METHOD == 0 && FLT_RADIX == 2
        {
            volatile float one = 1.0f;
            volatile float quarter_ulp = FLT_EPSILON / 4.0f;
            float residual = (one + quarter_ulp) - one;

            if (residual != 0.0f)
                return EXIT_FAILURE;
        }
#endif
    }
#endif

    return EXIT_SUCCESS;
}
