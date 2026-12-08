#ifndef __SHADING_H__
#define __SHADING_H__

#include "color.h"
#include "ray.h"
#include "scene.h"
#include "vec3.h"

struct shading_params {
    struct vec3 global_light_direction;
    float global_light_intensity;
    float ambient_light_intensity;
};

struct color shade(
    const struct scene* scene,
    struct ray ray, 
    struct ray_hit ray_hit, 
    struct shading_params params,
    int reflection_depth
);

#endif
