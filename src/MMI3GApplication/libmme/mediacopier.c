/* cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "mme_client.h"

int mme_mediacopier_cleanup(mme_hdl_t *hdl)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[4];
    } msg;
    MME_HDR(msg.hdr, 79, sizeof(msg));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_mediacopier_get_status(mme_hdl_t *hdl, mme_copy_status_t *info)
{
    mme_copy_status_t st;
    mme_timeout_arm(hdl);
    if (_devctl(hdl->fd, 0xc030054c, &st, sizeof(st), 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    *info = st;
    return 0;
}

int mme_mediacopier_setmode(mme_hdl_t *hdl, int mode)
{
    struct {
        struct mme_msg_hdr hdr;
        int mode;
        int pad[3];
    } msg;
    MME_HDR(msg.hdr, 38, sizeof(msg));
    msg.mode = mode;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_mediacopier_getmode(mme_hdl_t *hdl, int *mode)
{
    union {
        struct {
            struct mme_msg_hdr hdr;
            int pad[4];
        } i;
        int o;
    } msg;
    MME_HDR(msg.i.hdr, 39, sizeof(msg.i));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg.i), &msg, 16) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    *mode = msg.o;
    return 0;
}
