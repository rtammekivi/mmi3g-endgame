#include "gf_priv.h"

#define LAYER_DIRTY_ENABLE 0x0001
#define LAYER_DIRTY_SURFACES 0x0004
#define LAYER_DIRTY_SRC_VIEWPORT 0x0008
#define LAYER_DIRTY_DST_VIEWPORT 0x0010
#define LAYER_DIRTY_BLENDING 0x0020
#define LAYER_DIRTY_CHROMA 0x0040
#define LAYER_DIRTY_BRIGHTNESS 0x0080
#define LAYER_DIRTY_CONTRAST 0x0100
#define LAYER_DIRTY_SATURATION 0x0200
#define LAYER_DIRTY_FILTER 0x0400
#define LAYER_DIRTY_OUTPUTS 0x0800
#define LAYER_DIRTY_HUE 0x1000

int gf_layer_attach(gf_layer_t *player, gf_display_t display, unsigned index, unsigned flags)
{
    gf_layer_t layer;
    gf_dev_t gdev;
    int err = GF_ERR_OK;

    layer = calloc(1, sizeof *layer);
    gdev = display->gdev;
    if (layer == NULL) {
        _gf_dev_set_error(gdev, GF_ERR_MEM);
        return GF_ERR_MEM;
    }
    if (index >= display->info.nlayers)
        goto fail_parm;

    if (flags & GF_LAYER_ATTACH_PASSIVE)
        flags &= ~GF_LAYER_ATTACH_NODEFAULTS;
    else
        err = iod_layer_attach(gdev->fd, display->index, index, flags);
    if (err != GF_ERR_OK)
        goto out;
    if (pthread_mutex_lock(&gdev->mutex) != EOK)
        goto fail_lock;

    layer->display = display;
    layer->index = index;
    if (!(flags & GF_LAYER_ATTACH_NODEFAULTS)) {
        layer->state.enabled = 1;
        layer->state.src_x2 = layer->state.dst_x2 = display->info.xres - 1;
        layer->state.src_y2 = layer->state.dst_y2 = display->info.yres - 1;
        layer->state.dirty = LAYER_DIRTY_ENABLE | LAYER_DIRTY_SRC_VIEWPORT | LAYER_DIRTY_DST_VIEWPORT;
        layer->flags = flags;
    }
    layer->next = display->layers;
    display->layers = layer;
    *player = layer;
    pthread_mutex_unlock(&gdev->mutex);
    goto out;

fail_lock:
    err = GF_ERR_MEM;
    goto out;
fail_parm:
    err = GF_ERR_PARM;
out:
    if (err != GF_ERR_OK) {
        _gf_dev_set_error(gdev, err);
        free(layer);
    }
    return err;
}

void _gf_layer_detach(gf_layer_t layer)
{
    free(layer);
}

void gf_layer_detach(gf_layer_t layer)
{
    gf_display_t display = layer->display;
    gf_dev_t gdev = display->gdev;
    gf_layer_t prev;

    if (!(layer->flags & GF_LAYER_ATTACH_PASSIVE))
        iod_layer_detach(gdev->fd, display->index, layer->index);
    if (pthread_mutex_lock(&gdev->mutex) == EOK) {
        if (layer == display->layers)
            display->layers = layer->next;
        else {
            for (prev = display->layers; prev->next != layer; prev = prev->next)
                ;
            prev->next = layer->next;
        }
        _gf_layer_detach(layer);
        pthread_mutex_unlock(&gdev->mutex);
    }
}

int gf_layer_query(gf_layer_t layer, int index, gf_layer_info_t *info)
{
    gf_dev_t gdev = layer->display->gdev;
    int err;

    if ((err = iod_layer_query(gdev->fd, layer->display->index, layer->index, index, info)) != GF_ERR_OK)
        _gf_dev_set_error(gdev, err);
    return err;
}

void gf_layer_enable(gf_layer_t layer)
{
    layer->state.enabled = 1;
    layer->state.dirty |= LAYER_DIRTY_ENABLE;
}

void gf_layer_disable(gf_layer_t layer)
{
    layer->state.enabled = 0;
    layer->state.dirty |= LAYER_DIRTY_ENABLE;
}

