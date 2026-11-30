#include <errno.h>
#include <fcntl.h>
#include <share.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <devctl.h>
#include "qdb.h"

const char qdb_fmt_s[] = "%s";

int qdb_seterr(qdb_hdl_t *hdl, int rc, int ret)
{
    char msg[256];
    int err;

    hdl->errcode = 0;
    if ((hdl->err = rc) == 0) {
        hdl->errmsg[0] = '\0';
    } else if (rc < 0) {
        snprintf(hdl->errmsg, sizeof(hdl->errmsg), qdb_fmt_s, strerror(-rc));
    } else if ((err = devctl(hdl->fd, DCMD_QDB_ERRMSG, msg, sizeof(msg), &hdl->errcode)) == EOK) {
        snprintf(hdl->errmsg, sizeof(hdl->errmsg), qdb_fmt_s, msg);
    } else {
        snprintf(hdl->errmsg, sizeof(hdl->errmsg), qdb_fmt_s, strerror(hdl->err = err));
    }
    return ret;
}
qdb_cell_t *qdb_getcell(qdb_result_t *res, int row, int col)
{
    qdb_reshdr_t *hdr;

    if (res != NULL && res->hdrlen != 0) {
        if (col >= 0 && col < (hdr = res->hdr)->ncols && row >= 0 && row < hdr->nrows)
            return (qdb_cell_t *)((char *)&hdr->offsets[hdr->names ? hdr->ncols : 0] + hdr->ncols * sizeof(qdb_cell_t) * row + col * sizeof(qdb_cell_t));
        errno = EINVAL;
        return NULL;
    }
    errno = ENODATA;
    return NULL;
}
qdb_hdl_t *qdb_connect(const char *db, int flags)
{
    qdb_hdl_t *hdl;
    char *path;
    int oflag, share, err;

    if (strchr(db, '/') != NULL) {
        path = (char *)db;
    } else if ((path = alloca(strlen(db) + 10)) != NULL) {
        strcat(strcpy(path, "/dev/qdb/"), db);
    }
    if (flags & ~(QDB_CONN_DFLT_SHARE | QDB_CONN_NONBLOCKING | QDB_CONN_STMT_ASYNC)) {
        err = EINVAL;
    } else if (path != NULL && (hdl = malloc(sizeof(*hdl))) != NULL) {
        oflag = (flags & QDB_CONN_NONBLOCKING) ? O_NONBLOCK : 0;
        if (!(flags & QDB_CONN_STMT_ASYNC))
            oflag |= O_SYNC;
        share = (flags & QDB_CONN_DFLT_SHARE) ? SH_DENYNO : SH_DENYRW;
        if ((hdl->fd = sopen(path, O_RDWR | O_CLOEXEC | oflag, share)) != -1) {
            hdl->flags = flags;
            qdb_seterr(hdl, 0, 0);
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

int qdb_parameters(qdb_hdl_t *hdl, int mask, int flags)
{
    int new, oflag, old, err, rc;

    if (hdl != NULL && hdl->fd != -1) {
        if (!(mask & ~(QDB_CONN_NONBLOCKING | QDB_CONN_STMT_ASYNC))) {
            err = hdl->flags;
            do {
                do {
                    old = err & ~mask;
                    new = old | (flags & mask);
                } while (0);
            } while (0);
            oflag = (new & QDB_CONN_NONBLOCKING) ? O_NONBLOCK : 0;
            if ((new & QDB_CONN_STMT_ASYNC) == 0)
                oflag |= O_SYNC;
            if (fcntl(hdl->fd, F_SETFL, oflag) != -1) {
                hdl->flags = new;
                return qdb_seterr(hdl, 0, err);
            }
            err = errno;
            rc = -err;
        } else {
            err = EINVAL;
            rc = -EINVAL;
        }
        qdb_seterr(hdl, rc, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}
