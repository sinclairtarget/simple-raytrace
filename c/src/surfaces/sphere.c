#include <math.h>

#include "../macros.h"
#include "sphere.h"

struct ray_result sphere_intersect(const void* surface, struct ray ray) {
    const struct sphere* sphere = (const struct sphere*) surface;

    struct ray_result result = { .did_hit = false };

    struct vec3 origin_minus_center = vec3_sub(ray.origin, sphere->center);
    float dot_direction = vec3_dot(ray.direction, ray.direction);

    // descriminant = (b^2) - a c
    float b = vec3_dot(ray.direction, origin_minus_center);
    float a = vec3_dot(ray.direction, ray.direction);
    float c = vec3_dot(origin_minus_center, origin_minus_center) - 
        sphere->radius * sphere->radius;

    float desc = b * b - a * c;
    if (desc < 0) { // No intersection
        return result;
    }

    result.did_hit = true;

    // solve quadratic equation
    float outside_sqrt = vec3_dot(
        vec3_neg(ray.direction), 
        origin_minus_center
    );
    float t1 = (outside_sqrt - sqrt(desc)) / dot_direction;
    float t2 = (outside_sqrt + sqrt(desc)) / dot_direction;

    // prepare ray hit result
    float smaller_t = min(t1, t2);
    struct vec3 point = ray_evaluate_point(ray, smaller_t);
    struct vec3 normal = vec3_scale(
        vec3_sub(point, sphere->center), 
        1 / sphere->radius
    );

    result.hit.surface_color = sphere->color;
    result.hit.surface_specular_color = sphere->specular_color;
    result.hit.surface_phong_exponent = sphere->phong_exponent;
    result.hit.reflective_color = sphere->reflective_color;
    result.hit.point = point;
    result.hit.normal = normal;
    result.hit.t = smaller_t;

    return result;
}
