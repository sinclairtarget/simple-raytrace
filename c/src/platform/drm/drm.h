#ifndef __DRM_H__
#define __DRM_H__

#include <inttypes.h>
#include <xf86drm.h>
#include <xf86drmMode.h>

#include "../color.h"

struct drm_mode {
    uint32_t width;
    uint32_t height;
    uint32_t rate;
    drmModeModeInfo info;
};

struct drm_connector {
    uint32_t id;
    struct drm_mode best_mode;
};

struct drm_platform {
    int drm_fd;
    struct drm_connector connector;

    uint32_t crtc_id;
    drmModeCrtc* original_crtc_mode;
};

struct drm_frame {
    uint32_t id;      // drm id
    uint32_t width;   // in pixels
    uint32_t height;  // in pixels
    uint32_t stride;  // number of bytes per row
    uint32_t handle;  // driver-specific handle
    uint64_t size;    // total bytes in frame buffer

    uint8_t* data;    // buffer data
};

int drm_init(struct drm_platform** plat);
void drm_free(struct drm_platform* plat);

int drm_frame_init(struct drm_platform* plat, struct drm_frame** frame);
void drm_frame_free(struct drm_platform* plat, struct drm_frame* frame);

void drm_frame_draw(
    struct drm_frame* frame,
    uint32_t x,
    uint32_t y,
    struct platform_color color
);

#endif
