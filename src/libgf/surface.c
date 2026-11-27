#include "gf_priv.h"

static gf_surface_t _gf_surface_alloc(const gf_palette_t *palette)
{
    unsigned ncolors = palette != NULL ? palette->ncolors : 0;
    gf_surface_t surface;

    if ((surface = calloc(1, ncolors * sizeof(gf_color_t) + GF_SURFACE_SIZE)) != NULL) {
        surface->surf.palette_valid_entries = ncolors;
        if (ncolors != 0 && palette->colors != NULL)
            memcpy(surface->palette, palette->colors, ncolors * sizeof(gf_color_t));
    }
    return surface;
}

static int _gf_surface_link(gf_dev_t gdev, gf_surface_t surface)
{
    int err = -1;

    if (pthread_mutex_lock(&gdev->mutex) == EOK) {
        err = 0;
        if ((surface->next = gdev->surfaces) != NULL)
            surface->next->prev = surface;
        gdev->surfaces = surface;
        pthread_mutex_unlock(&gdev->mutex);
        surface->gdev = gdev;
    }
    return err;
}

int gf_surface_create(gf_surface_t *psurface, gf_dev_t gdev, int w, int h, gf_format_t format,
                      const gf_palette_t *palette, unsigned flags)
{
    unsigned sfmt;
    disp_draw_corefuncs_t *hw;
    disp_draw_corefuncs_t *sw;
    gf_surface_t surface;
    unsigned sflags = 0;
    unsigned sflags2 = 0;
    int err;

    if (_gf_get_disp_format(format, &sfmt, NULL))
        return GF_ERR_PARM;
    if ((err = _gf_dev_get_corefuncs(gdev, sfmt, &hw, &sw)) != GF_ERR_OK) {
        if (flags & GF_SURFACE_CREATE_CPU_FAST_ACCESS) {
            _gf_dev_set_error(gdev, err);
            return err;
        }
        hw = sw = NULL;
    }

    if ((flags & GF_SURFACE_CREATE_CPU_LINEAR_ACCESSIBLE) && (gdev->adapter.caps & DISP_ADAPTER_CAP_LINEAR_ACCESS))
        sflags |= DISP_SURFACE_CPU_LINEAR_READABLE | DISP_SURFACE_CPU_LINEAR_WRITEABLE;
    if (flags & GF_SURFACE_CREATE_2D_ACCESSIBLE)
        sflags |= DISP_SURFACE_2D_READABLE | DISP_SURFACE_2D_WRITEABLE;
    if (flags & GF_SURFACE_CREATE_PHYS_CONTIG)
        sflags |= DISP_SURFACE_PHYS_CONTIG;
    if (flags & GF_SURFACE_CREATE_3D_ACCESSIBLE)
        sflags |= DISP_SURFACE_3D_TARGETABLE;
    if (flags & GF_SURFACE_CREATE_SHAREABLE)
        sflags2 |= 1;

    if ((surface = _gf_surface_alloc(palette)) == NULL)
        goto fail_mem;
    if ((err = iod_surface_alloc(gdev, NULL, NULL, 0, 0, surface, w, h, format, sflags, sflags2, 0)) != GF_ERR_OK)
        goto fail_free;

    if (hw != NULL) {
        surface->corefuncs_sw = sw;
        if (surface->surf.flags & DISP_SURFACE_2D_TARGETABLE) {
            surface->corefuncs = hw;
            surface->contextfuncs = &gdev->contextfuncs;
        } else {
            surface->corefuncs = sw;
            surface->contextfuncs = &gdev->contextfuncs_sw;
        }
    }
    if (_gf_surface_link(gdev, surface) != 0)
        goto fail_link;

    if (format & GF_FORMAT_ENDIAN_MASK) {
        format &= ~GF_FORMAT_ENDIAN_MASK;
        format |= (surface->surf.flags & DISP_SURFACE_BYTES_REVERSED) ? GF_FORMAT_PKBE : GF_FORMAT_PKLE;
    }
    surface->format = format;
    *psurface = surface;
    return GF_ERR_OK;

fail_link:
    err = GF_ERR_MEM;
    iod_surface_free(gdev->fd, surface, 0);
fail_free:
    free(surface);
    goto fail;
fail_mem:
    err = GF_ERR_MEM;
fail:
    _gf_dev_set_error(gdev, err);
    return err;
}

