/* cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "mme_client.h"

int mme_register_for_events(mme_hdl_t *hdl, int classes, struct sigevent *event)
{
    struct {
        struct mme_msg_hdr hdr;
        int classes;
        int has_event;
        struct sigevent event;
    } msg;
    MME_HDR(msg.hdr, 58, sizeof(msg));
    msg.classes = classes;
    if (event == 0)
        msg.has_event = 0;
    else {
        msg.has_event = 1;
        msg.event = *event;
    }
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_playlist_create(mme_hdl_t *hdl, uint64_t msid, const char *name, uint64_t *id)
{
    iov_t iov[3];
    union {
        struct {
            struct mme_msg_hdr hdr;
            int pad[2];
            uint64_t msid;
        } i;
        struct {
            int pad[2];
            uint64_t id;
        } o;
    } msg;
    int rc;
    MME_HDR(msg.i.hdr, 91, sizeof(msg.i));
    msg.i.msid = msid;
    SETIOV(&iov[0], &msg, sizeof(msg.i));
    SETIOV(&iov[1], name, strlen(name) + 1);
    SETIOV(&iov[2], &msg, sizeof(msg.o));
    mme_timeout_arm(hdl);
    if ((rc = MsgSendv(hdl->fd, iov, 2, iov + 2, 1)) != -1)
        *id = msg.o.id;
    return rc;
}

int mme_playlist_set_statement(mme_hdl_t *hdl, uint64_t id, const char *statement)
{
    iov_t iov[2];
    struct {
        struct mme_msg_hdr hdr;
        uint64_t id;
        int pad[2];
    } msg;
    MME_HDR(msg.hdr, 93, sizeof(msg));
    msg.id = id;
    SETIOV(&iov[0], &msg, sizeof(msg));
    SETIOV(&iov[1], statement, strlen(statement) + 1);
    mme_timeout_arm(hdl);
    return MsgSendv(hdl->fd, iov, 2, 0, 0);
}

int mme_playlist_delete(mme_hdl_t *hdl, uint64_t id)
{
    struct {
        struct mme_msg_hdr hdr;
        uint64_t id;
        int pad[2];
    } msg;
    MME_HDR(msg.hdr, 92, sizeof(msg));
    msg.id = id;
    mme_timeout_arm(hdl);
    return MsgSend(hdl->fd, &msg, sizeof(msg), &msg, 16);
}

struct mme_bookmark_msg {
    struct mme_msg_hdr hdr;
    uint64_t id;
    uint64_t fid;
    char name[200];
};

int mme_bookmark_create(mme_hdl_t *hdl, const char *name, uint64_t *id)
{
    struct mme_bookmark_msg msg;
    int rc;
    if (id == 0) {
        errno = 22;
        return -1;
    }
    MME_HDR(msg.hdr, 62, sizeof(msg));
    if (name == 0)
        msg.name[0] = 0;
    else {
        strncpy(msg.name, name, sizeof(msg.name));
        msg.name[sizeof(msg.name) - 1] = 0;
    }
    mme_timeout_arm(hdl);
    rc = MsgSend(hdl->fd, &msg, sizeof(msg), &msg, 16);
    if (rc != -1) {
        mme_timeout_check(hdl);
        *id = msg.id;
    }
    return rc;
}

int mme_bookmark_delete(mme_hdl_t *hdl, uint64_t fid, uint64_t id)
{
    struct mme_bookmark_msg msg;
    MME_HDR(msg.hdr, 63, sizeof(msg));
    msg.fid = fid;
    msg.id = id;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), &msg, 16) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_play_bookmark(mme_hdl_t *hdl, uint64_t id)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[2];
        uint64_t id;
    } msg;
    MME_HDR(msg.hdr, 64, sizeof(msg));
    msg.id = id;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), &msg, 16) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}
