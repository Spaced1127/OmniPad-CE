/* Rumble shaping: boost and minimum pulse length.
 * Build: clang -Isrc src/rumble.c tests/test_rumble.c */
#include <stdio.h>
#include <string.h>

#include "../src/rumble.h"

static int g_failures = 0, g_checks = 0;

#define CHECK(cond, ...) do { \
    g_checks++; \
    if (!(cond)) { g_failures++; printf("  FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } \
} while (0)

static void test_boost_keepsOffAndFull(void)
{
    CHECK(rumble_boost(0) == 0, "0 stays off: %u", rumble_boost(0));
    CHECK(rumble_boost(1) == RUMBLE_FLOOR, "1 starts at the floor: %u", rumble_boost(1));
    CHECK(rumble_boost(255) == 255, "255 stays full: %u", rumble_boost(255));
    CHECK(rumble_boost(50) > 50 && rumble_boost(50) < rumble_boost(57), "50 is lifted, order kept: %u %u",
          rumble_boost(50), rumble_boost(57));
}

/* As seen on the PS5: 50/50 for about 30 ms, then 0 */
static void test_shortPulse_lastsTheHoldTime(void)
{
    rumble_shaper_t s;
    memset(&s, 0, sizeof(s));
    uint8_t a = 50, b = 50;
    rumble_shape(&s, 1000, &a, &b);
    CHECK(a == rumble_boost(50) && b == rumble_boost(50), "pulse starts boosted: %u %u", a, b);
    a = b = 0;
    rumble_shape(&s, 1030, &a, &b);
    CHECK(a == rumble_boost(50), "still on after the game stopped: %u", a);
    a = b = 0;
    rumble_shape(&s, 1000 + RUMBLE_HOLD_MS - 1, &a, &b);
    CHECK(a != 0, "on until the hold ends: %u", a);
    a = b = 0;
    rumble_shape(&s, 1000 + RUMBLE_HOLD_MS, &a, &b);
    CHECK(a == 0 && b == 0, "off once the hold ends: %u %u", a, b);
}

static void test_strongerPulse_winsDuringTheHold(void)
{
    rumble_shaper_t s;
    memset(&s, 0, sizeof(s));
    uint8_t a = 50, b = 0;
    rumble_shape(&s, 0, &a, &b);
    a = 200; b = 0;
    rumble_shape(&s, 20, &a, &b);
    CHECK(a == rumble_boost(200), "the stronger level wins: %u", a);
    a = 30; b = 0;
    rumble_shape(&s, 40, &a, &b);
    CHECK(a == rumble_boost(200), "a weaker one does not lower it mid-hold: %u", a);
}

static void test_steadyRumble_passesThrough(void)
{
    rumble_shaper_t s;
    memset(&s, 0, sizeof(s));
    uint8_t a = 0, b = 0;
    rumble_shape(&s, 0, &a, &b);
    CHECK(a == 0 && b == 0, "nothing asked, nothing sent: %u %u", a, b);
    for (long t = 0; t < 1000; t += 16) {
        a = 255; b = 128;
        rumble_shape(&s, t, &a, &b);
    }
    CHECK(a == 255 && b == rumble_boost(128), "steady levels unchanged: %u %u", a, b);
}

int main(void)
{
    test_boost_keepsOffAndFull();
    test_shortPulse_lastsTheHoldTime();
    test_strongerPulse_winsDuringTheHold();
    test_steadyRumble_passesThrough();
    printf("test_rumble: %d checks, %d failures\n", g_checks, g_failures);
    return g_failures ? 1 : 0;
}
