#include <stdbool.h>

#include "color.h"
#include "macros.h"

struct color color_scale(struct color color, float scalar) {
    color.r = clamp(color.r * scalar, 0, 1);
    color.g = clamp(color.g * scalar, 0, 1);
    color.b = clamp(color.b * scalar, 0, 1);
    return color;
}

struct color color_add(struct color a, struct color b) {
    a.r = clamp(a.r + b.r, 0, 1);
    a.g = clamp(a.g + b.g, 0, 1);
    a.b = clamp(a.b + b.b, 0, 1);
    return a;
}

struct color color_mult(struct color a, struct color b) {
    a.r = clamp(a.r * b.r, 0, 1);
    a.g = clamp(a.g * b.g, 0, 1);
    a.b = clamp(a.b * b.b, 0, 1);
    return a;
}

bool color_equal(struct color a, struct color b) {
    return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
}
