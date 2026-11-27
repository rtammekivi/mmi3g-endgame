/* cflags: -gcc=2.95 -qnx -O1 -fno-delayed-branch */
#include "qdb_client.h"

int qdb_setflags(qdb_hdl_t *hdl, int mask, int flags)
{
    unsigned new;
    int oflag, err;

    if (hdl != NULL && hdl->fd != -1) {
        qdb_hdl_t *h = hdl;
        if (!(mask & ~(QDB_CONN_NONBLOCKING | QDB_CONN_TXN_SYNC))) {
            err = h->flags;
            new = flags;
            new = (err & ~mask) | (new & mask);
            oflag = (new & QDB_CONN_NONBLOCKING) ? O_NONBLOCK : 0;
            if (!(new & QDB_CONN_TXN_SYNC))
                oflag |= O_SYNC;
            if (fcntl(h->fd, F_SETFL, oflag) != -1) {
                h->flags = new;
                return qdb_seterror(h, 0, err);
            }
            err = errno;
            qdb_seterror(h, -err, -1);
        } else {
            err = EINVAL;
            qdb_seterror(h, -err, -1);
        }
    } else {
        err = ENOTCONN;
    }
    errno = err;
    return -1;
}
