#ifndef __PLATFORM_H__
#define __PLATFORM_H__

#include <inttypes.h>

#include "color.h"

/*
 * Describes a generic platform for rendering.
 */
struct platform {
    char* name;
    void* impl;
};

/*
 * Describes a generic frame buffer with a hidden, platform-specific
 * implementation.
 */
struct frame {
    uint32_t width;
    uint32_t height;
    void* impl;
};

/* 
 * Initializes the platform. Returns 0 on success, -1 on failure.
 *
 * Allocates a platform struct and assigns it to the given pointer.
 */
int platform_init(struct platform** plat);
void platform_free(struct platform* plat);

/*
 * Initializes a frame buffer, also showing it on screen. Returns 0 on success,
 * -1 on failure.
 *
 *  Allocates a frame struct and assigns it to the given pointer.
 */
int platform_frame_init(struct platform* plat, struct frame** frame);
void platform_frame_free(struct platform* plat, struct frame* frame);

/*
 * Draws a color to a pixel.
 */
void platform_frame_draw(
    struct frame* frame, 
    uint32_t x, 
    uint32_t y,
    struct platform_color color
);

#endif
