#include "gf_priv.h"

int iod_display_query(int fd, int index, int *xres, int *yres, int *refresh, unsigned *sfmt, int *nlayers,
                      int *main_layer)
{
    iod_msg_t msg;
    iod_reply_t reply;
    int err;

    msg.display.index = index;
    err = iod_msg(fd, &msg.hdr, sizeof msg.display, &reply, sizeof reply.display, IOD_DISPLAY_QUERY);
    *xres = reply.display.xres;
    *yres = reply.display.yres;
    *refresh = reply.display.refresh;
    *sfmt = reply.display.sfmt;
    *nlayers = reply.display.nlayers;
    *main_layer = reply.display.main_layer;
    return err;
}

int iod_display_set_layer_order(int fd, int display, int nlayers, const int *order, int wait_idle,
                                int wait_vsync)
{
    iod_layer_order_msg_t *msg;
    int len;
    int err;

    nlayers *= sizeof(int);
    len = sizeof *msg - sizeof msg->order + nlayers;
    if ((msg = malloc(len)) != NULL) {
        msg->display = display;
        msg->wait_idle = wait_idle;
        msg->wait_vsync = wait_vsync;
        memcpy(msg->order, order, nlayers);
        err = iod_msg(fd, &msg->hdr, len, NULL, 0, IOD_DISPLAY_SET_LAYER_ORDER);
        free(msg);
        return err;
    }
    return GF_ERR_MEM;
}
