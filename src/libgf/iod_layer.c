#include "gf_priv.h"

int iod_layer_attach(int fd, int display, int layer, unsigned flags)
{
    iod_msg_t msg;

    msg.layer_attach.display = display;
    msg.layer_attach.layer = layer;
    msg.layer_attach.exclusive = flags & GF_LAYER_ATTACH_EXCLUSIVE;
    msg.layer_attach.defaults = !(flags & GF_LAYER_ATTACH_NODEFAULTS);
    return iod_msg(fd, &msg.hdr, sizeof msg.layer_attach, NULL, 0, IOD_LAYER_ATTACH);
}

int iod_layer_detach(int fd, int display, int layer)
{
    iod_msg_t msg;

    msg.layer.display = display;
    msg.layer.layer = layer;
    return iod_msg(fd, &msg.hdr, sizeof msg.layer - sizeof msg.layer.index, NULL, 0, IOD_LAYER_DETACH);
}

int iod_layer_query(int fd, int display, int layer, int index, gf_layer_info_t *info)
{
    iod_msg_t msg;
    iod_reply_t reply;
    int err;

    msg.layer.display = display;
    msg.layer.layer = layer;
    msg.layer.index = index;
    if ((err = iod_msg(fd, &msg.hdr, sizeof msg.layer, &reply, sizeof reply.layer, IOD_LAYER_QUERY)) != GF_ERR_OK)
        return err;

    info->format = _gf_get_format(reply.layer.sfmt);
    info->caps = reply.layer.caps;
    info->src_width_min = reply.layer.src_width_min;
    info->src_width_max = reply.layer.src_width_max;
    info->scaling = reply.layer.scaling;
    info->src_height_min = reply.layer.src_height_min;
    info->src_height_max = reply.layer.src_height_max;
    info->dst_width_min = reply.layer.dst_width_min;
    info->dst_width_max = reply.layer.dst_width_max;
    info->dst_height_min = reply.layer.dst_height_min;
    info->alpha_caps = reply.layer.alpha_caps;
    info->dst_height_max = reply.layer.dst_height_max;
    info->chroma_caps = reply.layer.chroma_caps;
    info->alpha_modes = reply.layer.alpha_modes;
    info->chroma_modes = reply.layer.chroma_modes;
    info->brightness = reply.layer.brightness;
    info->contrast = reply.layer.contrast;
    info->saturation = reply.layer.saturation;
    info->hue = reply.layer.hue;
    info->filter = reply.layer.filter;
    return GF_ERR_OK;
}

int iod_layer_update(int fd, int display, const int *layers, gf_layer_state_t **states, unsigned n,
                     int wait_idle, int wait_vsync)
{
    iod_layer_update_msg_t *msg;
    int *index;
    gf_layer_state_t *state;
    int len = n * (sizeof(int) + sizeof(gf_layer_state_t)) + sizeof *msg - sizeof msg->layers;
    int err;

    if ((msg = malloc(len)) != NULL) {
        index = msg->layers;
        state = (gf_layer_state_t *)(index + n);
        msg->display = display;
        msg->wait_idle = wait_idle;
        msg->wait_vsync = wait_vsync;
        msg->nlayers = n;
        while (n--) {
            index[n] = layers[n];
            state[n] = *states[n];
        }
        err = iod_msg(fd, &msg->hdr, len, NULL, 0, IOD_LAYER_UPDATE);
        free(msg);
        return err;
    }
    return GF_ERR_MEM;
}
