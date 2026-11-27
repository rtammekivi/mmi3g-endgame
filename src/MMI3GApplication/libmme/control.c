/* cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "mme_client.h"

int mme_play_get_info(mme_hdl_t *hdl, mme_play_info_t *info)
{
    union {
        struct {
            struct mme_msg_hdr hdr;
        } i;
        mme_play_info_t o;
    } msg;
    MME_HDR(msg.i.hdr, 8, sizeof(msg));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg.i), &msg, sizeof(msg.o)) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    *info = msg.o;
    return 0;
}

int mme_setautopause(mme_hdl_t *hdl, char enable)
{
    struct {
        struct mme_msg_hdr hdr;
        int enable;
        int pad[3];
    } msg;
    MME_HDR(msg.hdr, 30, sizeof(msg));
    if (enable)
        msg.enable = 1;
    else
        msg.enable = 0;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_getautopause(mme_hdl_t *hdl)
{
    union {
        struct {
            struct mme_msg_hdr hdr;
            int pad[4];
        } i;
        int o;
    } msg;
    MME_HDR(msg.i.hdr, 31, sizeof(msg.i));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg.i), &msg, 16) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return msg.o;
}

int mme_trksession_save_state(mme_hdl_t *hdl)
{
    struct {
        struct mme_msg_hdr hdr;
    } msg;
    MME_HDR(msg.hdr, 54, sizeof(msg));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_trksession_resume_state(mme_hdl_t *hdl)
{
    struct {
        struct mme_msg_hdr hdr;
    } msg;
    MME_HDR(msg.hdr, 55, sizeof(msg));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_trksession_set_msid(mme_hdl_t *hdl, uint64_t msid)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[2];
        uint64_t msid;
    } msg;
    MME_HDR(msg.hdr, 56, sizeof(msg));
    msg.msid = msid;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_play_resume_msid(mme_hdl_t *hdl, uint64_t msid)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[2];
        uint64_t msid;
    } msg;
    MME_HDR(msg.hdr, 57, sizeof(msg));
    msg.msid = msid;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_button(mme_hdl_t *hdl, int button)
{
    struct {
        struct mme_msg_hdr hdr;
        int button;
        int pad[3];
    } msg;
    MME_HDR(msg.hdr, 18, sizeof(msg));
    msg.button = button;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_trksessionview_update(mme_hdl_t *hdl)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[4];
    } msg;
    MME_HDR(msg.hdr, 78, sizeof(msg));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_setpriorityfolder(mme_hdl_t *hdl, uint64_t folderid)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[2];
        uint64_t folderid;
    } msg;
    MME_HDR(msg.hdr, 28, sizeof(msg));
    msg.folderid = folderid;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}
