#include <stdio.h>
#include <math.h>

#include "vec3.h"

struct vec3 vec3_neg(struct vec3 v) {
    v.x = -v.x;
    v.y = -v.y;
    v.z = -v.z;
    return v;
}

struct vec3 vec3_norm(struct vec3 v) {
    float scalar = 1 / sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    return vec3_scale(v, scalar);
}

struct vec3 vec3_add(struct vec3 a, struct vec3 b) {
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
    return a;
}

struct vec3 vec3_sub(struct vec3 a, struct vec3 b) {
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;
    return a;
}

struct vec3 vec3_scale(struct vec3 v, float scalar) {
    v.x *= scalar;
    v.y *= scalar;
    v.z *= scalar;
    return v;
}

float vec3_dot(struct vec3 a, struct vec3 b) {
    a.x *= b.x;
    a.y *= b.y;
    a.z *= b.z;
    return a.x + a.y + a.z;
}

struct vec3 vec3_cross(struct vec3 a, struct vec3 b) {
    struct vec3 result;
    result.x = a.y * b.z - a.z * b.y;
    result.y = a.z * b.x - a.x * b.z;
    result.z = a.x * b.y - a.y * b.x;
    return result;
}

char* vec3_to_string(struct vec3 v) {
    char* str;
    asprintf(&str, "[(struct vec3) <%.2f, %.2f, %.2f>]", v.x, v.y, v.z);
    return str;
}
