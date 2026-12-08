#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "camera.h"
#include "color.h"
#include "coord_shuffle.h"
#include "platform/platform.h"
#include "rect.h"
#include "scene.h"
#include "surfaces/sphere.h"

struct scene build_scene();
struct camera build_camera(struct frame* frame);
void die(const char* msg);

int main() {
    // Initialize platform layer
    struct platform* plat = NULL;
    if (platform_init(&plat) < 0) {
        die("Failed to initialize platform.");
    }

    printf("Running on platform: %s\n", plat->name);

    // Set up frame buffer
    struct frame* frame = NULL;
    if (platform_frame_init(plat, &frame) < 0) {
        die("Failed to initialize frame buffer.");
    }
    printf(
        "Initialized frame with dimensions: %d x %d\n", 
        frame->width, 
        frame->height
    );

    // Set up scene
    struct scene scene = build_scene();

    // Set up camera
    struct camera camera = build_camera(frame);
    char* debug_str = camera_to_string(camera);
    printf("%s\n", debug_str);
    free(debug_str);

    // Draw pixels in random order
    struct coord_shuffle_state shuffle_state = coord_shuffle_init(
        frame->width,
        frame->height
    );

    int n_pixels = frame->width * frame->height;
    for (int i = 0; i < n_pixels; i++) {
        struct coord_pair coord = coord_shuffle_next(shuffle_state, i);
        struct color sampled_color = camera_sample_pixel(
            camera, 
            &scene,
            coord.x, 
            coord.y,
            (struct rect) { 
                .width = frame->width, 
                .height = frame->height 
            }
        );

        struct platform_color c = {
            .red = (int) (sampled_color.r * 255),
            .green = (int) (sampled_color.g * 255),
            .blue = (int) (sampled_color.b * 255),
        };
        platform_frame_draw(frame, coord.x, coord.y, c);
    }

    // Pressing enter ends the program.
    getchar();
    
    coord_shuffle_free(shuffle_state);
    scene_free(scene);
    platform_frame_free(plat, frame);
    platform_free(plat);
}

struct scene build_scene() {
    struct color blue = { 0.31f, 0.52f, 0.85f, 1 };
    struct color gray = { 0.4f, 0.4f, 0.33f, 1 };
    struct color light_gray = { 0.6f, 0.6f, 0.6f, 1 };
    struct color dark_gray = { 0.2f, 0.2f, 0.2f, 1 };
    struct color green = { 0.33f, 0.71f, 0.31f, 1 };
    struct color black = { 0, 0, 0, 1 };

    // Create a floor from two triangles
    struct vec3 a = { -5, 0, 0 };
    struct vec3 b = { 5, 0, 0 };
    struct vec3 c = { -5, 0, -10 };
    struct triangle floor_left = {
        .a = a,
        .b = b,
        .c = c,
        .color = gray,
        .specular_color = light_gray,
        .phong_exponent = 10,
        .reflective_color = dark_gray,
    };

    struct vec3 d = { -5, 0, -10 };
    struct vec3 e = { 5, 0, 0 };
    struct vec3 f = { 5, 0, -10 };
    struct triangle floor_right = {
        .a = d,
        .b = e,
        .c = f,
        .color = gray,
        .specular_color = light_gray,
        .phong_exponent = 10,
        .reflective_color = dark_gray,
    };

    struct vec3 blue_sphere_center = { 0.60f, 0.5f, -3.10f };
    struct sphere blue_sphere = {
        .center = blue_sphere_center,
        .radius = 0.5,
        .color = blue,
        .specular_color = dark_gray,
        .phong_exponent = 100,
        .reflective_color = black,
    };

    struct vec3 green_sphere_center = { -0.65f, 0.5f, -2.75f };
    struct sphere green_sphere = {
        .center = green_sphere_center,
        .radius = 0.5,
        .color = green,
        .specular_color = dark_gray,
        .phong_exponent = 100,
        .reflective_color = black,
    };

    struct scene scene = scene_init(
        /* light direction = */ (struct vec3) { -1, 0.75f, 0.5f },
        /* light intensity = */ 0.7f,
        /* ambient light intensity = */ 0.2f
    );
    scene_add_triangle(&scene, &floor_left);
    scene_add_triangle(&scene, &floor_right);
    scene_add_sphere(&scene, &blue_sphere);
    scene_add_sphere(&scene, &green_sphere);
    return scene;
}

struct camera build_camera(struct frame* frame) {
    struct vec3 camera_pos = { 0, 0.75f, 0 };
    struct vec3 up_dir = { 0, 1, 0 };
    struct vec3 view_dir = { 0, 0, -1 };

    float aspect = frame->width / (float) frame->height;
    struct rect image_plane_size = { 2 * aspect, 2 };

    struct color background_color = { 0, 0, 0, 1 };

    return camera_init_perspective(
        camera_pos,
        up_dir,
        view_dir,
        image_plane_size,
        background_color,
        /* focal length = */ 1.73f
    );
}

void die(const char* msg) {
    fprintf(stderr, "%s\n", msg);
    exit(1);
}
