#include "gf_priv.h"

int gf_display_query(gf_dev_t gdev, unsigned index, gf_display_info_t *info)
{
    int xres;
    int yres;
    int refresh;
    unsigned sfmt;
    int nlayers;
    int main_layer;
    int err;

    if (index >= gdev->info.ndisplays)
        return GF_ERR_PARM;
    memset(info, 0, sizeof *info);
    if ((err = iod_display_query(gdev->fd, index, &xres, &yres, &refresh, &sfmt, &nlayers, &main_layer)) !=
            GF_ERR_OK ||
        xres <= 0)
        return err;
    info->nlayers = nlayers;
    info->main_layer_index = main_layer;
    info->xres = xres;
    info->yres = yres;
    info->refresh = refresh;
    info->format = _gf_get_format(sfmt);
    return GF_ERR_OK;
}

int gf_display_attach(gf_display_t *pdisplay, gf_dev_t gdev, unsigned index, gf_display_info_t *info)
{
    gf_display_t display;
    int err;

    if (index >= gdev->info.ndisplays)
        goto fail_parm;
    if ((display = calloc(1, sizeof *display)) == NULL)
        goto fail_mem;
    if ((err = gf_display_query(gdev, index, &display->info)) != GF_ERR_OK || display->info.xres == 0)
        goto fail_display;
    if (pthread_mutex_lock(&gdev->mutex) != EOK)
        goto fail_lock;

    display->index = index;
    display->gdev = gdev;
    display->next = gdev->displays;
    gdev->displays = display;
    if (info != NULL)
        *info = display->info;
    *pdisplay = display;
    err = GF_ERR_OK;
    pthread_mutex_unlock(&gdev->mutex);
    goto out;

fail_lock:
    free(display);
fail_mem:
    err = GF_ERR_MEM;
    goto out;
fail_display:
    free(display);
    err = GF_ERR_DISPLAY;
    goto out;
fail_parm:
    err = GF_ERR_PARM;
out:
    if (err != GF_ERR_OK)
        _gf_dev_set_error(gdev, err);
    return err;
}

void _gf_display_detach(gf_display_t display)
{
    gf_layer_t layer;

    while ((layer = display->layers) != NULL) {
        display->layers = layer->next;
        _gf_layer_detach(layer);
    }
    free(display);
}

void gf_display_detach(gf_display_t display)
{
    gf_dev_t gdev = display->gdev;
    gf_display_t prev;

    if (pthread_mutex_lock(&gdev->mutex) == EOK) {
        if (display == gdev->displays)
            gdev->displays = display->next;
        else {
            for (prev = gdev->displays; prev->next != display; prev = prev->next)
                ;
            prev->next = display->next;
        }
        _gf_display_detach(display);
        pthread_mutex_unlock(&gdev->mutex);
    }
}

int gf_display_set_layer_order(gf_display_t display, const int *order, unsigned flags)
{
    gf_dev_t gdev = display->gdev;
    int err;

    if ((err = iod_display_set_layer_order(gdev->fd, display->index, display->info.nlayers, order,
                                           !(flags & GF_DISPLAY_LAYER_ORDER_NO_WAIT_IDLE),
                                           !(flags & GF_DISPLAY_LAYER_ORDER_NO_WAIT_VSYNC))) != GF_ERR_OK)
        _gf_dev_set_error(gdev, err);
    return err;
}

int gf_display_set_dpms(gf_display_t display, int mode)
{
    iod_msg_t msg;
    int err;

    msg.dpms.display = display->index;
    msg.dpms.mode = mode;
    if ((err = iod_msg(display->gdev->fd, &msg.hdr, sizeof msg.dpms, NULL, 0, IOD_DISPLAY_SET_DPMS)) != GF_ERR_OK)
        _gf_dev_set_error(display->gdev, err);
    return err;
}

int gf_display_snapshot(gf_display_t display, int layer, int x1, int y1, int x2, int y2, gf_surface_t surface)
{
    iod_msg_t msg;
    int err;

    msg.snapshot.display = display->index;
    msg.snapshot.layer = layer;
    msg.snapshot.sid = surface->sid;
    msg.snapshot.x1 = x1;
    msg.snapshot.y1 = y1;
    msg.snapshot.x2 = x2;
    msg.snapshot.y2 = y2;
    if ((err = iod_msg(display->gdev->fd, &msg.hdr, sizeof msg.snapshot, NULL, 0, IOD_DISPLAY_SNAPSHOT)) != GF_ERR_OK)
        _gf_dev_set_error(display->gdev, err);
    return err;
}

int gf_display_query_mode(gf_display_t display, int mode, gf_modeinfo_t *info)
{
    iod_msg_t msg;
    iod_reply_t reply;
    int err;
    int i;

    msg.query_mode.mode = mode;
    msg.query_mode.display = display->index;
    if ((err = iod_msg(display->gdev->fd, &msg.hdr, sizeof msg.query_mode, &reply, sizeof reply.mode,
                       IOD_DISPLAY_QUERY_MODE)) != GF_ERR_OK)
        _gf_dev_set_error(display->gdev, err);
    else {
        info->yres = reply.mode.yres;
        info->refresh = reply.mode.refresh;
        info->xres = reply.mode.xres;
        for (i = 0; i < 6; i++)
            info->timing[i] = reply.mode.timing[i];
        info->flags = 0;
        info->format = _gf_get_format(reply.mode.sfmt);
    }
    return err;
}

int gf_display_set_mode(gf_display_t display, int xres, int yres, int refresh, gf_format_t format, unsigned flags)
{
    iod_msg_t msg;
    unsigned sfmt;
    unsigned lfmt;
    int err;

    if (_gf_get_disp_format(format, &sfmt, &lfmt))
        return GF_ERR_NOSUPPORT;
    msg.set_mode.xres = xres;
    msg.set_mode.yres = yres;
    msg.set_mode.refresh = refresh;
    msg.set_mode.sfmt = sfmt;
    msg.set_mode.flags = flags;
    msg.set_mode.display = display->index;
    if ((err = iod_msg(display->gdev->fd, &msg.hdr, sizeof msg.set_mode, NULL, 0, IOD_DISPLAY_SET_MODE)) != GF_ERR_OK)
        _gf_dev_set_error(display->gdev, err);
    return err;
}
