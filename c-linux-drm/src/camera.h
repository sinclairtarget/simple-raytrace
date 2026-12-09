#ifndef __CAMERA_H__
#define __CAMERA_H__

#include "color.h"
#include "rect.h"
#include "scene.h"
#include "vec3.h"

enum camera_mode { ORTHOGRAPHIC, PERSPECTIVE };

struct camera {
    struct vec3 position;
    struct vec3 u; // rightward in relation to the view direction
    struct vec3 v; // upward in relation to the view direction
    struct vec3 w; // opposite the view direction; out the back of the camera
    enum camera_mode mode;
    struct rect image_plane_size; // Image plane in world space
    struct color background_color;
    float focal_length; // only used by perspective cameras
};

struct camera camera_init_orthographic(
    struct vec3 position,
    struct vec3 up_direction,
    struct vec3 view_direction,
    struct rect image_plane_size,
    struct color background_color
);

struct camera camera_init_perspective(
    struct vec3 position,
    struct vec3 up_direction,
    struct vec3 view_direction,
    struct rect image_plane_size,
    struct color background_color,
    float focal_length
);

struct color camera_sample_pixel(
    struct camera camera, 
    const struct scene* scene,
    int x, // pixel x
    int y, // pixel y
    struct rect image_size // pixel dimensions
);

// Returns a string representation of the camera for debugging.
//
// Caller owns the returned string.
char* camera_to_string(struct camera camera);

#endif
