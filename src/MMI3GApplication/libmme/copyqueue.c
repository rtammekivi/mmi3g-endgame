/* cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "mme_client.h"

int mme_mediacopier_add(mme_hdl_t *hdl, struct mme_copy_info *arg, const char *s)
{
    struct {
        uint64_t a;
        uint64_t b;
        struct {
            int off;
            int len;
        } str[3];
        int pad[2];
    } msg;
    iov_t iov[4];
    int result;
    int rc;
    if (arg == 0 || s == 0) {
        errno = 22;
        return -1;
    }
    msg.a = arg->a;
    msg.b = arg->b;
    SETIOV(&iov[0], &msg, 40);
    msg.str[0].off = 0;
    if (arg->s1 != 0) {
        msg.str[0].len = strlen(arg->s1) + 1;
        SETIOV(&iov[1], arg->s1, msg.str[0].len);
    } else {
        msg.str[0].len = 1;
        SETIOV(&iov[1], empty, 1);
    }
    msg.str[1].off = msg.str[0].off + msg.str[0].len;
    if (arg->s2 != 0) {
        msg.str[1].len = strlen(arg->s2) + 1;
        SETIOV(&iov[2], arg->s2, msg.str[1].len);
    } else {
        msg.str[1].len = 1;
        SETIOV(&iov[2], empty, 1);
    }
    msg.str[2].off = msg.str[1].off + msg.str[1].len;
    msg.str[2].len = strlen(s) + 1;
    SETIOV(&iov[3], s, msg.str[2].len);
    mme_timeout_arm(hdl);
    if ((rc = devctlv(hdl->fd, 0x80300516, 4, 0, iov, 0, &result)) != 0) {
        errno = rc;
        mme_timeout_check(hdl);
        return -1;
    }
    return result;
}

int mme_mediacopier_remove(mme_hdl_t *hdl, const char *s, int unused)
{
    iov_t iov[2];
    struct {
        int a;
        int b;
    } data;
    int result;
    int n;
    int rc;
    if (s != 0) {
        SETIOV(&iov[0], &data, n = 2);
        SETIOV(&iov[1], s, strlen(s) + 1);
    } else {
        SETIOV(&iov[0], &data, 4);
        n = 1;
    }
    mme_timeout_arm(hdl);
    if ((rc = devctlv(hdl->fd, 0xc008053d, n, 0, iov, 0, &result)) != 0) {
        errno = rc;
        mme_timeout_check(hdl);
        return -1;
    }
    return result;
}

int mme_mediacopier_clear(mme_hdl_t *hdl)
{
    return mme_mediacopier_remove(hdl, all_copyqueue, 0);
}

int mme_mediacopier_enable(mme_hdl_t *hdl, int id)
{
    struct {
        struct mme_msg_hdr hdr;
        int id;
        int pad[3];
    } msg;
    MME_HDR(msg.hdr, 35, sizeof(msg));
    msg.id = id;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_mediacopier_disable(mme_hdl_t *hdl, int id)
{
    struct {
        struct mme_msg_hdr hdr;
        int id;
        int pad[3];
    } msg;
    MME_HDR(msg.hdr, 36, sizeof(msg));
    msg.id = id;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_start_device_detection(mme_hdl_t *hdl)
{
    struct {
        struct mme_msg_hdr hdr;
    } msg;
    MME_HDR(msg.hdr, 40, sizeof(msg));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}
