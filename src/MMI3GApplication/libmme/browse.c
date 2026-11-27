/* cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "mme_client.h"

int mme_browse_start(mme_hdl_t *hdl, const char *dbname, uint64_t msid)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[2];
        uint64_t msid;
    } msg;
    int rc;
    if (msid == 0) {
        errno = 22;
        return -1;
    }
    if (hdl->browse_msid != 0 || hdl->db != 0) {
        errno = 16;
        return -1;
    }
    MME_HDR(msg.hdr, 23, sizeof(msg));
    msg.msid = msid;
    if ((rc = MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0)) == -1)
        return rc;
    if ((hdl->db = qdb_connect(dbname, 0)) == 0) {
        mme_browse_end(hdl);
        hdl->browse_msid = 0;
        return -1;
    }
    hdl->browse_msid = msid;
    hdl->browse_bid = 0;
    return rc;
}

int mme_browse_end(mme_hdl_t *hdl)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[4];
    } msg;
    int rc;
    if (hdl->browse_msid == 0) {
        errno = 22;
        return -1;
    }
    MME_HDR(msg.hdr, 24, sizeof(msg));
    if ((rc = MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0)) == -1)
        return -1;
    qdb_disconnect(hdl->db);
    hdl->browse_msid = 0;
    hdl->db = 0;
    return rc;
}

int mme_browse_root(mme_hdl_t *hdl, uint64_t *bid)
{
    qdb_result_t *res;
    int rows;
    int rc;
    if (hdl->browse_msid == 0 || hdl->db == 0) {
        errno = 22;
        return -1;
    }
    if ((rc = qdb_statement(hdl->db, browse_root_sql, hdl->browse_msid)) == -1)
        return rc;
    if ((res = qdb_getresult(hdl->db)) == 0)
        return -1;
    if ((rows = qdb_rows(res)) != 1) {
        qdb_freeresult(res);
        return -1;
    }
    *bid = *(uint64_t *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    return rows;
}

int mme_browse_current(mme_hdl_t *hdl, uint64_t *bid)
{
    if (hdl->browse_msid == 0 || bid == 0) {
        errno = 22;
        return -1;
    }
    *bid = hdl->browse_bid;
    return 1;
}

int mme_browse_lookup(mme_hdl_t *hdl, const char *name, uint64_t *bid)
{
    qdb_result_t *res;
    int rows;
    int rc;
    if (hdl->browse_msid == 0 || hdl->db == 0) {
        errno = 22;
        return -1;
    }
    if ((rc = qdb_statement(hdl->db, browse_name_sql, name, hdl->browse_msid)) == -1)
        return rc;
    if ((res = qdb_getresult(hdl->db)) == 0)
        return -1;
    if ((rows = qdb_rows(res)) != 1) {
        qdb_freeresult(res);
        return -1;
    }
    *bid = *(uint64_t *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    return rows;
}

int mme_browse_back(mme_hdl_t *hdl, uint64_t *bid)
{
    union {
        struct {
            struct mme_msg_hdr hdr;
            int pad[2];
            uint64_t bid;
        } i;
        struct {
            int pad[2];
            uint64_t bid;
        } o;
    } msg;
    int rc;
    if (hdl->browse_msid == 0 || bid == 0) {
        errno = 22;
        return -1;
    }
    MME_HDR(msg.i.hdr, 27, sizeof(msg.i));
    msg.i.bid = hdl->browse_bid;
    if ((rc = MsgSend(hdl->fd, &msg, sizeof(msg.i), &msg, sizeof(msg.o))) == -1)
        return -1;
    *bid = msg.o.bid;
    hdl->browse_bid = msg.o.bid;
    return rc;
}

int mme_browse_enter(mme_hdl_t *hdl, uint64_t bid)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[2];
        uint64_t bid;
    } msg;
    int rc;
    if (hdl->browse_msid == 0 || bid == 0) {
        errno = 22;
        return -1;
    }
    MME_HDR(msg.hdr, 25, sizeof(msg));
    msg.bid = bid;
    if ((rc = MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0)) == -1)
        return -1;
    hdl->browse_bid = bid;
    return rc;
}

int mme_browse_enter_path(mme_hdl_t *hdl, const char *path, uint64_t *bid)
{
    struct {
        uint64_t msid;
        uint64_t bid;
        uint64_t zero;
    } data;
    iov_t siov[2];
    iov_t riov[1];
    int rc;
    if (hdl->browse_msid == 0 || path == 0) {
        errno = 22;
        return -1;
    }
    data.zero = 0;
    data.bid = hdl->browse_bid;
    data.msid = hdl->browse_msid;
    SETIOV(&siov[0], &data, 20);
    SETIOV(&siov[1], path, strlen(path) + 1);
    SETIOV(&riov[0], &hdl->browse_bid, sizeof(hdl->browse_bid));
    if ((rc = devctlv(hdl->fd, 0xc018053f, 2, 1, siov, riov, 0)) != 0) {
        errno = rc;
        return -1;
    }
    if (bid != 0)
        *bid = hdl->browse_bid;
    return 0;
}
