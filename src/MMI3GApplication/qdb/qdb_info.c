/* cflags: -gcc=2.95 -qnx -O1 -fno-delayed-branch */
#include "qdb_client.h"

int qdb_freeresult(qdb_result_t *res)
{
    if (res != NULL && res->size != 0) {
        res->size = 0;
        free(res);
        return 0;
    }
    errno = ENODATA;
    return -1;
}

int qdb_parameter(qdb_hdl_t *hdl, int which)
{
    struct {
        int which;
        int value;
        int reserved[2];
    } msg;
    int err;

    if (hdl != NULL && hdl->fd != -1) {
        msg.which = which;
        if ((err = devctl(hdl->fd, DCMD_QDB_PARAMETER, &msg, sizeof(msg), NULL)) == EOK)
            return qdb_seterror(hdl, 0, msg.value);
        qdb_seterror(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_setparameter(qdb_hdl_t *hdl, int which, int value)
{
    struct {
        int which;
        int value;
        int reserved[2];
    } msg;
    int err;

    if (hdl != NULL && hdl->fd != -1) {
        msg.which = which;
        msg.value = value;
        if ((err = devctl(hdl->fd, DCMD_QDB_SETPARAMETER, &msg, sizeof(msg), NULL)) == EOK)
            return qdb_seterror(hdl, 0, msg.value);
        qdb_seterror(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_setblocking(qdb_hdl_t *hdl, int blocking)
{
    int arg;
    int err;

    if (hdl != NULL && hdl->fd != -1) {
        arg = blocking;
        if (blocking < 0) {
            err = EINVAL;
            qdb_seterror(hdl, -err, -1);
        } else if ((err = devctl(hdl->fd, DCMD_QDB_BLOCKING, &arg, sizeof(arg), NULL)) == EOK) {
            if (blocking)
                hdl->flags &= ~QDB_CONN_NONBLOCKING;
            else
                hdl->flags |= QDB_CONN_NONBLOCKING;
            return qdb_seterror(hdl, 0, arg);
        } else {
            qdb_seterror(hdl, err, -1);
        }
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

unsigned long long qdb_rowchanges(qdb_hdl_t *hdl, qdb_result_t *res)
{
    unsigned long long value;
    int err;

    if (res != NULL && res->size != 0 && res->hdr->has_changes)
        return res->hdr->changes;
    if (hdl == NULL || hdl->fd == -1) {
        err = ENODATA;
    } else if ((err = devctl(hdl->fd, DCMD_QDB_ROWCHANGES, &value, sizeof(value), NULL)) == EOK) {
        qdb_seterror(hdl, 0, 0);
        return value;
    } else {
        qdb_seterror(hdl, err, 0);
    }
    errno = err;
    return 0;
}

unsigned long long qdb_last_insert_rowid(qdb_hdl_t *hdl, qdb_result_t *res)
{
    unsigned long long value;
    int err;

    if (res != NULL && res->size != 0 && res->hdr->has_rowid)
        return res->hdr->rowid;
    if (hdl == NULL || hdl->fd == -1) {
        err = ENODATA;
    } else if ((err = devctl(hdl->fd, DCMD_QDB_ROWID, &value, sizeof(value), NULL)) == EOK) {
        qdb_seterror(hdl, 0, 0);
        return value;
    } else {
        qdb_seterror(hdl, err, 0);
    }
    errno = err;
    return 0;
}

int qdb_begin(qdb_hdl_t *hdl, int mode)
{
    struct {
        int mode;
        int reserved[3];
    } msg;
    int err;

    if (hdl != NULL && hdl->fd != -1) {
        msg.mode = mode;
        if ((err = devctl(hdl->fd, DCMD_QDB_BEGIN, &msg, sizeof(msg), NULL)) == EOK)
            return qdb_seterror(hdl, 0, 0);
        qdb_seterror(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_end(qdb_hdl_t *hdl, int mode)
{
    struct {
        int mode;
        int reserved[3];
    } msg;
    int err;

    if (hdl != NULL && hdl->fd != -1) {
        msg.mode = mode;
        if ((err = devctl(hdl->fd, DCMD_QDB_END, &msg, sizeof(msg), NULL)) == EOK)
            return qdb_seterror(hdl, 0, 0);
        qdb_seterror(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_gettransstate(qdb_hdl_t *hdl, int *state)
{
    int err;

    if (hdl != NULL && hdl->fd != -1) {
        if ((err = devctl(hdl->fd, DCMD_QDB_TRANSSTATE, NULL, 0, state)) == EOK)
            return qdb_seterror(hdl, 0, 0);
        qdb_seterror(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_status(qdb_hdl_t *hdl, int which, int *a, int *b, int *c)
{
    struct {
        int which;
        int a;
        int b;
        int c;
    } msg;
    int err;

    if (hdl != NULL && hdl->fd != -1) {
        msg.which = which;
        if ((err = devctl(hdl->fd, DCMD_QDB_STATUS, &msg, sizeof(msg), NULL)) == EOK) {
            if (a != NULL)
                *a = msg.a;
            if (b != NULL)
                *b = msg.b;
            if (c != NULL)
                *c = msg.c;
            return qdb_seterror(hdl, 0, 0);
        }
        qdb_seterror(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_backup(qdb_hdl_t *hdl, int flags, const char *name)
{
    struct {
        int flags;
        char name[60];
    } msg;
    int err;

    if (hdl != NULL && hdl->fd != -1) {
        msg.flags = flags;
        if (name != NULL && strlen(name) > sizeof(msg.name) - 1) {
            err = ENAMETOOLONG;
            qdb_seterror(hdl, -err, -1);
        } else {
            strcpy(msg.name, name != NULL ? name : "");
            if ((err = devctl(hdl->fd, DCMD_QDB_BACKUP, &msg, sizeof(msg), NULL)) == EOK)
                return qdb_seterror(hdl, 0, 0);
            qdb_seterror(hdl, err, -1);
        }
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_setdata(qdb_hdl_t *hdl, void *data, int size, int flag)
{
    int err;

    if (hdl != NULL && hdl->fd != -1) {
        if ((err = devctl(hdl->fd, flag ? DCMD_QDB_SETDATA2 : DCMD_QDB_SETDATA, data, size, NULL)) == EOK)
            return qdb_seterror(hdl, 0, 0);
        qdb_seterror(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_getinfo(qdb_hdl_t *hdl)
{
    int info;
    int err;

    if (hdl != NULL && hdl->fd != -1) {
        if ((err = devctl(hdl->fd, DCMD_QDB_INFO, NULL, 0, &info)) == EOK)
            return qdb_seterror(hdl, 0, info);
        qdb_seterror(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_getdata(qdb_hdl_t *hdl, void *buf, unsigned size)
{
    int *perr = &errno;
    struct {
        unsigned len;
        char data[0];
    } reply;
    iov_t iov[2];
    int err;

    SETIOV(&iov[0], &reply, sizeof(reply));
    SETIOV(&iov[1], buf, size);
    if (hdl != NULL && hdl->fd != -1) {
        if ((err = devctlv(hdl->fd, DCMD_QDB_GETDATA, 0, 2, NULL, iov, NULL)) != EOK) {
            *perr = err;
            return -1;
        }
        if (reply.len >= size) {
            errno = E2BIG;
            return -1;
        }
        return reply.len;
    }
    err = ENOTCONN;
    errno = err;
    return -1;
}

qdb_result_t *qdb_query_stmt(qdb_hdl_t *hdl, const char *stmt)
{
    if (qdb_send(hdl, stmt) != -1)
        return qdb_getresult(hdl);
    return NULL;
}

qdb_result_t *qdb_query_direct(qdb_hdl_t *hdl, const char *stmt, int size)
{
    io_write_t wmsg;
    io_read_t rmsg;
    struct stat st;
    iov_t iov[5];
    char pad[8];
    qdb_result_t *res, *nres;
    int len, padlen, bufsize, n, err;

    len = strlen(stmt);
    padlen = (sizeof(wmsg.i) + len) & 7;
    padlen = padlen ? 8 - padlen : 0;
    bufsize = size ? size + 40 : 0x800;
    if ((res = malloc(sizeof(*res) + bufsize + 4)) != NULL) {
        wmsg.i.type = _IO_WRITE;
        wmsg.i.combine_len = (sizeof(wmsg.i) + len + padlen) | _IO_COMBINE_FLAG;
        wmsg.i.xtype = _IO_XTYPE_NONE;
        wmsg.i.nbytes = len;
        wmsg.i.zero = 0;
        rmsg.i.type = _IO_READ;
        rmsg.i.combine_len = sizeof(rmsg.i);
        rmsg.i.nbytes = bufsize + 4;
        rmsg.i.xtype = _IO_XTYPE_NONE;
        rmsg.i.zero = 0;
        SETIOV(&iov[0], &wmsg, sizeof(wmsg.i));
        SETIOV(&iov[1], stmt, len);
        SETIOV(&iov[2], pad, padlen);
        SETIOV(&iov[3], &rmsg, sizeof(rmsg.i));
        SETIOV(&iov[4], res + 1, bufsize + 4);
        if ((n = MsgSendv(hdl->fd, iov, 4, iov + 4, 1)) != -1) {
            if (n <= bufsize) {
                if ((err = qdb_resinit(res, n)) == EOK)
                    return res;
                qdb_seterror(hdl, err, -1);
            } else if (fstat(hdl->fd, &st) == -1 || (nres = realloc(res, sizeof(*res) + (bufsize = st.st_size) + 4)) == NULL) {
                err = ENOMEM;
                qdb_seterror(hdl, -err, -1);
            } else if (read(hdl->fd, (char *)(nres + 1) + n, bufsize - n + 4) != bufsize - n) {
                err = EIO;
                qdb_seterror(hdl, -err, -1);
            } else {
                res = nres;
                if ((err = qdb_resinit(res, n)) == EOK)
                    return res;
                qdb_seterror(hdl, err, -1);
            }
        } else {
            err = errno;
            qdb_seterror(hdl, err, -1);
        }
        free(res);
    } else {
        err = ENOMEM;
        qdb_seterror(hdl, -err, -1);
    }
    errno = err;
    return NULL;
}

qdb_result_t *qdb_query(qdb_hdl_t *hdl, int size, const char *fmt, ...)
{
    va_list ap;
    char *stmt;
    qdb_result_t *res;
    int err;

    res = NULL;
    if (hdl != NULL && hdl->fd != -1) {
        va_start(ap, fmt);
        if ((stmt = qdb_vmprintf(fmt, ap)) != NULL) {
            if (hdl->flags & QDB_CONN_TXN_SYNC)
                res = qdb_query_stmt(hdl, stmt);
            else
                res = qdb_query_direct(hdl, stmt, size);
            err = errno;
            free(stmt);
        } else {
            err = ENOMEM;
            qdb_seterror(hdl, -err, -1);
        }
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return res;
}

int qdb_settimeout(qdb_hdl_t *hdl, int timeout)
{
    int err;

    if (timeout < 0) {
        err = EINVAL;
    } else if (hdl != NULL && hdl->fd != -1) {
        if ((err = devctl(hdl->fd, DCMD_QDB_TIMEOUT, &timeout, sizeof(timeout), NULL)) == EOK)
            return qdb_seterror(hdl, 0, 0);
        qdb_seterror(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_bind(qdb_hdl_t *hdl, int id, const qdb_binding_t *params, unsigned char n)
{
    int niov = 0;
    iov_t iov[n + 1];
    struct qdb_bind_hdr *hdr;
    int size, i, err;

    if (id < 0 || (params == NULL && n != 0)) {
        err = EINVAL;
    } else if (hdl != NULL && hdl->fd != -1) {
        size = n * sizeof(hdr->params[0]) + sizeof(*hdr);
        if ((hdr = alloca(size)) == NULL) {
            errno = ENOMEM;
            return -1;
        }
        memset(hdr, 0, size);
        hdr->id = id;
        hdr->count = n;
        SETIOV(&iov[niov], hdr, size);
        niov++;
        for (i = 0; i < n; i++) {
            hdr->params[i].type = params[i].type;
            hdr->params[i].flags = params[i].flags;
            hdr->params[i].len = params[i].len;
            hdr->total += params[i].len;
            SETIOV(&iov[niov], params[i].data, params[i].len);
            niov++;
        }
        if ((err = devctlv(hdl->fd, DCMD_QDB_BIND, niov, 0, iov, NULL, NULL)) == EOK)
            return qdb_seterror(hdl, 0, 0);
        qdb_seterror(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_exchange(qdb_hdl_t *hdl, const void *data, int size)
{
    struct {
        int value;
        char data[0];
    } msg;
    iov_t siov[2], riov[1];
    int err;

    if (data == NULL || size == 0) {
        err = EINVAL;
    } else if (hdl != NULL && hdl->fd != -1) {
        msg.value = size;
        SETIOV(&siov[0], &msg, sizeof(msg));
        SETIOV(&siov[1], data, size);
        SETIOV(&riov[0], &msg, sizeof(msg));
        if ((err = devctlv(hdl->fd, DCMD_QDB_EXCHANGE, 2, 1, siov, riov, NULL)) == EOK)
            return msg.value;
        qdb_seterror(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}
