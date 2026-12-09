#ifndef __SCENE_H__
#define __SCENE_H__

#include "ray.h"
#include "surfaces/triangle.h"
#include "surfaces/sphere.h"
#include "vec3.h"

#define MAX_SCENE_OBJECTS 10

typedef struct ray_result (*IntersectFunction)(
    const void* surface, 
    struct ray ray
);

struct scene_object {
    void* surface;
    IntersectFunction intersect_function;
};

struct scene {
    struct scene_object objects[MAX_SCENE_OBJECTS];
    int n_objects;
    struct vec3 light_direction;
    float light_intensity;
    float ambient_light_intensity;
};

struct scene scene_init(
    struct vec3 light_direction, 
    float light_intensity,
    float ambient_light_intensity
);
void scene_free(struct scene scene);

// Makes a copy of the sphere, taking ownership.
void scene_add_sphere(struct scene* scene, const struct sphere* sphere);

// Makes a copy of the triangle, taking ownership,
void scene_add_triangle(struct scene* scene, const struct triangle* triangle);

struct ray_result scene_ray_cast(struct scene scene, struct ray ray);

struct ray_result scene_object_intersect(
    struct scene_object obj, 
    struct ray ray
);

#endif
