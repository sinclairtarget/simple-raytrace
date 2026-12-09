#ifndef __COLOR_H__
#define __COLOR_H__

#include <stdbool.h>

// An RGBA color with component values between 0 and 1.
struct color {
    float r;
    float g;
    float b;
    float a;
};

// Scales the R, G, and B components of the color.
struct color color_scale(struct color color, float scale);

// Component-wise addition, including alpha channel.
struct color color_add(struct color a, struct color b);

// Component-wise multiplication.
struct color color_mult(struct color a, struct color b);

// Returns true if colors are equal, false otherwise.
bool color_equal(struct color a, struct color b);

#endif 
