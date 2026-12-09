#include <fcntl.h>
#include <inttypes.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <drm_fourcc.h>
#include <xf86drm.h>
#include <xf86drmMode.h>

#include "drm.h"
#include "drm_utils.h"

#define CARD_DEVICE_PATH "/dev/dri/card1"

static uint32_t find_crtc(
    int drm_fd, 
    drmModeRes* res, 
    drmModeConnector* connector
);

int drm_init(struct drm_platform** plat) {
    int drm_fd = open(CARD_DEVICE_PATH, O_RDWR | O_NONBLOCK);
    if (drm_fd < 0) {
        perror(CARD_DEVICE_PATH);
        return -1;
    }

    drmModeRes *res = drmModeGetResources(drm_fd);
    if (!res) {
        perror("drmModeGetResources");
        return -1;
    }

    // Find first connected connector, then an available CRTC for it.
    uint32_t crtc_id = 0;
    struct drm_connector connector;
    for (int i = 0; i < res->count_connectors && crtc_id == 0; ++i) {
        drmModeConnector *drm_conn = drmModeGetConnector(
            drm_fd, 
            res->connectors[i]
        );
        if (!drm_conn) {
            perror("drmModeGetConnector");
            continue;
        }

        if (drm_conn->connection != DRM_MODE_CONNECTED) {
            goto cleanup;
        }
        if (drm_conn->count_modes == 0) {
            goto cleanup;
        }

        // Use first crtc that works for connector
        crtc_id = find_crtc(drm_fd, res, drm_conn);

        drmModeModeInfo best_mode = drm_conn->modes[0];
        connector.id = drm_conn->connector_id;
        connector.best_mode.width = best_mode.hdisplay;
        connector.best_mode.height = best_mode.vdisplay;
        connector.best_mode.rate = refresh_rate(&best_mode);
        connector.best_mode.info = best_mode;

cleanup:
        drmModeFreeConnector(drm_conn);
    }

	drmModeFreeResources(res);

    if (crtc_id == 0) {
        fprintf(stderr, "no CRTC found\n");
        return -1;
    }

    *plat = malloc(sizeof(struct drm_platform));
    (*plat)->drm_fd = drm_fd;
    (*plat)->crtc_id = crtc_id;
    (*plat)->connector = connector;
    (*plat)->original_crtc_mode = drmModeGetCrtc(drm_fd, crtc_id);

    return 0;
}

void drm_free(struct drm_platform* plat) {
    // Restore old CRTC
    drmModeCrtc* crtc = plat->original_crtc_mode;
    if (crtc) {
        drmModeSetCrtc(
            plat->drm_fd,
            crtc->crtc_id,
            crtc->buffer_id,
            crtc->x,
            crtc->y,
            &(plat->connector.id),
            1,
            &crtc->mode
        );
        drmModeFreeCrtc(crtc);
    }

    close(plat->drm_fd);
    free(plat);
}

int drm_frame_init(struct drm_platform* plat, struct drm_frame** frame) {
    *frame = malloc(sizeof(struct drm_frame));
    if (!*frame) {
        perror("malloc");
        return -1;
    }

    (*frame)->width = plat->connector.best_mode.width;
    (*frame)->height = plat->connector.best_mode.height;

    // Use an ioctl to create a dumb buffer (i.e. non-hardware-accelerated)
    struct drm_mode_create_dumb create = {
        .width = (*frame)->width,
        .height = (*frame)->height,
        .bpp = 32,
    };
    int retcode = drmIoctl(plat->drm_fd, DRM_IOCTL_MODE_CREATE_DUMB, &create);
    if (retcode < 0) {
        perror("DRM_IOCTL_MODE_CREATE_DUMB");
        return -1;
    }

    (*frame)->stride = create.pitch;
    (*frame)->handle = create.handle;
    (*frame)->size = create.size;

    // Set frame buffer pixel format
	uint32_t handles[4] = { (*frame)->handle };
	uint32_t strides[4] = { (*frame)->stride };
	uint32_t offsets[4] = { 0 };

	retcode = drmModeAddFB2(
        plat->drm_fd, 
        (*frame)->width, 
        (*frame)->height, 
        DRM_FORMAT_XRGB8888,
		handles, 
        strides, 
        offsets, 
        &(*frame)->id, 
        0
    );
	if (retcode < 0) {
		perror("drmModeAddFB2");
		goto cleanup_dumb;
	}

    // Map buffer into memory
	struct drm_mode_map_dumb map = { .handle = (*frame)->handle };
	retcode = drmIoctl(plat->drm_fd, DRM_IOCTL_MODE_MAP_DUMB, &map);
	if (retcode < 0) {
		perror("DRM_IOCTL_MODE_MAP_DUMB");
		goto cleanup_frame;
	}

	(*frame)->data = mmap(
        0, 
        (*frame)->size, 
        PROT_READ | PROT_WRITE, 
        MAP_SHARED,
		plat->drm_fd, 
        map.offset
    );
    if (!(*frame)->data) {
        perror("mmap");
        goto cleanup_frame;
    }

	memset((*frame)->data, 0xff, (*frame)->size);

    // Perform modeset
    retcode = drmModeSetCrtc(
        plat->drm_fd,
        plat->crtc_id,
        (*frame)->id,
        0,
        0,
        &(plat->connector.id),
        1,
        &plat->connector.best_mode.info
    );
    if (retcode < 0) {
        perror("drmModeSetCrtc");
        goto cleanup_frame;
    }

    return 0;

cleanup_frame:
    drmModeRmFB(plat->drm_fd, (*frame)->id);
cleanup_dumb:
    struct drm_mode_destroy_dumb destroy = { .handle = (*frame)->handle };
    drmIoctl(plat->drm_fd, DRM_IOCTL_MODE_DESTROY_DUMB, &destroy);
    return -1;
}

void drm_frame_free(struct drm_platform* plat, struct drm_frame* frame) {
    munmap(frame->data, frame->size);
    drmModeRmFB(plat->drm_fd, frame->id);

    struct drm_mode_destroy_dumb destroy = { .handle = frame->handle };
    drmIoctl(plat->drm_fd, DRM_IOCTL_MODE_DESTROY_DUMB, &destroy);

    free(frame);
}

void drm_frame_draw(
    struct drm_frame* frame,
    uint32_t x,
    uint32_t y,
    struct platform_color color
) {
    // Our color format is XRGB8888 (selected above).
    // That means that each component takes 8 bits and the first component is 
    // unused.
    //
    // When laid out in little endian, blue is the component with the lowest
    // address.

    uint8_t* row_start = frame->data + frame->stride * y;
    row_start[x * 4 + 0] = color.blue;
    row_start[x * 4 + 1] = color.green;
    row_start[x * 4 + 2] = color.red;
}

/*
 * Finds the first compatible pair of encoder and CRTC for the given 
 * connection.
 */
static uint32_t find_crtc(
    int drm_fd,
    drmModeRes* res,
    drmModeConnector* conn
) {
    for (int i = 0; i < conn->count_encoders; ++i) {
        drmModeEncoder *enc = drmModeGetEncoder(drm_fd, conn->encoders[i]);
        if (!enc)
            continue;

        for (int i = 0; i < res->count_crtcs; ++i) {
            uint32_t bit = 1 << i;
            // Not compatible
            if ((enc->possible_crtcs & bit) == 0)
                continue;

            drmModeFreeEncoder(enc);
            return res->crtcs[i];
        }

        drmModeFreeEncoder(enc);
    }

    return 0;
}
