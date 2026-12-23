#include <stdio.h>
#include <stdint.h>
#include <float.h>

static unsigned checks;
static unsigned failures;

#define CHECK(name, expression) do { \
    ++checks; \
    if (!(expression)) { \
        ++failures; \
        printf("FAIL: %s %08lx%08lx\n", name, (unsigned long)((uint64_t)value >> 32), (unsigned long)value); \
    } \
} while (0)

static void unsigned_test(uint64_t value,
                          float fref,
                          double dref,
                          long double lref)
{
    volatile uint64_t v = value;

    CHECK("uint64 -> float", (float)v == fref);
    CHECK("uint64 -> double", (double)v == dref);
    CHECK("uint64 -> long double", (long double)v == lref);
}

static void signed_test(int64_t value,
                        float fref,
                        double dref,
                        long double lref)
{
    volatile int64_t v = value;

    CHECK("int64 -> float", (float)v == fref);
    CHECK("int64 -> double", (double)v == dref);
    CHECK("int64 -> long double", (long double)v == lref);
}

#define U(v) unsigned_test(UINT64_C(v), \
                           v##.0f, v##.0, v##.0L)

#define S(v) signed_test(INT64_C(v), \
                         v##.0f, v##.0, v##.0L)

int main(void)
{ checks = failures = 0;
    printf("=== D03 GCC ABI REGRESSION ===\n");
    printf("LDBL_MANT_DIG=%d\n", LDBL_MANT_DIG);

    U(0);
    U(1);
    U(6);
    U(16777215);
    U(16777216);
    U(16777217);
    U(2147483647);
    U(2147483648);
    U(4294967295);
    U(4294967296);
    U(4294967297);
    U(9007199254740991);
    U(9007199254740992);
    U(9007199254740993);
    U(18446744073709551615);

    S(0);
    S(1);
    S(-1);
    S(-6);
    S(2147483647);
    S(-2147483648);
    S(4294967296);
    S(-4294967296);
    S(9007199254740991);
    S(-9007199254740991);
    S(9223372036854775807);

    signed_test(INT64_MIN,
                -9223372036854775808.0f,
                -9223372036854775808.0,
                -9223372036854775808.0L);

    printf("CHECKS=%u\n", checks);
    printf("FAILURES=%u\n", failures);
    printf("=== D03 END ===\n");

    return failures != 0;
}
