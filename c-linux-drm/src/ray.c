#include "ray.h"

struct ray ray_init(struct vec3 origin, struct vec3 direction) {
    struct ray ray;
    ray.origin = origin;
    ray.direction = vec3_norm(direction);
    return ray;
}

struct vec3 ray_evaluate_point(struct ray ray, float t) {
    return vec3_add(ray.origin, vec3_scale(ray.direction, t));
}
