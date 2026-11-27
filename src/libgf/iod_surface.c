#include "gf_priv.h"

#define IOD_MEM_MAP 0x00000800
#define MAP_ANON 0x00080000
#define MAP_PHYS 0x00010000
#define IOD_MAP_ALIGN_MIN 0x1000

int iod_surface_alloc(gf_dev_t gdev, const int *displays, const int *layers, unsigned nlayers, unsigned hint,
                      gf_surface_t surface, int w, int h, gf_format_t format, unsigned flags, unsigned flags2,
                      int is_driver)
{
    iod_msg_t msg;
    iod_reply_t reply;
    unsigned sfmt;
    unsigned lfmt;
    off64_t offset;
    struct iod_surface_mem *mem;
    unsigned char *ptr;
    unsigned mask;
    unsigned adjust;
    unsigned mapflags;
    size_t size;
    int fd;
    int err;
    int i;

    if (_gf_get_disp_format(format, &sfmt, &lfmt))
        return GF_ERR_PARM;

    memset(&msg, 0, sizeof msg);
    if (layers == NULL) {
        msg.alloc.flags = flags;
        msg.alloc.flags2 = flags2;
        msg.alloc.sfmt = sfmt;
        msg.alloc.w = w;
        msg.alloc.h = h;
        msg.alloc.is_driver = is_driver;
        err = iod_msg(gdev->fd, &msg.hdr, sizeof msg.alloc, &reply, sizeof reply.surface, IOD_SURFACE_ALLOC);
        if (err != GF_ERR_OK)
            return err;
    } else {
        if (nlayers > sizeof msg.alloc_layer.layers / sizeof msg.alloc_layer.layers[0])
            nlayers = sizeof msg.alloc_layer.layers / sizeof msg.alloc_layer.layers[0];
        for (i = 0; i < (int)nlayers; i++) {
            msg.alloc_layer.displays[i] = displays[i];
            msg.alloc_layer.layers[i] = layers[i];
        }
        msg.alloc_layer.flags = flags;
        msg.alloc_layer.flags2 = flags2;
        msg.alloc_layer.lfmt = lfmt;
        msg.alloc_layer.hint = hint;
        msg.alloc_layer.w = w;
        msg.alloc_layer.h = h;
        msg.alloc_layer.is_driver = is_driver;
        msg.alloc_layer.nlayers = nlayers;
        err = iod_msg(gdev->fd, &msg.hdr, sizeof msg.alloc_layer, &reply, sizeof reply.surface,
                      IOD_SURFACE_ALLOC_LAYER);
        if (err != GF_ERR_OK)
            return err;
    }
    asm("" : : "r"(mem));

    surface->server_flags = reply.surface.server_flags;
    surface->sid = reply.surface.sid;
    switch (reply.surface.type) {
    case IOD_SURFACE_SERVER:
        memcpy(&surface->surf, &reply.surface.surf, sizeof surface->surf);
        surface->surf.vidptr = (unsigned char *)gdev->regions[reply.surface.region].ptr + reply.surface.offset;
        break;
    case IOD_SURFACE_SHARED:
        if ((fd = shm_open(reply.shm.name, O_RDWR, 0)) == -1) {
            err = GF_ERR_SHMEM;
            break;
        }
        size = lseek(fd, 0, SEEK_END);
        surface->map = mmap(NULL, size, reply.shm.prot, reply.shm.mapflags | MAP_SHARED, fd, 0);
        if (surface->map == MAP_FAILED)
            err = GF_ERR_SHMEM;
        close(fd);
        if (surface->map == MAP_FAILED)
            break;
        if (mem_offset64(surface->map, NOFD, 1, &offset, NULL) == -1) {
            err = GF_ERR_SHMEM;
            munmap(surface->map, size);
            break;
        }
        surface->surf.vidptr = surface->map;
        mask = reply.shm.align - 1;
        if (offset & ~mask) {
            adjust = (((unsigned)offset + mask) & ~mask) - (unsigned)offset;
            offset += adjust;
            surface->surf.vidptr += adjust;
        }
        surface->surf.paddr = offset;
        surface->surf.offset = offset;
        surface->surf.stride = reply.shm.stride;
        surface->surf.flags = reply.shm.flags;
        surface->surf.width = w;
        surface->surf.height = h;
        surface->surf.pixel_format = reply.shm.pixel_format;
        surface->map_size = size;
        break;
    case IOD_SURFACE_LOCAL:
        mem = &reply.local.mem;
        size = mem->stride * h;
        if ((mem->flags & (DISP_SURFACE_PHYS_CONTIG | DISP_SURFACE_NON_CACHEABLE)) ||
            (mem->mapflags & IOD_MEM_MAP)) {
            mapflags = mem->mapflags | MAP_ANON;
            if (mem->flags & DISP_SURFACE_PHYS_CONTIG)
                mapflags |= MAP_PHYS;
            if (mem->align > IOD_MAP_ALIGN_MIN)
                size += mem->align;
            if (mem->extra > IOD_MAP_ALIGN_MIN)
                size += mem->extra;
            ptr = surface->map = mmap(NULL, size, mem->prot, mapflags, NOFD, 0);
            if (ptr == MAP_FAILED)
                err = GF_ERR_SHMEM;
            else
                surface->map_size = size;
        } else {
            ptr = surface->mem = malloc(mem->align + mem->extra + size);
            if (ptr == NULL)
                err = GF_ERR_MEM;
        }
        if (err == GF_ERR_OK) {
            unsigned pad;

            pad = (unsigned)ptr % mem->align;
            if (pad != 0)
                pad = mem->align - pad;
            if (mem->flags & DISP_SURFACE_PHYS_CONTIG)
                mem_offset64(ptr + pad, NOFD, 1, (off64_t *)&surface->surf.paddr, NULL);
            surface->surf.vidptr = ptr + pad;
            surface->surf.stride = mem->stride;
            surface->surf.flags = mem->flags;
            surface->surf.pixel_format = sfmt;
            surface->surf.width = w;
            surface->surf.height = h;
        }
        break;
    }
    return err;
}