int gf_surface_create_layer(gf_surface_t *psurface, gf_layer_t *layers, int nlayers, unsigned hint, int w, int h,
                            gf_format_t format, const gf_palette_t *palette, unsigned flags)
{
    int displays[IOD_MAX_LAYERS];
    int layer_index[IOD_MAX_LAYERS];
    disp_draw_corefuncs_t *hw;
    disp_draw_corefuncs_t *sw;
    gf_dev_t gdev = layers[0]->display->gdev;
    gf_surface_t surface;
    unsigned sflags;
    unsigned sflags2;
    int err;
    int i;

    if (nlayers > IOD_MAX_LAYERS)
        nlayers = IOD_MAX_LAYERS;
    for (i = 0; i < nlayers; i++) {
        displays[i] = layers[i]->display->index;
        layer_index[i] = layers[i]->index;
    }

    if ((surface = _gf_surface_alloc(palette)) == NULL)
        goto fail_mem;

    sflags = 0;
    sflags2 = 0;
    if ((flags & GF_SURFACE_CREATE_CPU_LINEAR_ACCESSIBLE) && (gdev->adapter.caps & DISP_ADAPTER_CAP_LINEAR_ACCESS))
        sflags |= DISP_SURFACE_CPU_LINEAR_READABLE | DISP_SURFACE_CPU_LINEAR_WRITEABLE;
    if (flags & GF_SURFACE_CREATE_2D_ACCESSIBLE)
        sflags |= DISP_SURFACE_2D_READABLE | DISP_SURFACE_2D_WRITEABLE;
    if (flags & GF_SURFACE_CREATE_PHYS_CONTIG)
        sflags |= DISP_SURFACE_PHYS_CONTIG;
    if (flags & GF_SURFACE_CREATE_3D_ACCESSIBLE)
        sflags |= DISP_SURFACE_3D_TARGETABLE;
    if (flags & GF_SURFACE_CREATE_SHAREABLE)
        sflags2 |= 1;

    if ((err = iod_surface_alloc(gdev, displays, layer_index, nlayers, hint, surface, w, h, format, sflags, sflags2,
                                 0)) != GF_ERR_OK)
        goto fail_free;

    sw = hw = NULL;
    if ((err = _gf_dev_get_corefuncs(gdev, surface->surf.pixel_format, &hw, &sw)) != GF_ERR_OK &&
        (flags & GF_SURFACE_CREATE_CPU_FAST_ACCESS))
        goto fail_server;

    if (hw != NULL) {
        surface->corefuncs_sw = sw;
        if (surface->surf.flags & DISP_SURFACE_2D_TARGETABLE) {
            surface->corefuncs = hw;
            surface->contextfuncs = &gdev->contextfuncs;
        } else {
            surface->corefuncs = sw;
            surface->contextfuncs = &gdev->contextfuncs_sw;
        }
    }
    if (_gf_surface_link(gdev, surface) != 0)
        goto fail_link;

    if (format & GF_FORMAT_ENDIAN_MASK) {
        format &= ~GF_FORMAT_ENDIAN_MASK;
        format |= (surface->surf.flags & DISP_SURFACE_BYTES_REVERSED) ? GF_FORMAT_PKBE : GF_FORMAT_PKLE;
    }
    surface->format = format;
    *psurface = surface;
    return GF_ERR_OK;

fail_link:
    err = GF_ERR_MEM;
fail_server:
    iod_surface_free(gdev->fd, surface, 0);
fail_free:
    free(surface);
    goto fail;
fail_mem:
    err = GF_ERR_MEM;
fail:
    _gf_dev_set_error(gdev, err);
    return err;
}

