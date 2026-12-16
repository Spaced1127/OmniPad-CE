#ifndef RUMBLE_H
#define RUMBLE_H

#include <stdint.h>

/* Game rumble, shaped for pads with spinning-weight motors (Xbox, DualShock 4) */
typedef struct {
    uint8_t held[2];    /* strong, weak: the last non-zero levels */
    long    until;      /* ms: they are kept until then */
} rumble_shaper_t;

/* A non-zero level lifted so the motor turns at all: 1..255 becomes RUMBLE_FLOOR..255, 0 stays 0 */
uint8_t rumble_boost(uint8_t level);

/* Shapes strong/weak (0..255) in place at time `now` (ms): each pulse is boosted and lasts at
 * least RUMBLE_HOLD_MS, the stronger of the held and the new levels winning meanwhile. */
void rumble_shape(rumble_shaper_t *s, long now, uint8_t *strong, uint8_t *weak);

#define RUMBLE_FLOOR   110  /* about 43%: 90 (35%) felt a little weak in GTA VI crashes (PS5, 15 Dec) */
#define RUMBLE_HOLD_MS 150  /* games pulse rumble for 30-90 ms; a motor needs longer to be felt (PS5, 15 Dec) */

#endif /* RUMBLE_H */
