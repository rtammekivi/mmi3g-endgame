#include <errno.h>
#include <fcntl.h>
#include "qdb.h"

int qdb_parameters(qdb_hdl_t *hdl, int mask, int flags)
{
    int new, oflag, old, err, rc;

    if (hdl != NULL && hdl->fd != -1) {
        if (!(mask & ~(QDB_CONN_NONBLOCKING | QDB_CONN_STMT_ASYNC))) {
            err = hdl->flags;
            old = err & ~mask;
            new = old | (flags & mask);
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
