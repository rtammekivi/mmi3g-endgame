/* cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "mme_client.h"

int mme_metadata_set(mme_hdl_t *hdl, uint64_t fid, mme_metadata_fields_t *fields, uint64_t flags)
{
    iov_t iov[17];
    struct {
        struct mme_msg_hdr hdr;
        uint64_t fid;
        uint64_t flags;
        mme_metadata_fields_t fields;
    } msg;
    int i;
    int n;
    MME_HDR(msg.hdr, 76, sizeof(msg));
    msg.fields = *fields;
    msg.flags = flags;
    msg.fid = fid;
    SETIOV(&iov[0], &msg, sizeof(msg));
    for (i = 0, n = 1; i < 16; i++) {
        if (fields->s[i] != 0) {
            SETIOV(&iov[n], fields->s[i], strlen(fields->s[i]) + 1);
            n++;
        }
    }
    mme_timeout_arm(hdl);
    if (MsgSendv(hdl->fd, iov, n, 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_set_debug(mme_hdl_t *hdl, unsigned char a, unsigned char b)
{
    struct {
        struct mme_msg_hdr hdr;
        int a;
        int pad;
        uint64_t b;
    } msg;
    MME_HDR(msg.hdr, 72, sizeof(msg));
    if (a > 10 || b > 10) {
        errno = 22;
        return -1;
    }
    msg.a = a;
    msg.b = b;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_set_files_permanent(mme_hdl_t *hdl, char flag, const char *s)
{
    iov_t iov[2];
    struct {
        unsigned flag : 16;
        int pad;
    } data;
    int rc;
    if (flag)
        data.flag = 1;
    else
        data.flag = 0;
    SETIOV(&iov[0], &data, 2);
    SETIOV(&iov[1], s, strlen(s) + 1);
    mme_timeout_arm(hdl);
    if ((rc = devctlv(hdl->fd, 0xc008054e, 2, 0, iov, 0, 0)) != 0) {
        errno = rc;
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_seek_title_chapter(mme_hdl_t *hdl, uint64_t title, uint64_t chapter)
{
    struct {
        struct mme_msg_hdr hdr;
        uint64_t title;
        uint64_t chapter;
    } msg;
    MME_HDR(msg.hdr, 73, sizeof(msg));
    msg.title = title;
    msg.chapter = chapter;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_get_title_chapter(mme_hdl_t *hdl, uint64_t *title, uint64_t *titles, uint64_t *chapter, uint64_t *chapters)
{
    union {
        struct {
            struct mme_msg_hdr hdr;
        } i;
        uint64_t o[4];
    } msg;
    MME_HDR(msg.i.hdr, 74, sizeof(msg));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg.i), &msg, sizeof(msg.o)) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    *title = msg.o[0];
    *titles = msg.o[1];
    *chapter = msg.o[2];
    *chapters = msg.o[3];
    return 0;
}