int gf_surface_attach(gf_surface_t *psurface, gf_dev_t gdev, int w, int h, int stride, gf_format_t format,
                      const gf_palette_t *palette, void *vaddr, unsigned flags)
{
    unsigned sfmt;
    disp_draw_corefuncs_t *hw;
    disp_draw_corefuncs_t *sw;
    gf_surface_t surface;
    disp_surface_t *surf;
    int err;

    if (_gf_get_disp_format(format, &sfmt, NULL) || (format & GF_FORMAT_ENDIAN_MASK) == GF_FORMAT_ENDIAN_MASK) {
        _gf_dev_set_error(gdev, GF_ERR_PARM);
        return GF_ERR_PARM;
    }
    if ((err = _gf_dev_get_corefuncs(gdev, sfmt, &hw, &sw)) != GF_ERR_OK) {
        if (flags & GF_SURFACE_CREATE_CPU_FAST_ACCESS) {
            _gf_dev_set_error(gdev, err);
            return err;
        }
        hw = sw = NULL;
    }

    if ((surface = _gf_surface_alloc(palette)) == NULL)
        goto fail_mem;
    surf = &surface->surf;
    surface->sid = -1;
    surf->size = sizeof(disp_surface_t);
    surf->pixel_format = sfmt;
    surf->vidptr = vaddr;
    surf->stride = stride;
    surf->flags = DISP_SURFACE_LOCAL | DISP_SURFACE_2D_READABLE | DISP_SURFACE_2D_WRITEABLE;
    if ((format & GF_FORMAT_ENDIAN_MASK) == GF_FORMAT_PKBE)
        surf->flags |= DISP_SURFACE_BYTES_REVERSED;
    surf->width = w;
    surf->height = h;
    surf->adapter = &gdev->adapter;
    if (sw != NULL) {
        surface->corefuncs_sw = sw;
        surface->corefuncs = sw;
        surface->contextfuncs = &gdev->contextfuncs_sw;
    }
    if (_gf_surface_link(gdev, surface) != 0)
        goto fail_link;

    surface->format = format;
    *psurface = surface;
    return GF_ERR_OK;

fail_link:
    err = GF_ERR_MEM;
    free(surface);
    goto fail;
fail_mem:
    err = GF_ERR_MEM;
fail:
    _gf_dev_set_error(gdev, err);
    return err;
}

int gf_surface_reattach(gf_surface_t surface, int w, int h, int stride, const gf_palette_t *palette, void *vaddr)
{
    disp_surface_t *surf = &surface->surf;

    if (palette != NULL) {
        if (surf->palette_valid_entries != palette->ncolors || palette->colors == NULL)
            return GF_ERR_PARM;
        memcpy(surface->palette, palette->colors, palette->ncolors * sizeof(gf_color_t));
    }
    surf->width = w;
    surf->height = h;
    surf->stride = stride;
    surf->vidptr = vaddr;
    return GF_ERR_OK;
}

int gf_surface_attach_by_sid(gf_surface_t *psurface, gf_dev_t gdev, gf_sid_t sid)
{
    disp_draw_corefuncs_t *hw;
    disp_draw_corefuncs_t *sw;
    gf_surface_t surface;
    int err;

    if ((surface = calloc(1, GF_SURFACE_SIZE)) == NULL)
        goto fail_mem;
    if ((err = iod_surface_get_by_sid(gdev, surface, sid)) != GF_ERR_OK)
        goto fail_free;

    if (_gf_dev_get_corefuncs(gdev, surface->surf.pixel_format, &hw, &sw) == GF_ERR_OK) {
        surface->corefuncs_sw = sw;
        if (surface->surf.flags & DISP_SURFACE_2D_TARGETABLE) {
            surface->corefuncs = hw;
            surface->contextfuncs = &gdev->contextfuncs;
        } else {
            surface->corefuncs = sw;
            surface->contextfuncs = &gdev->contextfuncs_sw;
        }
    }
    if (_gf_surface_link(gdev, surface) != 0)
        goto fail_free;

    surface->format = _gf_get_format(surface->surf.pixel_format);
    if (surface->format == GF_FORMAT_PAL8 && surface->surf.palette_valid_entries == 0)
        surface->format = GF_FORMAT_BYTE;
    else if (surface->format & GF_FORMAT_ENDIAN_MASK) {
        surface->format &= ~GF_FORMAT_ENDIAN_MASK;
        surface->format |= (surface->surf.flags & DISP_SURFACE_BYTES_REVERSED) ? GF_FORMAT_PKBE : GF_FORMAT_PKLE;
    }
    *psurface = surface;
    return GF_ERR_OK;

fail_free:
    free(surface);
    goto fail;
fail_mem:
    err = GF_ERR_MEM;
fail:
    _gf_dev_set_error(gdev, err);
    return err;
}

