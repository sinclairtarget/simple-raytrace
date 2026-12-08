#ifndef __COORDS_H__
#define __COORDS_H__

#include <inttypes.h>
#include <stddef.h>

// Pixel coordinates.
struct coord_pair {
    uint32_t x;
    uint32_t y;
};

struct coord_shuffle_state {
    uint32_t width;
    uint32_t height;
    uint32_t* x_values;
    uint32_t* y_values;
};

/*
 * Initializes an array of coords of the given dimensions.
 */
struct coord_shuffle_state coord_shuffle_init(uint32_t width, uint32_t height);

struct coord_pair coord_shuffle_next(struct coord_shuffle_state state, int i);

void coord_shuffle_free(struct coord_shuffle_state state);

#endif 