int iod_surface_get_by_sid(gf_dev_t gdev, gf_surface_t surface, gf_sid_t sid)
{
    iod_msg_t msg;
    iod_reply_t reply;
    off64_t offset;
    unsigned mask;
    unsigned adjust;
    size_t size;
    int fd;
    int err;

    memset(&msg, 0, sizeof msg);
    msg.surface.sid = sid;
    if ((err = iod_msg(gdev->fd, &msg.hdr, sizeof msg.surface - sizeof msg.surface.is_driver, &reply,
                       sizeof reply.surface, IOD_SURFACE_GET_BY_SID)) != GF_ERR_OK)
        return err;

    switch (reply.surface.type) {
    case IOD_SURFACE_SERVER:
        surface->sid = sid;
        memcpy(&surface->surf, &reply.surface.surf, sizeof surface->surf);
        surface->surf.vidptr = (unsigned char *)gdev->regions[reply.surface.region].ptr + reply.surface.offset;
        break;
    case IOD_SURFACE_SHARED:
        if ((fd = shm_open(reply.shm.name, O_RDWR, 0)) == -1) {
            err = GF_ERR_SHMEM;
            break;
        }
        size = lseek(fd, 0, SEEK_END);
        surface->map = mmap(NULL, size, reply.shm.prot, reply.shm.mapflags | MAP_SHARED, fd, 0);
        if (surface->map == MAP_FAILED)
            err = GF_ERR_SHMEM;
        close(fd);
        if (surface->map == MAP_FAILED)
            break;
        if (mem_offset64(surface->map, NOFD, 1, &offset, NULL) == -1) {
            err = GF_ERR_SHMEM;
            munmap(surface->map, size);
            break;
        }
        surface->surf.vidptr = surface->map;
        mask = reply.shm.align - 1;
        if (offset & ~mask) {
            adjust = (((unsigned)offset + mask) & ~mask) - (unsigned)offset;
            offset += adjust;
            surface->surf.vidptr += adjust;
        }
        surface->surf.paddr = offset;
        break;
    case IOD_SURFACE_LOCAL:
        surface->surf.flags = DISP_SURFACE_LOCAL;
        break;
    }
    return err;
}

void iod_surface_free(int fd, gf_surface_t surface, int is_driver)
{
    iod_msg_t msg;

    if (surface->map != NULL)
        munmap(surface->map, surface->map_size);
    msg.surface.sid = surface->sid;
    msg.surface.is_driver = is_driver;
    iod_msg(fd, &msg.hdr, sizeof msg.surface, NULL, 0, IOD_SURFACE_FREE);
}
