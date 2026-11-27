/* cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "mme_client.h"

int mme_sync_file(mme_hdl_t *hdl, uint64_t msid, uint64_t fid, const char *path)
{
    union {
        struct {
            struct mme_msg_hdr hdr;
            uint64_t msid;
            uint64_t fid;
        } i;
        int o;
    } msg;
    iov_t iov[2];
    int n = 1;
    if (msid == 0) {
        if (fid == 0 || path == 0) {
            errno = 22;
            return -1;
        }
    } else if ((fid == 0 && path != 0) || (fid != 0 && path == 0)) {
        errno = 22;
        return -1;
    }
    MME_HDR(msg.i.hdr, 61, sizeof(msg.i));
    msg.i.msid = msid;
    msg.i.fid = fid;
    if (path != 0) {
        SETIOV(&iov[0], &msg, sizeof(msg.i));
        SETIOV(&iov[1], path, strlen(path) + 1);
        n = 2;
    } else {
        SETIOV(&iov[0], &msg, sizeof(msg.i));
    }
    mme_timeout_arm(hdl);
    if (MsgSendvs(hdl->fd, iov, n, &msg, sizeof(msg.o)) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return msg.o;
}

int mme_directed_sync_cancel(mme_hdl_t *hdl, int id)
{
    struct {
        struct mme_msg_hdr hdr;
        int id;
        int pad[3];
    } msg;
    if (id <= 0) {
        errno = 22;
        return -1;
    }
    MME_HDR(msg.hdr, 60, sizeof(msg));
    msg.id = id;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}