gf_surface_info_t *gf_surface_get_info(gf_surface_t surface, gf_surface_info_t *info)
{
    info->sid = surface->sid;
    info->w = surface->surf.width;
    info->h = surface->surf.height;
    info->format = surface->format;
    info->stride = surface->surf.stride;
    info->vaddr = surface->surf.vidptr;
    info->paddr = surface->surf.paddr;
    info->flags = surface->surf.flags;
    if (surface->format & GF_FORMAT_PALETTE) {
        info->ncolors = surface->surf.palette_valid_entries;
        info->palette = surface->palette;
    } else {
        info->ncolors = 0;
        info->palette = NULL;
    }
    if (surface->corefuncs == NULL)
        info->flags &= ~GF_SURFACE_2D_ACCELERATED;
    return info;
}

void _gf_surface_free(gf_surface_t surface)
{
    if (surface->sid != -1)
        iod_surface_free(surface->gdev->fd, surface, 0);
    if (surface->mem != NULL)
        free(surface->mem);
    if (surface->priv != NULL)
        free(surface->priv);
    free(surface);
}

void gf_surface_free(gf_surface_t surface)
{
    gf_dev_t gdev = surface->gdev;

    if (pthread_mutex_lock(&gdev->mutex) == EOK) {
        if (surface->prev != NULL)
            surface->prev->next = surface->next;
        else
            surface->gdev->surfaces = surface->next;
        if (surface->next != NULL)
            surface->next->prev = surface->prev;
        pthread_mutex_unlock(&gdev->mutex);
        _gf_surface_free(surface);
    }
}

void gf_surface_init_array(gf_surface_t surface)
{
    unsigned bpp = surface->surf.stride / surface->surf.width;
    unsigned char ***rows;
    int i;
    int j;

    if ((rows = malloc(surface->surf.height * sizeof *rows)) != NULL) {
        for (i = 0; i < surface->surf.height; i++) {
            if ((rows[i] = malloc(surface->surf.width * sizeof **rows)) == NULL) {
                for (j = 0; j < i; j++)
                    free(rows[j]);
                free(rows);
                rows = NULL;
                break;
            }
            for (j = 0; j < surface->surf.width; j++)
                rows[i][j] = surface->surf.vidptr + (surface->surf.stride * i + j * bpp);
        }
        surface->surf.rows = rows;
    }
}

int gf_surface_sidlist(gf_dev_t gdev, gf_sid_t *list)
{
    iod_msg_t msg;
    iod_reply_t reply;
    int start = 0;
    int count = 0;
    int err;

    if (list == NULL) {
        msg.sidlist.start = -1;
        if ((err = iod_msg(gdev->fd, &msg.hdr, sizeof msg.sidlist, &reply, sizeof reply.sidlist,
                           IOD_SURFACE_SIDLIST)) == GF_ERR_OK)
            count = reply.sidlist.count;
    } else {
        do {
            msg.sidlist.start = start;
            if ((err = iod_msg(gdev->fd, &msg.hdr, sizeof msg.sidlist, &reply, sizeof reply.sidlist,
                               IOD_SURFACE_SIDLIST)) == GF_ERR_OK) {
                if (list != NULL)
                    memcpy(list + count, reply.sidlist.sids, reply.sidlist.count * sizeof(gf_sid_t));
                count += reply.sidlist.count;
                start += reply.sidlist.next;
            }
        } while (err == GF_ERR_OK);
    }
    return count;
}
