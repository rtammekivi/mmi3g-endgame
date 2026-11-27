/* cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "mme_client.h"

int mme_resync_mediastore(mme_hdl_t *hdl, uint64_t a, int flags, uint64_t b)
{
    struct {
        struct mme_msg_hdr hdr;
        uint64_t a;
        uint64_t b;
        int flags;
        int pad;
    } msg;
    MME_HDR(msg.hdr, 43, sizeof(msg));
    msg.a = a;
    msg.b = b;
    msg.flags = flags | 0x4000;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_delete_mediastores(mme_hdl_t *hdl, int a)
{
    struct {
        struct mme_msg_hdr hdr;
        int a;
        int pad[3];
    } msg;
    MME_HDR(msg.hdr, 94, sizeof(msg));
    msg.a = a;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_sync_cancel(mme_hdl_t *hdl, uint64_t id)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[2];
        uint64_t id;
    } msg;
    MME_HDR(msg.hdr, 42, sizeof(msg));
    msg.id = id;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_sync_suspend(mme_hdl_t *hdl, uint64_t id, int v)
{
    struct {
        struct mme_msg_hdr hdr;
        int v;
        int pad;
        uint64_t id;
    } msg;
    MME_HDR(msg.hdr, 87, sizeof(msg));
    msg.id = id;
    msg.v = v;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_sync_resume(mme_hdl_t *hdl, uint64_t id)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[2];
        uint64_t id;
    } msg;
    MME_HDR(msg.hdr, 88, sizeof(msg));
    msg.id = id;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_charconvert_setup(mme_hdl_t *hdl, const char *name, unsigned type)
{
    struct {
        struct mme_msg_hdr hdr;
        unsigned type;
        int pad;
    } msg;
    iov_t iov[2];
    int len;
    if (type > 1) {
        errno = 22;
        return -1;
    }
    len = strlen(name);
    MME_HDR(msg.hdr, 95, sizeof(msg));
    msg.type = type;
    SETIOV(&iov[0], &msg, 12);
    SETIOV(&iov[1], name, len + 1);
    mme_timeout_arm(hdl);
    if (MsgSendvs(hdl->fd, iov, 2, 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_sync_directed(mme_hdl_t *hdl, uint64_t msid, const char *path, int flags)
{
    union {
        struct {
            struct mme_msg_hdr hdr;
            uint64_t msid;
            int flags;
            int pad;
        } i;
        int o;
    } msg;
    iov_t iov[2];
    char *dir = (char *)path;
    int len;
    if (dir == 0) {
        errno = 22;
        return -1;
    }
    len = strlen(path);
    if (path[0] != '/' || path[len - 1] != '/') {
        dir = alloca(len + 4);
        if (dir == 0)
            return -1;
        if (path[0] != '/') {
            dir[0] = '/';
            dir[1] = 0;
            len++;
        } else
            dir[0] = 0;
        strcat(dir, path);
        if (dir[len - 1] != '/') {
            strcat(dir, slash);
            len++;
        }
    }
    MME_HDR(msg.i.hdr, 59, sizeof(msg.i));
    msg.i.msid = msid;
    msg.i.flags = flags;
    SETIOV(&iov[0], &msg, 20);
    SETIOV(&iov[1], dir, len + 1);
    mme_timeout_arm(hdl);
    if ((len = MsgSendvs(hdl->fd, iov, 2, &msg, sizeof(msg.o))) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return msg.o;
}
