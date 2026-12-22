#include <stddef.h>

#include "gf.h"
#include "hblog.h"
#include "snapshot.h"
#include "surfacecache.h"

void saveDisplayable(Displayable *displayable, const char *filename, gf_dev_t device, Chip chip)
{
    gf_surface_t surface;
    gf_surface_t copy;
    gf_surface_info_t info;
    gf_surface_info_t copyInfo;
    int x;
    int y;

    if (displayable == NULL)
        return;
    if (filename == NULL)
        return;
    surface = displayable->current != 0 ? displayable->surfaces[1] : displayable->surfaces[0];
    if (chip == CHIP_CARMINE || chip == CHIP_CARMINE24 || chip == CHIP_CARMINE16) {
        gf_surface_get_info(surface, &info);
        if (surfaceCreate(&copy, device, displayable->w, displayable->h, info.format, NULL, 1) != 0) {
            hb_error("gf_surface_create() failed\n");
            copy = NULL;
            return;
        }
        gf_surface_get_info(copy, &copyInfo);
        if (chip == CHIP_CARMINE || chip == CHIP_CARMINE24) {
            unsigned char *src = info.vaddr;
            unsigned char *dst = copyInfo.vaddr;
            for (y = 0; y < info.h; y++) {
                for (x = 0; x < info.w; x++) {
                    dst[x * 4] = src[x * 4 + 1];
                    dst[x * 4 + 1] = src[x * 4 + 2];
                    dst[x * 4 + 2] = src[x * 4 + 3];
                    dst[x * 4 + 3] = src[x * 4];
                }
                src += info.stride;
                dst += info.stride;
            }
        } else {
            unsigned short *src = info.vaddr;
            unsigned short *dst = copyInfo.vaddr;
            for (y = 0; y < info.h; y++) {
                for (x = 0; x < info.w; x++)
                    dst[x] = (src[x] >> 1) | ((src[x] & 1) << 15);
                src += info.stride / 2;
                dst += info.stride / 2;
            }
        }
        saveSurface(filename, copy);
        surfaceFree(copy, 0, 1);
    } else if (surface != NULL) {
        saveSurface(filename, surface);
    }
}

void saveDisplayableAlpha(Displayable *displayable, const char *filename)
{
    gf_surface_t surface;

    if (displayable == NULL)
        return;
    if (filename == NULL)
        return;
    surface = displayable->current != 0 ? displayable->alphaSurfaces[1] : displayable->alphaSurfaces[0];
    if (surface != NULL)
        saveSurface(filename, surface);
}
