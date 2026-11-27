/* cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "mme_client.h"

int mme_trksessionview_get_info(mme_hdl_t *hdl, int a, unsigned b, mme_trksessionview_info_t *info)
{
    union {
        struct {
            struct mme_msg_hdr hdr;
            int a;
            int pad;
            uint64_t b;
        } i;
        mme_trksessionview_info_t o;
    } msg;
    MME_HDR(msg.i.hdr, 80, sizeof(msg));
    msg.i.a = a;
    msg.i.b = b;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg.i), &msg, sizeof(msg.o)) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    *info = msg.o;
    return 0;
}

mme_metadata_hdl_t *mme_trksessionview_metadata_get(mme_hdl_t *hdl, int track, int title, int chapter, const char *types, int flags)
{
    iov_t iov[3];
    union {
        struct {
            struct mme_msg_hdr hdr;
            int flags;
            int track;
            int title;
            int chapter;
        } i;
        int o;
    } msg;
    struct {
        struct mme_msg_hdr hdr;
        int pad[4];
    } fetch;
    mme_metadata_hdl_t *md;
    MME_HDR(msg.i.hdr, 81, sizeof(msg.i));
    msg.i.flags = flags;
    msg.i.track = track;
    msg.i.title = title;
    msg.i.chapter = chapter;
    SETIOV(&iov[0], &msg, sizeof(msg.i));
    SETIOV(&iov[1], types, strlen(types) + 1);
    SETIOV(&iov[2], &msg, sizeof(msg.o));
    mme_timeout_arm(hdl);
    if (MsgSendv(hdl->fd, iov, 2, iov + 2, 1) == -1) {
        mme_timeout_check(hdl);
        return 0;
    }
    if ((md = calloc(1, msg.o + sizeof(*md))) == 0)
        return 0;
    MME_HDR(fetch.hdr, 82, sizeof(fetch));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &fetch, sizeof(fetch), md + 1, msg.o) == -1) {
        mme_timeout_check(hdl);
        free(md);
        return 0;
    }
    md->data = (char *)(md + 1);
    md->size = md->len = msg.o;
    return md;
}

void mme_metadata_free(mme_metadata_hdl_t *md)
{
    free(md);
}

mme_metadata_hdl_t *mme_ms_metadata_get(mme_hdl_t *hdl, uint64_t msid, const char *file, const char *types, int flags)
{
    iov_t iov[5];
    union {
        struct {
            struct mme_msg_hdr hdr;
            uint64_t msid;
            int flags;
            int pad;
        } i;
        int o;
    } msg;
    struct {
        struct mme_msg_hdr hdr;
        int pad[4];
    } fetch;
    mme_metadata_hdl_t *md;
    MME_HDR(msg.i.hdr, 83, sizeof(msg.i));
    msg.i.flags = flags;
    msg.i.msid = msid;
    SETIOV(&iov[0], &msg, sizeof(msg.i));
    if (*file != '/')
        SETIOV(&iov[1], slash, 1);
    else
        SETIOV(&iov[1], 0, 0);
    SETIOV(&iov[2], file, strlen(file) + 1);
    SETIOV(&iov[3], types, strlen(types) + 1);
    SETIOV(&iov[4], &msg, sizeof(msg.o));
    mme_timeout_arm(hdl);
    if (MsgSendv(hdl->fd, iov, 4, iov + 4, 1) == -1) {
        mme_timeout_check(hdl);
        return 0;
    }
    if ((md = calloc(1, msg.o + sizeof(*md))) == 0)
        return 0;
    MME_HDR(fetch.hdr, 84, sizeof(fetch));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &fetch, sizeof(fetch), md + 1, msg.o) == -1) {
        mme_timeout_check(hdl);
        free(md);
        return 0;
    }
    md->data = (char *)(md + 1);
    md->size = md->len = msg.o;
    return md;
}

int mme_trksessionview_writedb(mme_hdl_t *hdl)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[4];
    } msg;
    MME_HDR(msg.hdr, 90, sizeof(msg));
    mme_timeout_arm(hdl);
    return MsgSend(hdl->fd, &msg, sizeof(msg), &msg, 16);
}

int mme_trksessionview_read(mme_hdl_t *hdl, uint64_t *fids, int size, int offset, int count, int flags)
{
    iov_t iov[3];
    struct {
        struct mme_msg_hdr hdr;
        int pad[2];
        int size;
        int offset;
        int count;
        int pad2[3];
    } msg;
    mme_trksessionview_info_t info;
    int delivered = 0;
    if (count == 0) {
        mme_trksessionview_info_t *p = &info;
        if (mme_trksessionview_get_info(hdl, 0, 0, p) < 0)
            return -1;
        return p->tracks - offset;
    }
    MME_HDR(msg.hdr, 89, sizeof(msg));
    msg.size = size;
    msg.offset = offset;
    msg.count = count;
    iov[0].iov_base = &msg;
    iov[0].iov_len = sizeof(msg);
    iov[1].iov_base = &delivered;
    iov[1].iov_len = sizeof(delivered);
    iov[2].iov_base = fids;
    iov[2].iov_len = size * count;
    mme_timeout_arm(hdl);
    if (MsgSendv(hdl->fd, iov, 1, iov + 1, 2) == -1)
        return -1;
    return delivered;
}
