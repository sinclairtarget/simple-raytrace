#ifndef __TRIANGLE_H__
#define __TRIANGLE_H__

#include "../color.h"
#include "../ray.h"
#include "../vec3.h"

struct triangle {
    struct vec3 a;
    struct vec3 b;
    struct vec3 c;
    struct color color;
    struct color specular_color;
    float phong_exponent;
    struct color reflective_color;
};

struct vec3 triangle_normal(struct triangle triangle);

struct ray_result triangle_intersect(const void* surface, struct ray ray);

#endif