void gf_layer_set_surfaces(gf_layer_t layer, gf_surface_t *surfaces, unsigned count)
{
    unsigned lfmt;
    unsigned i;

    if (_gf_get_disp_format(surfaces[0]->format, NULL, &lfmt) == 0) {
        if (count == 0)
            count = 1;
        else if (count > 4)
            count = 4;
        for (i = 0; i < count; i++)
            layer->state.sids[i] = surfaces[i]->sid;
        layer->state.nsurfaces = count;
        layer->state.layer_format = lfmt;
        layer->state.dirty |= LAYER_DIRTY_SURFACES;
    }
}

void gf_layer_set_src_viewport(gf_layer_t layer, int x1, int y1, int x2, int y2)
{
    int t;

    if (x1 > x2) {
        t = x1;
        x1 = x2;
        x2 = t;
    }
    if (y1 > y2) {
        t = y1;
        y1 = y2;
        y2 = t;
    }
    layer->state.src_x1 = x1;
    layer->state.src_y1 = y1;
    layer->state.src_x2 = x2;
    layer->state.src_y2 = y2;
    layer->state.dirty |= LAYER_DIRTY_SRC_VIEWPORT;
}

void gf_layer_set_dst_viewport(gf_layer_t layer, int x1, int y1, int x2, int y2)
{
    int t;

    if (x1 > x2) {
        t = x1;
        x1 = x2;
        x2 = t;
    }
    if (y1 > y2) {
        t = y1;
        y1 = y2;
        y2 = t;
    }
    layer->state.dst_x1 = x1;
    layer->state.dst_y1 = y1;
    layer->state.dst_x2 = x2;
    layer->state.dst_y2 = y2;
    layer->state.dirty |= LAYER_DIRTY_DST_VIEWPORT;
}

void gf_layer_set_chroma(gf_layer_t layer, const gf_chroma_t *chroma)
{
    layer->state.chroma_mode = chroma->mode;
    layer->state.chroma_color0 = chroma->color0;
    layer->state.chroma_color1 = chroma->color1;
    layer->state.chroma_reserved = chroma->reserved;
    layer->state.dirty |= LAYER_DIRTY_CHROMA;
}

void gf_layer_set_blending(gf_layer_t layer, const gf_alpha_t *alpha)
{
    layer->state.alpha_mode = alpha->mode;
    layer->state.alpha_m1 = alpha->m1;
    layer->state.alpha_m2 = alpha->m2;
    if (alpha->map != NULL)
        layer->state.alpha_map = alpha->map->sid;
    else
        layer->state.alpha_map = -1;
    layer->state.dirty |= LAYER_DIRTY_BLENDING;
}

void gf_layer_set_filter(gf_layer_t layer, unsigned filter)
{
    layer->state.filter_valid = 1;
    switch (filter) {
    case GF_LAYER_FILTER_SMOOTH:
        layer->state.filter = 1;
        break;
    case GF_LAYER_FILTER_SHARP:
    case GF_LAYER_FILTER_NEAREST:
        layer->state.filter = 0;
        break;
    }
    layer->state.dirty |= LAYER_DIRTY_FILTER;
}

void gf_layer_set_brightness(gf_layer_t layer, int brightness)
{
    layer->state.brightness = brightness;
    layer->state.dirty |= LAYER_DIRTY_BRIGHTNESS;
}

void gf_layer_set_contrast(gf_layer_t layer, int contrast)
{
    layer->state.contrast = contrast;
    layer->state.dirty |= LAYER_DIRTY_CONTRAST;
}

void gf_layer_set_saturation(gf_layer_t layer, int saturation)
{
    layer->state.saturation = saturation;
    layer->state.dirty |= LAYER_DIRTY_SATURATION;
}

void gf_layer_set_hue(gf_layer_t layer, int hue)
{
    layer->state.hue = hue;
    layer->state.dirty |= LAYER_DIRTY_HUE;
}

void gf_layer_set_outputs(gf_layer_t layer, unsigned outputs)
{
    layer->state.outputs = outputs;
    layer->state.dirty |= LAYER_DIRTY_OUTPUTS;
}

