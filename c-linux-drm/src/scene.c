#include <assert.h>
#include <stdlib.h>

#include "scene.h"

#define EPSILON 0.0001f

struct scene scene_init(
    struct vec3 light_direction,
    float light_intensity,
    float ambient_light_intensity
) {
    struct scene scene = {
        .n_objects = 0,
        .light_direction = light_direction,
        .light_intensity = light_intensity,
        .ambient_light_intensity = ambient_light_intensity
    };
    return scene;
}

void scene_free(struct scene scene) {
    for (int i = 0; i < scene.n_objects; i++) {
        free(scene.objects[i].surface);
    }
}

void scene_add_sphere(struct scene* scene, const struct sphere* sphere) {
    assert(scene->n_objects < MAX_SCENE_OBJECTS);

    struct sphere* surface = malloc(sizeof(struct sphere));
    *surface = *sphere;

    struct scene_object obj = {
        .surface = (void*)surface,
        .intersect_function = sphere_intersect
    };
    scene->objects[scene->n_objects] = obj;
    scene->n_objects++;
}

void scene_add_triangle(struct scene* scene, const struct triangle* triangle) {
    assert(scene->n_objects < MAX_SCENE_OBJECTS);

    struct triangle* surface = malloc(sizeof(struct triangle));
    *surface = *triangle;

    struct scene_object obj = {
        .surface = (void*)surface,
        .intersect_function = triangle_intersect
    };
    scene->objects[scene->n_objects] = obj;
    scene->n_objects++;
}

struct ray_result scene_ray_cast(struct scene scene, struct ray ray) {
    // !! RAY CAST !!
    struct ray_result closest = { .did_hit = false };
    for (int i = 0; i < scene.n_objects; i++) {
        struct scene_object obj = scene.objects[i];
        struct ray_result result = obj.intersect_function(obj.surface, ray);

        if (!result.did_hit)        // miss
            continue;

        if (result.hit.t < EPSILON) // too close to camera
            continue;

        if (!closest.did_hit || result.hit.t < closest.hit.t) {
            closest = result;
        }
    }

    return closest;
}

struct ray_result scene_object_intersect(
    struct scene_object obj,
    struct ray ray
) {
    return obj.intersect_function(obj.surface, ray);
}
