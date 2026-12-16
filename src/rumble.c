#include "rumble.h"

uint8_t rumble_boost(uint8_t level)
{
    if (!level) return 0;
    return (uint8_t)(RUMBLE_FLOOR + (unsigned)(level - 1) * (255u - RUMBLE_FLOOR) / 254u);
}

void rumble_shape(rumble_shaper_t *s, long now, uint8_t *strong, uint8_t *weak)
{
    uint8_t in[2] = { rumble_boost(*strong), rumble_boost(*weak) };
    if (in[0] || in[1]) {
        if (now >= s->until) s->held[0] = s->held[1] = 0;
        for (int i = 0; i < 2; i++) if (in[i] > s->held[i]) s->held[i] = in[i];
        s->until = now + RUMBLE_HOLD_MS;
    } else if (now >= s->until) {
        s->held[0] = s->held[1] = 0;
    }
    *strong = in[0] > s->held[0] ? in[0] : s->held[0];
    *weak = in[1] > s->held[1] ? in[1] : s->held[1];
}
