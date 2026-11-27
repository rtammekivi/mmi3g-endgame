/* cflags: -gcc=2.95 -qnx -O1 -fno-delayed-branch */
#include "qdb_client.h"

const char *qdb_geterrmsg(qdb_hdl_t *hdl)
{
    if (hdl != NULL && hdl->fd != -1)
        return hdl->errmsg;
    return strerror(ENOTCONN);
}

int qdb_geterrcode(qdb_hdl_t *hdl)
{
    return (hdl != NULL && hdl->fd != -1) ? hdl->info : 0;
}

int qdb_register(qdb_hdl_t *hdl, int type, int flags, const void *data, int size)
{
    struct {
        short type;
        short flags;
        int size;
        char data[0];
    } hdr;
    iov_t iov[2];
    int err;

    if (hdl != NULL && hdl->fd != -1) {
        hdr.type = type;
        hdr.flags = flags;
        hdr.size = size;
        SETIOV(&iov[0], &hdr, sizeof(hdr));
        SETIOV(&iov[1], data, size);
        if ((err = devctlv(hdl->fd, DCMD_QDB_REGISTER, 2, 0, iov, NULL, NULL)) == EOK)
            return qdb_seterror(hdl, 0, 0);
        qdb_seterror(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_send(qdb_hdl_t *hdl, const char *stmt)
{
    int len, n, err;

    len = strlen(stmt);
    if ((n = write(hdl->fd, stmt, len)) == len)
        return qdb_seterror(hdl, 0, n);
    if (n == -1) {
        err = errno;
        return qdb_seterror(hdl, err, -err);
    }
    return qdb_seterror(hdl, -EIO, -EIO);
}

int qdb_statement(qdb_hdl_t *hdl, const char *fmt, ...)
{
    va_list ap;
    char *stmt;
    int rc, err;

    if (hdl != NULL && hdl->fd != -1) {
        va_start(ap, fmt);
        if ((stmt = qdb_vmprintf(fmt, ap)) != NULL) {
            rc = qdb_send(hdl, stmt);
            free(stmt);
            if (rc >= 0)
                return rc;
            err = -rc;
        } else {
            err = ENOMEM;
            qdb_seterror(hdl, -err, -1);
        }
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_resinit(qdb_result_t *res, int size)
{
    if (((qdb_header_t *)(res + 1))->magic == QDB_MAGIC) {
        res->hdr = (qdb_header_t *)(res + 1);
        res->size = res->hdr->size;
        res->data = (char *)res->hdr + res->size;
        res->length = size - res->size;
        return 0;
    }
    free(res);
    return QDB_EBADRESULT;
}

qdb_result_t *qdb_getresult(qdb_hdl_t *hdl)
{
    struct stat st;
    qdb_result_t *res;
    int size, n, err;

    if (hdl != NULL && hdl->fd != -1) {
        if (fstat(hdl->fd, &st) != -1) {
            size = st.st_size;
            if ((res = malloc(sizeof(*res) + size + 4)) != NULL) {
                if ((n = read(hdl->fd, res + 1, size + 4)) == size) {
                    if ((err = qdb_resinit(res, n)) == EOK)
                        return res;
                    qdb_seterror(hdl, err, -1);
                } else if (n == -1) {
                    err = errno;
                    qdb_seterror(hdl, err, -1);
                } else {
                    err = EIO;
                    qdb_seterror(hdl, -err, -1);
                }
                free(res);
            } else {
                err = ENOMEM;
                qdb_seterror(hdl, -err, -1);
            }
        } else {
            err = errno;
            qdb_seterror(hdl, -err, -1);
        }
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return NULL;
}

int qdb_getresultinfo(qdb_result_t *res, int which)
{
    if (res != NULL && res->size != 0) {
        switch (which) {
        case 0:
            return res->hdr->has_changes;
        case 1:
            return res->hdr->has_rowid;
        case 2:
            return res->hdr->names;
        }
        errno = EINVAL;
    } else {
        errno = ENODATA;
    }
    return -1;
}

int qdb_columns(qdb_result_t *res)
{
    if (res != NULL && res->size != 0)
        return res->hdr->columns;
    errno = ENODATA;
    return -1;
}

int qdb_rows(qdb_result_t *res)
{
    if (res != NULL && res->size != 0)
        return res->hdr->rows;
    errno = ENODATA;
    return -1;
}

char *qdb_column_name(qdb_result_t *res, int col)
{
    if (res != NULL && res->size != 0 && res->hdr->names) {
        if (col >= 0 && col < res->hdr->columns)
            return res->data + QDB_OFFSETS(res->hdr)[col];
        errno = EINVAL;
    } else {
        errno = ENODATA;
    }
    return NULL;
}

int qdb_column_index(qdb_result_t *res, const char *name)
{
    unsigned i;

    if (res != NULL && res->size != 0 && res->hdr->names) {
        for (i = 0; i < res->hdr->columns; i++)
            if (strcmp(name, res->data + QDB_OFFSETS(res->hdr)[i]) == 0)
                return i;
        errno = EINVAL;
    } else {
        errno = ENODATA;
    }
    return -1;
}

int qdb_cell_type(qdb_result_t *res, int row, int col)
{
    qdb_cell_t *cell = qdb_cellptr(res, row, col);

    return (cell != NULL) ? cell->type : -1;
}

int qdb_cell_length(qdb_result_t *res, int row, int col)
{
    qdb_cell_t *cell = qdb_cellptr(res, row, col);

    if (cell == NULL)
        return -1;
    return cell->length;
}

void *qdb_cell(qdb_result_t *res, int row, int col)
{
    qdb_cell_t *cell = qdb_cellptr(res, row, col);

    if (cell == NULL || cell->type == QDB_NULL || cell->type == 0)
        return NULL;
    if (cell->type == QDB_BLOB && cell->length == 0)
        return NULL;
    return res->data + cell->offset;
}
