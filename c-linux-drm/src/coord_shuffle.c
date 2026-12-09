#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#include "coord_shuffle.h"

static bool seeded = false;

struct coord_shuffle_state coord_shuffle_init(
    uint32_t width, 
    uint32_t height
) {
    if (!seeded) {
        srand(time(NULL));
        seeded = true;
    }

    struct coord_shuffle_state state = {
        .width = width,
        .height = height
    };

    state.x_values = malloc(sizeof(uint32_t) * width);
    for (unsigned int i = 0; i < width; i++) {
        state.x_values[i] = i;
    }
    for (unsigned int i = 0; i < width; i++) {
        unsigned int j = rand() % width;
        uint32_t temp = state.x_values[j];
        state.x_values[j] = state.x_values[i];
        state.x_values[i] = temp;
    }

    state.y_values = malloc(sizeof(uint32_t) * height);
    for (unsigned int i = 0; i < height; i++) {
        state.y_values[i] = i;
    }
    for (unsigned int i = 0; i < height; i++) {
        unsigned int j = rand() % height;
        uint32_t temp = state.y_values[j];
        state.y_values[j] = state.y_values[i];
        state.y_values[i] = temp;
    }

    return state;
}

struct coord_pair coord_shuffle_next(struct coord_shuffle_state state, int i) {
    int x_i = i % state.width;
    //int y_i = i / state.width;
    int y_i = (i % state.width + i / state.width) % state.height;

    struct coord_pair pair = {
        .x = state.x_values[x_i],
        .y = state.y_values[y_i]
    };
    return pair;
}

void coord_shuffle_free(struct coord_shuffle_state state) {
    free(state.x_values);
    free(state.y_values);
}
