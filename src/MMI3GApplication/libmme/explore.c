/* cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "mme_client.h"

struct mme_explore_msg {
    struct mme_msg_hdr hdr;
    int cmd;
    int id;
    int arg[3];
};

int mme_explore_close(int fd, int id)
{
    struct mme_explore_msg msg;
    MME_HDR(msg.hdr, 86, sizeof(msg));
    msg.cmd = 1;
    msg.id = id;
    if (MsgSend(fd, &msg, sizeof(msg), 0, 0) == -1)
        return -1;
    return 0;
}

mme_explore_hdl_t *mme_explore_start(mme_hdl_t *hdl, uint64_t msid, const char *path, int flags)
{
    union {
        struct mme_explore_msg i;
        int o;
    } msg;
    iov_t iov[2];
    mme_explore_hdl_t *x;
    if (path == 0) {
        errno = 22;
        return 0;
    }
    MME_HDR(msg.i.hdr, 86, sizeof(msg.i));
    msg.i.cmd = 0;
    msg.i.id = 0;
    msg.i.arg[0] = flags;
    *(uint64_t *)&msg.i.arg[1] = msid;
    SETIOV(&iov[0], &msg, sizeof(msg.i));
    SETIOV(&iov[1], path, strlen(path) + 1);
    mme_timeout_arm(hdl);
    if (MsgSendvs(hdl->fd, iov, 2, &msg, sizeof(msg.o)) == -1) {
        mme_timeout_check(hdl);
        return 0;
    }
    if ((x = malloc(sizeof(*x))) == 0) {
        mme_explore_close(hdl->fd, msg.o);
        return 0;
    }
    memset(x, 0, sizeof(*x));
    x->hdl = hdl;
    x->msid = msid;
    x->id = msg.o;
    return x;
}

int mme_explore_end(mme_explore_hdl_t *x)
{
    int rc;
    if (x == 0) {
        errno = 22;
        return -1;
    }
    mme_timeout_arm(x->hdl);
    if ((rc = mme_explore_close(x->hdl->fd, x->id)) == -1) {
        mme_timeout_check(x->hdl);
        return rc;
    }
    free(x->info.path);
    free(x->filter);
    free(x);
    return 0;
}

int mme_explore_position_set(mme_explore_hdl_t *x, int position)
{
    union {
        struct mme_explore_msg i;
        int o;
    } msg;
    int rc;
    if (x == 0) {
        errno = 22;
        return -1;
    }
    MME_HDR(msg.i.hdr, 86, sizeof(msg.i));
    msg.i.cmd = 2;
    msg.i.id = x->id;
    msg.i.arg[0] = position;
    mme_timeout_arm(x->hdl);
    if ((rc = MsgSend(x->hdl->fd, &msg, sizeof(msg.i), &msg, sizeof(msg.o))) == -1) {
        mme_timeout_check(x->hdl);
        return rc;
    }
    return msg.o;
}

int mme_explore_filter_set(mme_explore_hdl_t *x, int position, int count, const char *filter, int flags)
{
    struct mme_explore_msg msg;
    iov_t iov[2];
    int rc = -1;
    if (x == 0) {
        errno = 22;
        return rc;
    }
    MME_HDR(msg.hdr, 86, sizeof(msg));
    msg.cmd = 3;
    msg.id = x->id;
    msg.arg[0] = flags;
    msg.arg[1] = position;
    msg.arg[2] = count;
    SETIOV(&iov[0], &msg, sizeof(msg));
    if (filter != 0)
        SETIOV(&iov[1], filter, strlen(filter) + 1);
    else
        SETIOV(&iov[1], no_filter, 1);
    mme_timeout_arm(x->hdl);
    rc = MsgSendvs(x->hdl->fd, iov, 2, 0, 0);
    if (rc == 0) {
        if (filter != 0) {
            char *copy = realloc(x->filter, strlen(filter) + 1);
            if (copy != 0) {
                x->filter = copy;
                strcpy(copy, filter);
            } else {
                free(x->filter);
                x->filter = 0;
            }
        } else if (x->filter != 0) {
            free(x->filter);
            x->filter = 0;
        }
    } else if (rc == -1)
        mme_timeout_check(x->hdl);
    x->position = position;
    return rc;
}

mme_explore_info_t *mme_explore_info_get(mme_explore_hdl_t *x, int flags)
{
    union {
        struct mme_explore_msg i;
        int o;
    } msg;
    iov_t iov[2];
    if (x == 0) {
        errno = 22;
        return 0;
    }
    if (x->info.path == 0) {
        if ((x->info.path = malloc(4000)) == 0)
            return 0;
        x->pathlen = 4000;
    }
    MME_HDR(msg.i.hdr, 86, sizeof(msg.i));
    msg.i.cmd = 4;
    msg.i.id = x->id;
    msg.i.arg[0] = flags;
    SETIOV(&iov[0], &msg, sizeof(msg.o));
    SETIOV(&iov[1], x->info.path, x->pathlen);
    mme_timeout_arm(x->hdl);
    if (MsgSendsv(x->hdl->fd, &msg, sizeof(msg.i), iov, 2) == -1) {
        mme_timeout_check(x->hdl);
        return 0;
    }
    x->info.flags = msg.o;
    if (x->filter != 0) {
        unsigned n = (strlen(x->info.path) + 4) & ~3;
        if (x->info.flags & 2) {
            x->info.metadata = (mme_metadata_hdl_t *)(x->info.path + n);
            x->info.metadata->data = (char *)(x->info.metadata + 1);
        } else
            x->info.metadata = 0;
    }
    x->info.index = x->position++;
    return &x->info;
}

struct mme_metadata_item {
    unsigned size;
    unsigned char type;
    unsigned char namelen;
    char name[2];
};

void *mme_metadata_find(char *p, unsigned size, int type, const char *name, int *len)
{
    unsigned char namelen = strlen(name);
    unsigned n;
    while (size >= 4 && (n = ((struct mme_metadata_item *)p)->size) != 0 && size >= n) {
        struct mme_metadata_item *item = (struct mme_metadata_item *)p;
        if (item->type == type && item->namelen == namelen && strcmp(item->name, name) == 0) {
            unsigned off = (namelen + 14) & ~7;
            if (len != 0)
                *len = n - off;
            return p + off;
        }
        n = (n + 7) & ~7;
        p += n;
        size -= n;
    }
    return 0;
}

void *mme_metadata_getinfo(mme_metadata_hdl_t *md, const char *name, int unused, int *len)
{
    if (md != 0 && name != 0)
        return mme_metadata_find(md->data, md->len, 1, name, len);
    return 0;
}

void *mme_metadata_getimage(mme_metadata_hdl_t *md, const char *name)
{
    int len;
    if (md != 0 && name != 0)
        return mme_metadata_find(md->data, md->len, 2, name, &len);
    return 0;
}
