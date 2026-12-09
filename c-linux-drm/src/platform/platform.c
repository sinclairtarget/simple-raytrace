#include <stdlib.h>
#include <stdio.h>

#include "platform.h"
#include "drm/drm.h"

int platform_init(struct platform** plat) {
    *plat = malloc(sizeof(struct platform));
    if (!*plat) {
        perror("malloc");
        return -1;
    }

    (*plat)->name = "drm";
    return drm_init((struct drm_platform**) &((*plat)->impl));
}

void platform_free(struct platform* plat) {
    drm_free((struct drm_platform*) plat->impl);
    free(plat);
}

int platform_frame_init(struct platform* plat, struct frame** frame) {
    *frame = malloc(sizeof(struct frame));
    if (!*frame) {
        perror("malloc");
        return -1;
    }

    int retcode = drm_frame_init(
        (struct drm_platform*) plat->impl,
        (struct drm_frame**) &((*frame)->impl)
    );
    if (retcode < 0) {
        return -1;
    }

    struct drm_frame* drm_frame = (struct drm_frame*) (*frame)->impl;
    (*frame)->width = drm_frame->width;
    (*frame)->height = drm_frame->height;
    return 0;
}

void platform_frame_free(struct platform* plat, struct frame* frame) {
    drm_frame_free(
        (struct drm_platform*) plat->impl,
        (struct drm_frame*) frame->impl
    );
}

void platform_frame_draw(
    struct frame* frame,
    uint32_t x,
    uint32_t y,
    struct platform_color color
) {
    drm_frame_draw((struct drm_frame*) frame-> impl, x, y, color);
}
