#ifndef __RAY_H__
#define __RAY_H__

#include <stdbool.h>

#include "color.h"
#include "vec3.h"

struct ray {
    struct vec3 origin;
    struct vec3 direction;
};

// Describes an intersection between a ray and a surface.
struct ray_hit {
    struct color surface_color;
    struct color surface_specular_color;
    float surface_phong_exponent;
    struct color reflective_color;

    struct vec3 point; // The world-space point where the intersection occurred
    struct vec3 normal; // The normal vector on the surface at the intersection
    float t;            // The ray parameter. (How far along the ray?)
};

struct ray_result {
    bool did_hit; 
    struct ray_hit hit;
};

struct ray ray_init(struct vec3 origin, struct vec3 direction);
struct vec3 ray_evaluate_point(struct ray ray, float t);

#endif
