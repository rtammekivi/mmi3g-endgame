/* cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "mme_client.h"

int mme_set_notification_interval(mme_hdl_t *hdl, unsigned x)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[2];
        uint64_t id;
    } msg;
    MME_HDR(msg.hdr, 53, sizeof(msg));
    msg.id = x;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_output_set_permanent(mme_hdl_t *hdl, uint64_t id, int v)
{
    struct {
        struct mme_msg_hdr hdr;
        int v;
        int pad;
        uint64_t id;
    } msg;
    MME_HDR(msg.hdr, 65, sizeof(msg));
    msg.v = v;
    msg.id = id;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_play_set_output_attr(mme_hdl_t *hdl, uint64_t id, mme_output_attr_t *attr)
{
    struct {
        struct mme_msg_hdr hdr;
        uint64_t id;
        mme_output_attr_t attr;
    } msg;
    MME_HDR(msg.hdr, 3, sizeof(msg));
    msg.id = id;
    msg.attr = *attr;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_play_get_output_attr(mme_hdl_t *hdl, uint64_t id, mme_output_attr_t *attr)
{
    union {
        struct {
            struct mme_msg_hdr hdr;
            uint64_t id;
            int pad[6];
        } i;
        mme_output_attr_t o;
    } msg;
    MME_HDR(msg.i.hdr, 4, sizeof(msg.i));
    msg.i.id = id;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg.i), &msg, sizeof(msg.o)) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    *attr = msg.o;
    return 0;
}

int mme_play_attach_output(mme_hdl_t *hdl, int a, int b, uint64_t id)
{
    struct {
        struct mme_msg_hdr hdr;
        int a;
        int pad;
        uint64_t id;
    } msg;
    MME_HDR(msg.hdr, 66, sizeof(msg));
    msg.a = a;
    msg.id = id;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_play_detach_output(mme_hdl_t *hdl, int a, int b, uint64_t id)
{
    struct {
        struct mme_msg_hdr hdr;
        int a;
        int pad;
        uint64_t id;
    } msg;
    MME_HDR(msg.hdr, 67, sizeof(msg));
    msg.a = a;
    msg.id = id;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_setzone(mme_hdl_t *hdl, uint64_t id)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[2];
        uint64_t id;
    } msg;
    MME_HDR(msg.hdr, 68, sizeof(msg));
    msg.id = id;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_getzone(mme_hdl_t *hdl, uint64_t *id)
{
    union {
        struct {
            struct mme_msg_hdr hdr;
            int pad[4];
        } i;
        struct {
            int pad[2];
            uint64_t id;
        } o;
    } msg;
    MME_HDR(msg.i.hdr, 69, sizeof(msg.i));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg.i), &msg, sizeof(msg.o)) == -1) {
        *id = 0;
        mme_timeout_check(hdl);
        return -1;
    }
    *id = msg.o.id;
    return 0;
}

int mme_zone_create(mme_hdl_t *hdl, const char *name, uint64_t *id)
{
    union {
        struct {
            struct mme_msg_hdr hdr;
            char name[100];
            int pad;
        } i;
        struct {
            int pad[2];
            uint64_t id;
        } o;
    } msg;
    if (name == 0 || id == 0 || *name == 0) {
        errno = 22;
        return -1;
    }
    MME_HDR(msg.i.hdr, 70, sizeof(msg.i));
    memcpy(msg.i.name, name, sizeof(msg.i.name));
    msg.i.name[sizeof(msg.i.name) - 1] = 0;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, 108, &msg, sizeof(msg.o)) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    *id = msg.o.id;
    return 0;
}

int mme_zone_delete(mme_hdl_t *hdl, uint64_t id)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[2];
        uint64_t id;
    } msg;
    MME_HDR(msg.hdr, 71, sizeof(msg));
    msg.id = id;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}
