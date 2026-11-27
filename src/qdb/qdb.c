#include <alloca.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <devctl.h>
#include <sys/stat.h>
#include <sys/iomsg.h>
#include <sys/neutrino.h>
#include <sys/uio.h>
#include "qdb.h"

char *qdb_geterrmsg(qdb_hdl_t *hdl)
{
    if (hdl != NULL && hdl->fd != -1)
        return hdl->errmsg;
    return strerror(ENOTCONN);
}

int qdb_geterrcode(qdb_hdl_t *hdl)
{
    return (hdl != NULL && hdl->fd != -1) ? hdl->errcode : 0;
}

int qdb_binding(qdb_hdl_t *hdl, int type, int stmt, const void *data, int length)
{
    struct {
        _uint16 type;
        _uint16 stmt;
        int length;
        char data[0];
    } hdr;
    iov_t iov[2];
    int err;

    if (hdl != NULL && hdl->fd != -1) {
        hdr.type = type;
        hdr.stmt = stmt;
        hdr.length = length;
        SETIOV(&iov[0], &hdr, sizeof(hdr));
        SETIOV(&iov[1], data, length);
        if ((err = devctlv(hdl->fd, DCMD_QDB_BINDING, 2, 0, iov, NULL, NULL)) == EOK)
            return qdb_seterr(hdl, 0, 0);
        qdb_seterr(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

static int qdb_send(qdb_hdl_t *hdl, const char *sql)
{
    int len, n;

    len = strlen(sql);
    if ((n = write(hdl->fd, sql, len)) == len)
        return qdb_seterr(hdl, 0, n);
    if (n == -1)
        return qdb_seterr(hdl, errno, -errno);
    return qdb_seterr(hdl, -EIO, -EIO);
}

int qdb_statement(qdb_hdl_t *hdl, const char *format, ...)
{
    va_list ap;
    char *sql;
    int rc, err;

    if (hdl != NULL && hdl->fd != -1) {
        va_start(ap, format);
        sql = qdb_vmprintf(format, ap);
        va_end(ap);
        if (sql != NULL) {
            rc = qdb_send(hdl, sql);
            free(sql);
            if (rc >= 0)
                return rc;
            err = -rc;
        } else {
            qdb_seterr(hdl, -(err = ENOMEM), -1);
        }
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

static int checkresult(qdb_result_t *res, int len)
{
    if (((qdb_reshdr_t *)(res + 1))->magic == QDB_RESULT_MAGIC) {
        res->hdr = (qdb_reshdr_t *)(res + 1);
        res->hdrlen = res->hdr->dataoff;
        res->data = (char *)res->hdr + res->hdrlen;
        res->datalen = len - res->hdrlen;
        return 0;
    }
    free(res);
    return -EPROGMISMATCH;
}

qdb_result_t *qdb_getresult(qdb_hdl_t *hdl)
{
    struct stat st;
    qdb_result_t *res;
    int n, err, rc;

    if (hdl != NULL && hdl->fd != -1) {
        if (fstat(hdl->fd, &st) != -1) {
            n = st.st_size;
            if ((res = malloc(sizeof(*res) + n + 4)) != NULL) {
                if ((rc = read(hdl->fd, res + 1, n + 4)) == n) {
                    if ((err = checkresult(res, rc)) == 0)
                        return res;
                    qdb_seterr(hdl, err, -1);
                } else if (rc == -1) {
                    err = errno;
                    qdb_seterr(hdl, err, -1);
                } else {
                    qdb_seterr(hdl, -(err = EIO), -1);
                }
                free(res);
                errno = err;
                return NULL;
            }
            qdb_seterr(hdl, -(err = ENOMEM), -1);
        } else {
            qdb_seterr(hdl, -(err = errno), -1);
        }
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return NULL;
}

int qdb_getresultoption(qdb_result_t *res, int option)
{
    if (res != NULL && res->hdrlen != 0) {
        switch (option) {
        case QDB_OPTION_0:
            return res->hdr->option0;
        case QDB_OPTION_1:
            return res->hdr->option1;
        case QDB_OPTION_NAMES:
            return res->hdr->names;
        }
        errno = EINVAL;
        return -1;
    }
    errno = ENODATA;
    return -1;
}

int qdb_columns(qdb_result_t *res)
{
    if (res != NULL && res->hdrlen != 0)
        return res->hdr->ncols;
    errno = ENODATA;
    return -1;
}

int qdb_rows(qdb_result_t *res)
{
    if (res != NULL && res->hdrlen != 0)
        return res->hdr->nrows;
    errno = ENODATA;
    return -1;
}

char *qdb_column_name(qdb_result_t *res, int col)
{
    if (res != NULL && res->hdrlen != 0 && res->hdr->names) {
        if (col >= 0 && col < res->hdr->ncols)
            return res->data + *(int *)((char *)res->hdr->offsets + col * sizeof(int));
        errno = EINVAL;
        return NULL;
    }
    errno = ENODATA;
    return NULL;
}

int qdb_column_index(qdb_result_t *res, const char *name)
{
    unsigned col;

    if (res != NULL && res->hdrlen != 0 && res->hdr->names) {
        for (col = 0; col < res->hdr->ncols; ++col) {
            if (strcmp(name, res->data + *(int *)((char *)res->hdr->offsets + col * sizeof(int))) == 0)
                return col;
        }
        errno = EINVAL;
        return -1;
    }
    errno = ENODATA;
    return -1;
}

int qdb_cell_type(qdb_result_t *res, int row, int col)
{
    qdb_cell_t *cell;

    return (cell = qdb_getcell(res, row, col)) != NULL ? cell->type : -1;
}

int qdb_cell_length(qdb_result_t *res, int row, int col)
{
    qdb_cell_t *cell;

    if ((cell = qdb_getcell(res, row, col)) == NULL)
        return -1;
    return cell->length;
}

void *qdb_cell(qdb_result_t *res, int row, int col)
{
    qdb_cell_t *cell;

    if ((cell = qdb_getcell(res, row, col)) == NULL || cell->type == QDB_NULL || cell->type == 0)
        return NULL;
    if (cell->type == QDB_BLOB && cell->length == 0)
        return NULL;
    return res->data + cell->offset;
}

int qdb_printmsg(FILE *fp, qdb_result_t *res, int format)
{
    int rows, cols, row, col;
    void *cell;
    const char *sep;

    if ((rows = qdb_rows(res)) == -1 || (cols = qdb_columns(res)) == -1)
        return -1;
    if (rows == 0 || cols == 0)
        return 0;
    switch (format) {
    case 0:
        fprintf(fp, "Rows: %d  Cols: %d\n", rows, cols);
        if (qdb_getresultoption(res, QDB_OPTION_NAMES) > 0) {
            fprintf(fp, "Names:\t");
            for (col = 0; col < cols; ++col)
                fprintf(fp, "+%s", qdb_column_name(res, col));
            fprintf(fp, "+\n");
        }
        for (row = 0; row < rows; ++row) {
            fprintf(fp, "%05d:\t", row);
            for (col = 0; col < cols; ++col) {
                cell = qdb_cell(res, row, col);
                switch (qdb_cell_type(res, row, col)) {
                case QDB_NULL:
                    fprintf(fp, "|[NULL]");
                    break;
                case QDB_INTEGER:
                    fprintf(fp, "|%lld", *(long long *)cell);
                    break;
                case QDB_REAL:
                    fprintf(fp, "|%f", *(double *)cell);
                    break;
                case QDB_TEXT:
                    fprintf(fp, "|%s", (char *)cell);
                    break;
                case QDB_BLOB:
                    fprintf(fp, "|[BLOBDATA]");
                    break;
                default:
                    fprintf(fp, "|[UNKNOWN]");
                    break;
                }
            }
            fprintf(fp, "|\n");
        }
        break;
    case 1:
    case 3:
        fprintf(fp, "<table%s>\n", format == 1 ? " border=1" : " border wide");
        if (qdb_getresultoption(res, QDB_OPTION_NAMES) > 0) {
            fprintf(fp, "\t<tr>\n");
            for (col = 0; col < cols; ++col) {
                switch (qdb_cell_type(res, 0, col)) {
                case QDB_NULL:
                    fprintf(fp, "\t\t<th>%s (null)</th>\n", qdb_column_name(res, col));
                    break;
                case QDB_INTEGER:
                    fprintf(fp, "\t\t<th>%s (int)</th>\n", qdb_column_name(res, col));
                    break;
                case QDB_REAL:
                    fprintf(fp, "\t\t<th>%s (real)</th>\n", qdb_column_name(res, col));
                    break;
                case QDB_TEXT:
                    fprintf(fp, "\t\t<th>%s (text)</th>\n", qdb_column_name(res, col));
                    break;
                case QDB_BLOB:
                    fprintf(fp, "\t\t<th>%s (blob)</th>\n", qdb_column_name(res, col));
                    break;
                default:
                    fprintf(fp, "\t\t<th>%s (unsupported)</th>\n", qdb_column_name(res, col));
                    break;
                }
            }
            fprintf(fp, "\t</tr>\n");
        }
        for (row = 0; row < rows; ++row) {
            fprintf(fp, "\t<tr>\n");
            for (col = 0; col < cols; ++col) {
                fprintf(fp, "\t\t<td>");
                cell = qdb_cell(res, row, col);
                switch (qdb_cell_type(res, row, col)) {
                case QDB_NULL:
                    fprintf(fp, "[NULL]");
                    break;
                case QDB_INTEGER:
                    fprintf(fp, "%lld", *(long long *)cell);
                    break;
                case QDB_REAL:
                    fprintf(fp, "%f", *(double *)cell);
                    break;
                case QDB_TEXT:
                    fprintf(fp, qdb_fmt_s, (char *)cell);
                    break;
                case QDB_BLOB:
                    fprintf(fp, "[BLOBDATA]");
                    break;
                default:
                    fprintf(fp, "[UNKNOWN]");
                    break;
                }
                fprintf(fp, "</td>\n");
            }
            fprintf(fp, "\t</tr>\n");
        }
        fprintf(fp, "</table>\n");
        break;
    case 4:
        for (row = 0; row < rows; ++row) {
            for (col = 0; col < cols; ++col) {
                sep = col != cols - 1 ? "\t" : "\n";
                cell = qdb_cell(res, row, col);
                switch (qdb_cell_type(res, row, col)) {
                case QDB_NULL:
                    fprintf(fp, "[NULL]%s", sep);
                    break;
                case QDB_INTEGER:
                    fprintf(fp, "%lld%s", *(long long *)cell, sep);
                    break;
                case QDB_REAL:
                    fprintf(fp, "%f%s", *(double *)cell, sep);
                    break;
                case QDB_TEXT:
                    fprintf(fp, "%s%s", (char *)cell, sep);
                    break;
                case QDB_BLOB:
                    fprintf(fp, "[BLOBDATA]%s", sep);
                    break;
                }
            }
        }
        break;
    default:
        errno = EINVAL;
        return -1;
    }
    return rows;
}

int qdb_freeresult(qdb_result_t *res)
{
    if (res != NULL && res->hdrlen != 0) {
        res->hdrlen = 0;
        free(res);
        return 0;
    }
    errno = ENODATA;
    return -1;
}

int qdb_getoption(qdb_hdl_t *hdl, int option)
{
    struct {
        int option;
        int value;
        int pad[2];
    } msg;
    int err;

    if (hdl != NULL && hdl->fd != -1) {
        msg.option = option;
        if ((err = devctl(hdl->fd, DCMD_QDB_GETOPTION, &msg, sizeof(msg), NULL)) == EOK)
            return qdb_seterr(hdl, 0, msg.value);
        qdb_seterr(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_setoption(qdb_hdl_t *hdl, int option, int value)
{
    struct {
        int option;
        int value;
        int pad[2];
    } msg;
    int err;

    if (hdl != NULL && hdl->fd != -1) {
        msg.option = option;
        msg.value = value;
        if ((err = devctl(hdl->fd, DCMD_QDB_SETOPTION, &msg, sizeof(msg), NULL)) == EOK)
            return qdb_seterr(hdl, 0, msg.value);
        qdb_seterr(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_setbusytimeout(qdb_hdl_t *hdl, int ms)
{
    int timeout, err;

    if (hdl != NULL && hdl->fd != -1) {
        timeout = ms;
        if (ms < 0) {
            qdb_seterr(hdl, -(err = EINVAL), -1);
        } else {
            if ((err = devctl(hdl->fd, DCMD_QDB_BUSYTIMEOUT, &timeout, sizeof(timeout), NULL)) == EOK) {
                if (ms != 0)
                    hdl->flags &= ~QDB_CONN_NONBLOCKING;
                else
                    hdl->flags |= QDB_CONN_NONBLOCKING;
                return qdb_seterr(hdl, 0, timeout);
            }
            qdb_seterr(hdl, err, -1);
        }
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

uint64_t qdb_last_insert_rowid(qdb_hdl_t *hdl, qdb_result_t *res)
{
    uint64_t rowid;
    int err;

    if (res != NULL && res->hdrlen != 0 && res->hdr->option0)
        return res->hdr->rowid;
    if (hdl == NULL || hdl->fd == -1) {
        err = ENODATA;
    } else if ((err = devctl(hdl->fd, DCMD_QDB_ROWID, &rowid, sizeof(rowid), NULL)) == EOK) {
        qdb_seterr(hdl, 0, 0);
        return rowid;
    } else {
        qdb_seterr(hdl, err, 0);
    }
    errno = err;
    return 0;
}

uint64_t qdb_rowchanges(qdb_hdl_t *hdl, qdb_result_t *res)
{
    uint64_t changes;
    int err;

    if (res != NULL && res->hdrlen != 0 && res->hdr->option1)
        return res->hdr->changes;
    if (hdl == NULL || hdl->fd == -1) {
        err = ENODATA;
    } else if ((err = devctl(hdl->fd, DCMD_QDB_ROWCHANGES, &changes, sizeof(changes), NULL)) == EOK) {
        qdb_seterr(hdl, 0, 0);
        return changes;
    } else {
        qdb_seterr(hdl, err, 0);
    }
    errno = err;
    return 0;
}

int qdb_vacuum(qdb_hdl_t *hdl, int flags)
{
    struct {
        int flags;
        int pad[3];
    } msg;
    int err;

    if (hdl != NULL && hdl->fd != -1) {
        msg.flags = flags;
        if ((err = devctl(hdl->fd, DCMD_QDB_VACUUM, &msg, sizeof(msg), NULL)) == EOK)
            return qdb_seterr(hdl, 0, 0);
        qdb_seterr(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_backup(qdb_hdl_t *hdl, int flags)
{
    struct {
        int flags;
        int pad[3];
    } msg;
    int err;

    if (hdl != NULL && hdl->fd != -1) {
        msg.flags = flags;
        if ((err = devctl(hdl->fd, DCMD_QDB_BACKUP, &msg, sizeof(msg), NULL)) == EOK)
            return qdb_seterr(hdl, 0, 0);
        qdb_seterr(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_bkcancel(qdb_hdl_t *hdl, int *info)
{
    int err;

    if (hdl != NULL && hdl->fd != -1) {
        if ((err = devctl(hdl->fd, DCMD_QDB_BKCANCEL, NULL, 0, info)) == EOK)
            return qdb_seterr(hdl, 0, 0);
        qdb_seterr(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_getdbsize(qdb_hdl_t *hdl, int db, int *pages, int *pagesize, int *freepages)
{
    struct {
        int db;
        int pages;
        int pagesize;
        int freepages;
    } msg;
    int err;

    if (hdl != NULL && hdl->fd != -1) {
        msg.db = db;
        if ((err = devctl(hdl->fd, DCMD_QDB_DBSIZE, &msg, sizeof(msg), NULL)) == EOK) {
            if (pages != NULL)
                *pages = msg.pages;
            if (pagesize != NULL)
                *pagesize = msg.pagesize;
            if (freepages != NULL)
                *freepages = msg.freepages;
            return qdb_seterr(hdl, 0, 0);
        }
        qdb_seterr(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_transaction(qdb_hdl_t *hdl, int type, const char *name)
{
    struct {
        int type;
        char name[60];
    } msg;
    int err;

    if (hdl != NULL && hdl->fd != -1) {
        msg.type = type;
        if (name != NULL && strlen(name) >= sizeof(msg.name)) {
            qdb_seterr(hdl, -(err = ENAMETOOLONG), -1);
        } else {
            strcpy(msg.name, name != NULL ? name : "");
            if ((err = devctl(hdl->fd, DCMD_QDB_TRANSACTION, &msg, sizeof(msg), NULL)) == EOK)
                return qdb_seterr(hdl, 0, 0);
            qdb_seterr(hdl, err, -1);
        }
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_collation(qdb_hdl_t *hdl, void *data, int len, int remove)
{
    int err;

    if (hdl != NULL && hdl->fd != -1) {
        if ((err = devctl(hdl->fd, remove ? DCMD_QDB_COLLATION + 1 : DCMD_QDB_COLLATION, data, len, NULL)) == EOK)
            return qdb_seterr(hdl, 0, 0);
        qdb_seterr(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_gettransstate(qdb_hdl_t *hdl)
{
    int state, err;

    if (hdl != NULL && hdl->fd != -1) {
        if ((err = devctl(hdl->fd, DCMD_QDB_TRANSSTATE, NULL, 0, &state)) == EOK)
            return qdb_seterr(hdl, 0, state);
        qdb_seterr(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_data_source(qdb_hdl_t *hdl, char *buf, unsigned size)
{
    struct {
        unsigned len;
        char data[0];
    } reply;
    iov_t iov[2];
    int *perr, err;

    perr = &errno;
    SETIOV(&iov[0], &reply.len, sizeof(reply.len));
    SETIOV(&iov[1], buf, size);
    if (hdl != NULL && hdl->fd != -1) {
        if ((err = devctlv(hdl->fd, DCMD_QDB_DATASOURCE, 0, 2, NULL, iov, NULL)) != EOK) {
            *perr = err;
        } else if (reply.len >= size) {
            errno = E2BIG;
        } else {
            return reply.len;
        }
    } else {
        err = ENOTCONN;
        errno = err;
    }
    return -1;
}

static qdb_result_t *query_async(qdb_hdl_t *hdl, const char *sql)
{
    return qdb_send(hdl, sql) != -1 ? qdb_getresult(hdl) : NULL;
}

static qdb_result_t *query_sync(qdb_hdl_t *hdl, const char *sql, int size)
{
    struct _io_write wmsg;
    struct _io_read rmsg;
    struct stat st;
    iov_t iov[5];
    char pad[8];
    qdb_result_t *res, *nres;
    int len, padlen, bufsize, n, err;

    len = strlen(sql);
    padlen = (len + sizeof(wmsg)) & 7;
    padlen = padlen ? 8 - padlen : 0;
    bufsize = size ? size + 40 : 2048;
    if ((res = malloc(sizeof(*res) + bufsize + 4)) != NULL) {
        wmsg.type = _IO_WRITE;
        wmsg.combine_len = (sizeof(wmsg) + len + padlen) | _IO_COMBINE_FLAG;
        wmsg.xtype = _IO_XTYPE_NONE;
        wmsg.nbytes = len;
        wmsg.zero = 0;
        rmsg.type = _IO_READ;
        rmsg.combine_len = sizeof(rmsg);
        rmsg.nbytes = bufsize + 4;
        rmsg.xtype = _IO_XTYPE_NONE;
        rmsg.zero = 0;
        SETIOV(&iov[0], &wmsg, sizeof(wmsg));
        SETIOV(&iov[1], sql, len);
        SETIOV(&iov[2], pad, padlen);
        SETIOV(&iov[3], &rmsg, sizeof(rmsg));
        SETIOV(&iov[4], res + 1, bufsize + 4);
        if ((n = MsgSendv(hdl->fd, iov, 4, iov + 4, 1)) != -1) {
            if (n <= bufsize) {
                if ((err = checkresult(res, n)) == 0)
                    return res;
                qdb_seterr(hdl, err, -1);
            } else if (fstat(hdl->fd, &st) == -1 || (nres = realloc(res, sizeof(*res) + (bufsize = st.st_size) + 4)) == NULL) {
                qdb_seterr(hdl, -(err = ENOMEM), -1);
            } else if (read(hdl->fd, (char *)(nres + 1) + n, bufsize - n + 4) != bufsize - n) {
                qdb_seterr(hdl, -(err = EIO), -1);
            } else {
                res = nres;
                if ((err = checkresult(res, n)) == 0)
                    return res;
                qdb_seterr(hdl, err, -1);
            }
        } else {
            err = errno;
            qdb_seterr(hdl, err, -1);
        }
        free(res);
    } else {
        qdb_seterr(hdl, -(err = ENOMEM), -1);
    }
    errno = err;
    return NULL;
}

qdb_result_t *qdb_query(qdb_hdl_t *hdl, int size, const char *format, ...)
{
    va_list ap;
    qdb_result_t *res;
    char *sql;
    int err;

    res = NULL;
    if (hdl != NULL && hdl->fd != -1) {
        va_start(ap, format);
        sql = qdb_vmprintf(format, ap);
        va_end(ap);
        if (sql != NULL) {
            if (hdl->flags & QDB_CONN_STMT_ASYNC)
                res = query_async(hdl, sql);
            else
                res = query_sync(hdl, sql, size);
            err = errno;
            free(sql);
        } else {
            qdb_seterr(hdl, -(err = ENOMEM), -1);
        }
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return res;
}

int qdb_stmt_free(qdb_hdl_t *hdl, int stmt)
{
    int err;

    if (stmt < 0) {
        err = EINVAL;
    } else if (hdl != NULL && hdl->fd != -1) {
        if ((err = devctl(hdl->fd, DCMD_QDB_STMT_FREE, &stmt, sizeof(stmt), NULL)) == EOK)
            return qdb_seterr(hdl, 0, 0);
        qdb_seterr(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_stmt_exec(qdb_hdl_t *hdl, int stmt, qdb_binding_t *bindings, uint8_t count)
{
    int size, n = 0, i, err;
    iov_t iov[count + 1];
    struct {
        int stmt;
        _uint16 count;
        _uint16 length;
        struct {
            int type;
            int index;
            int length;
        } b[0];
    } *msg;

    if (stmt < 0 || (bindings == NULL && count != 0)) {
        err = EINVAL;
    } else if (hdl != NULL && hdl->fd != -1) {
        size = sizeof(*msg) + count * sizeof(msg->b[0]);
        if ((msg = alloca(size)) == NULL) {
            errno = ENOMEM;
            return -1;
        }
        memset(msg, 0, size);
        msg->stmt = stmt;
        msg->count = count;
        SETIOV(&iov[n], msg, size);
        ++n;
        for (i = 0; i < count; ++i) {
            msg->b[i].type = bindings[i].type;
            msg->b[i].index = bindings[i].index;
            msg->b[i].length = bindings[i].length;
            msg->length += bindings[i].length;
            SETIOV(&iov[n], bindings[i].data, bindings[i].length);
            ++n;
        }
        if ((err = devctlv(hdl->fd, DCMD_QDB_STMT_EXEC, n, 0, iov, NULL, NULL)) == EOK)
            return qdb_seterr(hdl, 0, 0);
        qdb_seterr(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}

int qdb_stmt_init(qdb_hdl_t *hdl, const char *sql, int len)
{
    struct {
        int stmt;
        char data[0];
    } msg;
    iov_t siov[2], riov[1];
    int err;

    if (sql == NULL || len == 0) {
        err = EINVAL;
    } else if (hdl != NULL && hdl->fd != -1) {
        msg.stmt = len;
        SETIOV(&siov[0], &msg.stmt, sizeof(msg.stmt));
        SETIOV(&siov[1], sql, len);
        SETIOV(&riov[0], &msg.stmt, sizeof(msg.stmt));
        if ((err = devctlv(hdl->fd, DCMD_QDB_STMT_INIT, 2, 1, siov, riov, NULL)) == EOK)
            return msg.stmt;
        qdb_seterr(hdl, err, -1);
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}
