#include "gf_priv.h"

void *_gf_driver_callback(void *handle, unsigned reason, void *arg)
{
    gf_dev_t gdev = handle;
    gf_surface_t surface;

    switch (reason) {
    case DISP_CALLBACK_WAIT_IDLE:
        iod_wait_idle(gdev->fd);
        break;
    case DISP_CALLBACK_ALLOC_SURFACE:
        if ((surface = calloc(1, GF_SURFACE_SIZE)) == NULL)
            break;
        if (iod_surface_alloc(gdev, NULL, NULL, 0, 0, surface, ((disp_surface_t *)arg)->width,
                              ((disp_surface_t *)arg)->height, _gf_get_format(((disp_surface_t *)arg)->pixel_format),
                              ((disp_surface_t *)arg)->flags, 0, 1) != GF_ERR_OK) {
            free(surface);
            break;
        }
        return surface;
    case DISP_CALLBACK_FREE_SURFACE:
        surface = arg;
        iod_surface_free(gdev->fd, surface, 1);
        free(surface);
        break;
    }
    return NULL;
}