int gf_layer_update(gf_layer_t layer, unsigned flags)
{
    gf_display_t display = layer->display;
    gf_dev_t gdev = display->gdev;
    gf_layer_state_t *state;
    int err = GF_ERR_OK;

    if (layer->state.dirty) {
        state = &layer->state;
        if ((err = iod_layer_update(gdev->fd, display->index, &layer->index, &state, 1,
                                    !(flags & GF_LAYER_UPDATE_NO_WAIT_IDLE),
                                    !(flags & GF_LAYER_UPDATE_NO_WAIT_VSYNC))) != GF_ERR_OK)
            _gf_dev_set_error(gdev, err);
        layer->state.dirty = 0;
    }
    return err;
}

int gf_layer_update_multi(gf_layer_t *layers, unsigned count, unsigned flags)
{
    int index[IOD_MAX_LAYERS];
    gf_layer_state_t *states[IOD_MAX_LAYERS];
    register gf_display_t display asm("r7") = layers[0]->display;
    gf_dev_t gdev = display->gdev;
    unsigned i;
    int err;

    for (i = 1; i < count; i++) {
        if (layers[i]->display->index != display->index) {
            _gf_dev_set_error(gdev, GF_ERR_PARM);
            return GF_ERR_PARM;
        }
    }
    for (i = 0; i < count; i++) {
        index[i] = layers[i]->index;
        states[i] = &layers[i]->state;
    }
    if ((err = iod_layer_update(gdev->fd, display->index, index, states, count,
                                !(flags & GF_LAYER_UPDATE_NO_WAIT_IDLE),
                                !(flags & GF_LAYER_UPDATE_NO_WAIT_VSYNC))) != GF_ERR_OK)
        _gf_dev_set_error(gdev, err);
    for (i = 0; i < count; i++)
        layers[i]->state.dirty = 0;
    return err;
}

static int eligible(gf_layer_info_t *info, unsigned req, unsigned value)
{
    int fail = 0;
    unsigned red;
    unsigned green;
    unsigned blue;
    unsigned alpha;

    switch (req) {
    case GF_LAYER_REQ_RGB:
        switch (info->format) {
        case GF_FORMAT_PAL8:
        case GF_FORMAT_BGR888:
        case GF_FORMAT_RGB565:
        case GF_FORMAT_BGRA8888:
        case GF_FORMAT_ARGB1555:
            if (value == 0)
                fail = 1;
            break;
        default:
            if (value == -1)
                fail = 1;
            break;
        }
        break;
    case GF_LAYER_REQ_RED_BITS:
    case GF_LAYER_REQ_GREEN_BITS:
    case GF_LAYER_REQ_BLUE_BITS:
    case GF_LAYER_REQ_ALPHA_BITS:
        red = 0;
        green = 0;
        blue = 0;
        alpha = 0;
        switch (info->format) {
        case GF_FORMAT_ARGB1555:
            blue = red = green = 5;
            alpha = 1;
            break;
        case GF_FORMAT_RGB565:
            red = 5;
            green = 6;
            blue = 5;
            break;
        case GF_FORMAT_BGRA8888:
            alpha = 8;
        case GF_FORMAT_BGR888:
            red = green = blue = 8;
            break;
        }
        switch (req) {
        case GF_LAYER_REQ_RED_BITS:
            if (red < value)
                fail = 1;
            break;
        case GF_LAYER_REQ_GREEN_BITS:
            if (green < value)
                fail = 1;
            break;
        case GF_LAYER_REQ_BLUE_BITS:
            if (blue < value)
                fail = 1;
            break;
        case GF_LAYER_REQ_ALPHA_BITS:
            if (alpha < value)
                fail = 1;
            break;
        }
        break;
    default:
        return -1;
    }
    return !fail;
}

int gf_layer_choose_format(gf_layer_t layer, gf_format_t *formats, unsigned max, const gf_layer_format_req_t *reqs)
{
    gf_layer_info_t info;
    const gf_layer_format_req_t *req;
    int index;
    unsigned n;
    int ok;

    for (index = 0, n = 0; n < max && gf_layer_query(layer, index, &info) == GF_ERR_OK; index++) {
        for (req = reqs, ok = 0; req->type != 0; req++)
            if ((ok = eligible(&info, req->type, req->value)) == 0)
                break;
        if (ok)
            formats[n++] = info.format;
    }
    return n;
}
