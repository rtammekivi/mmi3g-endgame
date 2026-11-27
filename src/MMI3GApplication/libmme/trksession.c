/* cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "mme_client.h"

int mme_getclientcount(mme_hdl_t *hdl)
{
    union {
        struct {
            struct mme_msg_hdr hdr;
            int pad[4];
        } i;
        int o;
    } msg;
    MME_HDR(msg.i.hdr, 16, sizeof(msg.i));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg.i), &msg, 16) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return msg.o;
}

int mme_getccid(mme_hdl_t *hdl, uint64_t *id)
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
    MME_HDR(msg.i.hdr, 17, sizeof(msg.i));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg.i), &msg, sizeof(msg.o)) == -1) {
        mme_timeout_check(hdl);
        *id = 0;
        return -1;
    }
    *id = msg.o.id;
    return 0;
}

int mme_trksession_get_info(mme_hdl_t *hdl, uint64_t *trksession, uint64_t *track, uint64_t *tracks)
{
    union {
        struct {
            struct mme_msg_hdr hdr;
            int pad[4];
        } i;
        uint64_t o[3];
    } msg;
    int rc;
    MME_HDR(msg.i.hdr, 20, sizeof(msg.i));
    mme_timeout_arm(hdl);
    if ((rc = MsgSend(hdl->fd, &msg, sizeof(msg.i.hdr), &msg, sizeof(msg.o))) == -1) {
        mme_timeout_check(hdl);
        return rc;
    }
    if (trksession != 0)
        *trksession = msg.o[0];
    if (track != 0)
        *track = msg.o[1];
    if (tracks != 0)
        *tracks = msg.o[2];
    return 0;
}

int mme_rmtrksession(mme_hdl_t *hdl, uint64_t id)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[2];
        uint64_t id;
    } msg;
    MME_HDR(msg.hdr, 32, sizeof(msg));
    msg.id = id;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_settrksession(mme_hdl_t *hdl, uint64_t id)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[2];
        uint64_t id;
    } msg;
    MME_HDR(msg.hdr, 33, sizeof(msg));
    msg.id = id;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_newtrksession(mme_hdl_t *hdl, const char *statement, int mode, uint64_t *id)
{
    iov_t siov[2];
    iov_t riov[1];
    union {
        struct {
            unsigned mode : 16;
        } i;
        uint64_t id;
    } data;
    int rc;
    data.i.mode = mode;
    SETIOV(&siov[0], &data, 2);
    SETIOV(&siov[1], statement, strlen(statement) + 1);
    SETIOV(&riov[0], &data, sizeof(data));
    mme_timeout_arm(hdl);
    if ((rc = devctlv(hdl->fd, 0xc0080528, 2, 1, siov, riov, 0)) != 0) {
        errno = rc;
        mme_timeout_check(hdl);
        return -1;
    }
    *id = data.id;
    return 0;
}
