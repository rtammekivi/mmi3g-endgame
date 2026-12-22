#include <stddef.h>

#include "gf.h"
#include "hblog.h"
#include "img.h"
#include "snapshot.h"

int saveSurface(const char *filename, gf_surface_t surface)
{
    img_t image;
    gf_surface_info_t info;
    img_lib_t library;
    int error;

    gf_surface_get_info(surface, &info);
    image.access = info.vaddr;
    image.stride = info.stride;
    image.w = info.w;
    image.h = info.h;
    image.format = gfFormatToImg(info.format);
    image.flags = 30;
    library = NULL;
    if (img_lib_attach(&library) != 0) {
        hb_error("do_snapshot: img_lib_attach() failed");
        return -1;
    }
    error = img_write_file(library, filename, NULL, &image);
    if (error != 0)
        hb_error("do_snapshot: img_write_file() failed. Error code %d", error);
    img_lib_detach(library);
    return 0;
}
