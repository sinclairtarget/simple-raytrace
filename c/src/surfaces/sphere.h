#ifndef __SPHERE_H__
#define __SPHERE_H__

#include "../color.h"
#include "../ray.h"
#include "../vec3.h"

struct sphere {
    struct vec3 center;
    float radius;
    struct color color;
    struct color specular_color;
    float phong_exponent;
    struct color reflective_color;
};

struct ray_result sphere_intersect(const void* surface, struct ray ray);

#endif
