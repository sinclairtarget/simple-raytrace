#include <stdlib.h>
#include <stdio.h>

#include "camera.h"
#include "ray.h"
#include "shading.h"

static struct camera camera_init(
    struct vec3 position,
    struct vec3 up_direction,
    struct vec3 view_direction,
    struct rect image_plane_size,
    struct color background_color,
    enum camera_mode mode,
    float focal_length
);

static struct ray camera_generate_ray_orthographic(
    struct camera camera,
    int x,
    int y,
    struct rect image_size
);

static struct ray camera_generate_ray_perspective(
    struct camera camera,
    int x,
    int y,
    struct rect image_size
);

static void fill_pixel_vector_coordinates(
    struct camera camera,
    struct vec3* pixel_u,
    struct vec3* pixel_v,
    int x,
    int y,
    struct rect image_size
);

struct color camera_sample_pixel(
    struct camera camera, 
    const struct scene* scene,
    int x, 
    int y,
    struct rect image_size
) {
    struct ray ray;
    if (camera.mode == ORTHOGRAPHIC) {
        ray = camera_generate_ray_orthographic(camera, x, y, image_size);
    } else {
        ray = camera_generate_ray_perspective(camera, x, y, image_size);
    }

    struct ray_result result = scene_ray_cast(*scene, ray);
    if (result.did_hit) {
        struct shading_params params = {
            .global_light_direction = scene->light_direction,
            .global_light_intensity = scene->light_intensity,
            .ambient_light_intensity = scene->ambient_light_intensity
        };
        return shade(scene, ray, result.hit, params, 0);
    }

    return camera.background_color;
}

struct camera camera_init_orthographic(
    struct vec3 position,
    struct vec3 up_direction,
    struct vec3 view_direction,
    struct rect image_plane_size,
    struct color background_color
) {
    return camera_init(
        position,
        up_direction,
        view_direction,
        image_plane_size,
        background_color,
        ORTHOGRAPHIC,
        0
    );
}

struct camera camera_init_perspective(
    struct vec3 position,
    struct vec3 up_direction,
    struct vec3 view_direction,
    struct rect image_plane_size,
    struct color background_color,
    float focal_length
) {
    return camera_init(
        position,
        up_direction,
        view_direction,
        image_plane_size,
        background_color,
        PERSPECTIVE,
        focal_length
    );
}

static struct camera camera_init(
    struct vec3 position,
    struct vec3 up_direction,
    struct vec3 view_direction,
    struct rect image_plane_size,
    struct color background_color,
    enum camera_mode mode,
    float focal_length
) {
    struct camera camera;

    camera.position = position;
    camera.w = vec3_neg(vec3_norm(view_direction));

    // Construct an orthonormal basis. Start with up x w = u
    struct vec3 normalized_up = vec3_norm(up_direction);
    camera.u = vec3_norm(vec3_cross(normalized_up, camera.w));

    // Now w x u = v
    camera.v = vec3_norm(vec3_cross(camera.w, camera.u));
    
    // err, something is up. Why is this required?
    camera.v = vec3_neg(camera.v);

    camera.mode = mode;
    camera.image_plane_size = image_plane_size;
    camera.background_color = background_color;
    camera.focal_length = focal_length;

    return camera;
}

static struct ray camera_generate_ray_orthographic(
   struct camera camera,
   int x,
   int y,
   struct rect image_size
) {
    // Start the ray at the appropriate position on the image plane.
    struct vec3 pixel_u;
    struct vec3 pixel_v;
    fill_pixel_vector_coordinates(
        camera, 
        &pixel_u, 
        &pixel_v, 
        x, 
        y, 
        image_size
    );

    // Origin in world space. Orthographic, so camera plane is centered at the
    // camera position.
    struct vec3 origin = vec3_add(
        camera.position, 
        vec3_add(pixel_u, pixel_v)
    );

    // Orthographic, so all rays go in the view direction.
    return ray_init(origin, vec3_neg(camera.w));
}

static struct ray camera_generate_ray_perspective(
   struct camera camera,
   int x,
   int y,
   struct rect image_size
) {
    // u, v components of ray direction
    struct vec3 pixel_u;
    struct vec3 pixel_v;
    fill_pixel_vector_coordinates(
        camera, 
        &pixel_u, 
        &pixel_v, 
        x, 
        y, 
        image_size
    );

    // w component of ray direction
    struct vec3 w_direction = vec3_scale(
        vec3_neg(camera.w), 
        camera.focal_length
    );

    // Add all components together
    struct vec3 direction = vec3_add(vec3_add(pixel_u, pixel_v), w_direction);

    // Perspective, so all rays start from the camera 
    return ray_init(camera.position, direction);
}

/* 
 * Fills the passed arguments with the 2D vector coordinates of the pixel on
 * the image plane.
 */
static void fill_pixel_vector_coordinates(
    struct camera camera,
    struct vec3* pixel_u,
    struct vec3* pixel_v,
    int x,
    int y,
    struct rect image_size
) {
    float plane_width = camera.image_plane_size.width;
    float plane_height = camera.image_plane_size.height;
    float image_width = image_size.width;
    float image_height = image_size.height;

    float left_edge = -(plane_width / 2.f);
    float bottom_edge = -(plane_height / 2.f);

    float u_scalar = left_edge + (x + 0.5f) * (plane_width / image_width);
    float v_scalar = bottom_edge + (y + 0.5f) * (plane_height / image_height);

    *pixel_u = vec3_scale(camera.u, u_scalar);
    *pixel_v = vec3_scale(camera.v, v_scalar);
}

char* camera_to_string(struct camera camera) {
    char* format = 
        "[(Camera) position:%s u:%s v:%s w:%s width:%.2f height:%.2f" \
            " focal length:%.2f]";

    char* position = vec3_to_string(camera.position);
    char* u = vec3_to_string(camera.u);
    char* v = vec3_to_string(camera.v);
    char* w = vec3_to_string(camera.w);

    char* str;
    asprintf(
        &str, 
        format, 
        position, 
        u, 
        v, 
        w, 
        camera.image_plane_size.width,
        camera.image_plane_size.height, 
        camera.focal_length
    );

    free(position);
    free(u);
    free(v);
    free(w);

    return str;
}
