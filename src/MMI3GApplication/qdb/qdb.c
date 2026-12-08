/* cflags: -gcc=2.95 -qnx -O1 -fno-delayed-branch */
#include "qdb_client.h"

const char qdb_fmt_s[] = "%s";

int qdb_seterror(qdb_hdl_t *hdl, int code, int rc)
{
    char buf[256];
    int err;

    hdl->info = 0;
    hdl->error = code;
    if (code == 0) {
        hdl->errmsg[0] = '\0';
    } else if (code < 0) {
        snprintf(hdl->errmsg, sizeof(hdl->errmsg), qdb_fmt_s, strerror(-code));
    } else if ((err = devctl(hdl->fd, DCMD_QDB_ERRMSG, buf, sizeof(buf), &hdl->info)) == EOK) {
        snprintf(hdl->errmsg, sizeof(hdl->errmsg), qdb_fmt_s, buf);
    } else {
        snprintf(hdl->errmsg, sizeof(hdl->errmsg), qdb_fmt_s, strerror(hdl->error = err));
    }
    return rc;
}

qdb_cell_t *qdb_cellptr(qdb_result_t *res, int row, int col)
{
    qdb_header_t *hdr;
    char *base;
    unsigned rowoff, coloff;

    if (res != NULL && res->size != 0) {
        if (col >= 0 && col < (hdr = res->hdr)->columns && row >= 0 && row < hdr->rows) {
            base = (char *)QDB_OFFSETS(hdr);
            rowoff = hdr->columns * sizeof(qdb_cell_t);
            rowoff *= row;
            coloff = col * sizeof(qdb_cell_t);
            return (qdb_cell_t *)(hdr->names ? base + hdr->columns * sizeof(int) + rowoff + coloff : base + rowoff + coloff);
        }
        errno = EINVAL;
    } else {
        errno = ENODATA;
    }
    return NULL;
}

qdb_hdl_t *qdb_connect(const char *name, int flags)
{
    char *path;
    qdb_hdl_t *hdl;
    int oflag, share;
    int err;

    if (strchr(name, '/') != NULL) {
        path = (char *)name;
    } else {
        path = alloca(strlen(name) + 10);
        if (path != NULL)
            strcat(strcpy(path, "/dev/qdb/"), name);
    }
    if (flags & ~(QDB_CONN_SHARED | QDB_CONN_NONBLOCKING | QDB_CONN_TXN_SYNC)) {
        err = EINVAL;
    } else if (path != NULL && (hdl = malloc(sizeof(*hdl))) != NULL) {
        oflag = (flags & QDB_CONN_NONBLOCKING) ? O_NONBLOCK : 0;
        if (!(flags & QDB_CONN_TXN_SYNC))
            oflag |= O_SYNC;
        share = (flags & QDB_CONN_SHARED) ? SH_DENYNO : SH_DENYRW;
        if ((hdl->fd = sopen(path, oflag | O_RDWR | O_CLOEXEC, share)) != -1) {
            hdl->flags = flags;
            qdb_seterror(hdl, 0, 0);
            return hdl;
        }
        err = errno;
        free(hdl);
    } else {
        err = ENOMEM;
    }
    errno = err;
    return NULL;
}

int qdb_disconnect(qdb_hdl_t *hdl)
{
    if (hdl != NULL && hdl->fd != -1) {
        close(hdl->fd);
        hdl->fd = -1;
        free(hdl);
        return 0;
    }
    errno = ENOTCONN;
    return -1;
}

int qdb_setflags(qdb_hdl_t *hdl, int mask, int flags)
{
    unsigned new;
    int oflag, err;

    if (hdl != NULL && hdl->fd != -1) {
        if (!(mask & ~(QDB_CONN_NONBLOCKING | QDB_CONN_TXN_SYNC))) {
            err = hdl->flags;
            new = flags;
            new = (err & ~mask) | (new & mask);
            __asm__ volatile ("" : : "r" (err), "r" (err), "r" (err), "r" (new), "r" (new), "r" (new));
            oflag = (new & QDB_CONN_NONBLOCKING) ? O_NONBLOCK : 0;
            if (!(new & QDB_CONN_TXN_SYNC))
                oflag |= O_SYNC;
            if (fcntl(hdl->fd, F_SETFL, oflag) != -1) {
                hdl->flags = new;
                return qdb_seterror(hdl, 0, err);
            }
            err = errno;
            qdb_seterror(hdl, -err, -1);
        } else {
            err = EINVAL;
            qdb_seterror(hdl, -err, -1);
        }
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}
