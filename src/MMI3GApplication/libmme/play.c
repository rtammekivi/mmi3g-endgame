/* cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "mme_client.h"

int mme_play(mme_hdl_t *hdl, uint64_t fid)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[2];
        uint64_t fid;
    } msg;
    MME_HDR(msg.hdr, 1, sizeof(msg));
    msg.fid = fid;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_play_file(mme_hdl_t *hdl, uint64_t msid, const char *path)
{
    iov_t iov[2];
    struct {
        struct mme_msg_hdr hdr;
        uint64_t msid;
    } msg;
    MME_HDR(msg.hdr, 85, sizeof(msg));
    msg.msid = msid;
    SETIOV(&iov[0], &msg, sizeof(msg));
    SETIOV(&iov[1], path, strlen(path) + 1);
    mme_timeout_arm(hdl);
    if (MsgSendv(hdl->fd, iov, 2, 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_setrandom(mme_hdl_t *hdl, int mode)
{
    struct {
        struct mme_msg_hdr hdr;
        int mode;
        int pad[3];
    } msg;
    MME_HDR(msg.hdr, 12, sizeof(msg));
    msg.mode = mode;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_getrandom(mme_hdl_t *hdl)
{
    union {
        struct {
            struct mme_msg_hdr hdr;
            int pad[4];
        } i;
        int o;
    } msg;
    MME_HDR(msg.i.hdr, 14, sizeof(msg.i));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg.i), &msg, 16) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return msg.o;
}

int mme_setrepeat(mme_hdl_t *hdl, int mode)
{
    struct {
        struct mme_msg_hdr hdr;
        int mode;
        int pad[3];
    } msg;
    MME_HDR(msg.hdr, 13, sizeof(msg));
    msg.mode = mode;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_getrepeat(mme_hdl_t *hdl)
{
    union {
        struct {
            struct mme_msg_hdr hdr;
            int pad[4];
        } i;
        int o;
    } msg;
    MME_HDR(msg.i.hdr, 15, sizeof(msg.i));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg.i), &msg, 16) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return msg.o;
}

int mme_stop(mme_hdl_t *hdl)
{
    struct {
        struct mme_msg_hdr hdr;
    } msg;
    MME_HDR(msg.hdr, 2, sizeof(msg));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_next(mme_hdl_t *hdl)
{
    struct {
        struct mme_msg_hdr hdr;
    } msg;
    MME_HDR(msg.hdr, 10, sizeof(msg));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_prev(mme_hdl_t *hdl)
{
    struct {
        struct mme_msg_hdr hdr;
    } msg;
    MME_HDR(msg.hdr, 11, sizeof(msg));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_setscanmode(mme_hdl_t *hdl, uint64_t time)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[2];
        uint64_t time;
    } msg;
    MME_HDR(msg.hdr, 21, sizeof(msg));
    msg.time = time;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_getscanmode(mme_hdl_t *hdl, uint64_t *time)
{
    union {
        struct {
            struct mme_msg_hdr hdr;
            int pad[4];
        } i;
        struct {
            int pad[2];
            uint64_t time;
        } o;
    } msg;
    MME_HDR(msg.i.hdr, 22, sizeof(msg.i));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg.i), &msg, sizeof(msg.o)) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    *time = msg.o.time;
    return 0;
}

int mme_play_set_speed(mme_hdl_t *hdl, int speed)
{
    struct {
        struct mme_msg_hdr hdr;
        int speed;
        int pad[3];
    } msg;
    MME_HDR(msg.hdr, 5, sizeof(msg));
    msg.speed = speed;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_play_get_speed(mme_hdl_t *hdl, int *speed)
{
    union {
        struct {
            struct mme_msg_hdr hdr;
            int pad[4];
        } i;
        int o;
    } msg;
    MME_HDR(msg.i.hdr, 6, sizeof(msg.i));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg.i), &msg, 16) == -1) {
        mme_timeout_check(hdl);
        *speed = 0;
        return -1;
    }
    *speed = msg.o;
    return 0;
}

int mme_unsupported1(void)
{
    errno = 89;
    return -1;
}

int mme_unsupported2(void)
{
    errno = 89;
    return -1;
}

int mme_seektotime(mme_hdl_t *hdl, uint64_t time)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[2];
        uint64_t time;
    } msg;
    MME_HDR(msg.hdr, 9, sizeof(msg));
    msg.time = time;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_get_event(mme_hdl_t *hdl, mme_event_t *status)
{
    mme_event_t st;
    mme_timeout_arm(hdl);
    if (_devctl(hdl->fd, 0xc058050f, &st, sizeof(st), 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    *status = st;
    return 0;
}

int mme_play_get_status(mme_hdl_t *hdl, mme_play_status_t *info)
{
    mme_play_status_t st;
    mme_timeout_arm(hdl);
    if (_devctl(hdl->fd, 0xc020054b, &st, sizeof(st), 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    *info = st;
    return 0;
}
