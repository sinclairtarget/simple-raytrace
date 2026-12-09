#include <math.h>

#include "macros.h"
#include "ray.h"
#include "shading.h"

#define MAX_REFLECTION_DEPTH 1

struct color shade(
    const struct scene* scene,
    struct ray ray, 
    struct ray_hit hit, 
    struct shading_params params,
    int reflection_depth
) {
    // Calculate ambient component
    struct color ambient = color_scale(
        hit.surface_color, 
        params.ambient_light_intensity
    );

    struct vec3 light_dir_norm = vec3_norm(params.global_light_direction);

    // Return early if point is in shadow
    struct ray shadow_ray = ray_init(hit.point, light_dir_norm);
    struct ray_result shadow_result = scene_ray_cast(*scene, shadow_ray);
    if (shadow_result.did_hit) {
        return ambient;
    }

    // Calculate lambertian component
    float angle_coefficient = max(0, vec3_dot(hit.normal, light_dir_norm));
    struct color lambertian = color_scale(
        hit.surface_color,
        params.global_light_intensity * angle_coefficient
    );

    // Calculate blinn-phong component
    struct vec3 cam_direction = vec3_neg(ray.direction);
    struct vec3 half_vector = vec3_norm(
        vec3_add(cam_direction, light_dir_norm)
    );

    float half_vector_angle_coefficient = max(
        0,
        vec3_dot(hit.normal, half_vector)
    );
    half_vector_angle_coefficient = powf(
        half_vector_angle_coefficient,
        hit.surface_phong_exponent
    );

    struct color phong = color_scale(
        hit.surface_specular_color,
        params.global_light_intensity * half_vector_angle_coefficient
    );

    // Calculate reflective component
    struct color reflective = { 0, 0, 0, 1 };
    if (!color_equal(hit.reflective_color, reflective)
        && reflection_depth < MAX_REFLECTION_DEPTH
    ) {
        struct vec3 d = vec3_neg(cam_direction);
        struct vec3 r = vec3_sub(
            d,
            vec3_scale(hit.normal, 2 * vec3_dot(d, hit.normal))
        );

        struct ray reflection_ray = ray_init(hit.point, r);
        struct ray_result reflection_result = scene_ray_cast(
            *scene, 
            reflection_ray
        );
        if (reflection_result.did_hit) {
            reflective = shade(
                scene, 
                reflection_ray,
                reflection_result.hit, 
                params,
                reflection_depth + 1
            );
            reflective = color_mult(hit.reflective_color, reflective);
        }
    }

    return color_add(
        color_add(lambertian, phong), 
        color_add(ambient, reflective)
    );
}
