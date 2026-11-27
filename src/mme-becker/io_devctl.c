#include "mmeint.h"
#include <unistd.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/neutrino.h>

struct mme_ctx {
    char pad[0x80];
    void *cc;
};

struct mme_ocb {
    void *attr;
    int ioflag;
    char pad08[0x18 - 0x08];
    struct mme_ctx *ctx;
    char pad1c[0x1b04 - 0x1c];
    char hdl[1];
};

struct sync_status_msg {
    union {
        uint64_t msid;
        int count;
    } u;
    unsigned max;
};

struct stmt_msg {
    short n;
    char statement[1];
};

struct browse_msg {
    uint64_t folderid;
    uint64_t msid;
    int pad;
    char path[1];
};

struct copy_msg {
    uint64_t msid;
    uint64_t flags;
    unsigned src;
    unsigned srclen;
    unsigned dst;
    unsigned dstlen;
    unsigned name;
    unsigned namelen;
    char buf[1];
};

int mmpl_sync_get_status_allms(void *hdl, void *status, unsigned max);
int mmpl_sync_get_status(void *hdl, uint64_t msid, void *status);
int setup_unblocked(struct mme_ocb *ocb);
int is_unblocked(struct mme_ocb *ocb);
static int devctl_validate(resmgr_context_t *ctp, io_devctl_t *msg, struct stmt_msg *m) __asm__("FUN_081bd5c0");
int cc_getrepeat(void *cc, int a, int *repeat);
int cc_getrandom(void *cc, int a, int *random);
int cc_lang_media_set(void *cc, int ioflag, void *data);
int trk_new(void *hdl, const char *statement, int n, int repeat, int random, uint64_t *trksid);
int mmpl_set_files_permanent(void *hdl, int permanent, const char *statement);
int mme_get_event(struct mme_ocb *ocb, void *event);
int mme_get_play_status(struct mme_ocb *ocb, void *status);
int mediacopier_get_status(void *status);
int mme_getphoto(resmgr_context_t *ctp, void *hdl, void *data, int *nbytes, void **buf);
int browse_path(struct mme_ocb *ocb, uint64_t folderid, const char *path, uint64_t msid, uint64_t *newid);
int mediacopier_add(void *hdl, uint64_t msid, const char *src, const char *dst, const char *name, uint64_t flags);
int mediacopier_remove(void *hdl, const char *statement);
int mediacopier_enable(void *hdl, int id);
int mediacopier_disable(void *hdl, int id);
int lang_get(void *hdl, void *data, int *nbytes);
int lang_set(void *hdl, void *data);
int lang_media_get(void *hdl, void *data, int *nbytes);
int mme_dvd_get_disc_region(void *hdl, uint64_t msid, int *region);
int mme_dvd_set_drive_region(void *hdl, int region);
int mme_dvd_set_drive_parental_control(void *hdl, void *data);
int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
int iom_set_parental_control(const char *path, void *data);

int sync_status_get(resmgr_context_t *ctp, void *hdl, struct sync_status_msg *m, int *nbytes)
{
    unsigned n;
    unsigned r;
    unsigned left;

    if (m->u.msid == 0) {
        left = ctp->msg_max_size - ((char *)m + 8 - (char *)ctp->msg);
        n = left / 24;
        if (n > m->max)
            n = m->max;
        r = mmpl_sync_get_status_allms(hdl, &m->max, n);
        if (r != -1) {
            m->u.count = r;
            *nbytes = (r > n ? n : r) * 32;
            r = 0;
        }
    } else {
        r = mmpl_sync_get_status(hdl, m->u.msid, &m->max);
        if (r == 0) {
            m->u.count = 1;
            *nbytes = 32;
        }
    }
    return r;
}

#define MAX(a, b) ((a) > (b) ? (a) : (b))

int io_devctl(resmgr_context_t *ctp, io_devctl_t *msg, struct mme_ocb *ocb)
{
    struct _msg_info info;
    iov_t iov[2];
    int repeat;
    int random;
    uint64_t trksid;
    int nbytes;
    void *buf;
    uint64_t newid;
    int region;
    int status;
    int rc;
    int *data;

    status = iofunc_devctl_default(ctp, msg, (iofunc_ocb_t *)ocb);
    if (status != _RESMGR_DEFAULT)
        return status;
    iofunc_sync(ctp, (iofunc_ocb_t *)ocb, 2);
    if (setup_unblocked(ocb) == 1) {
        if (MsgInfo(ctp->rcvid, &info) != -1 && (info.flags & _NTO_MI_UNBLOCK_REQ))
            MsgError(ctp->rcvid, EINTR);
        return _RESMGR_NOREPLY;
    }
    rc = 0;
    nbytes = 0;
    status = 1;
    data = (int *)(&msg->i + 1);
    switch (msg->i.dcmd) {
    case 0xc0080528: {
        struct stmt_msg *m = (void *)data;

        if (verbose > 2)
            MME_LOG(5, "io_devctl", 133, 3, "RCV -> MME_DEVCTL_NEWTRKSESSION: \"statement=%s\"", m->statement ? m->statement : "NULL");
        status = devctl_validate(ctp, msg, m);
        if (status) {
            MME_LOG(2, "io_devctl", 137, 0, "statement %s did not validate.  failing it.  (%d)", m->statement, errno);
            errno = status;
            rc = -1;
            break;
        }
        if (cc_getrepeat(ocb->ctx->cc, 0, &repeat) == -1) {
            MME_LOG(2, "io_devctl", 144, 0, "Could not get current repeat setting");
            rc = -1;
            break;
        }
        if (cc_getrandom(ocb->ctx->cc, 0, &random) == -1) {
            MME_LOG(2, "io_devctl", 149, 0, "Could not get current random setting");
            rc = -1;
            break;
        }
        rc = trk_new(ocb->hdl, m->statement, m->n, repeat, random, &trksid);
        *(uint64_t *)m = trksid;
        nbytes = 8;
        status = 0;
        break;
    }
    case 0xc008054e: {
        struct stmt_msg *m = (void *)data;
        int permanent;

        if (verbose > 2)
            MME_LOG(5, "io_devctl", 170, 3, "RCV -> MME_DEVCTL_SET_FILES_PERMANENT: \"statement=%s\"", m->statement ? m->statement : "NULL");
        status = devctl_validate(ctp, msg, m);
        if (status) {
            MME_LOG(2, "io_devctl", 173, 0, "statement %s did not validate.  failing it.  (%d)", m->statement, errno);
            errno = status;
            rc = -1;
            break;
        }
        permanent = m->n != 0;
        rc = mmpl_set_files_permanent(ocb->hdl, permanent, m->statement);
        status = 0;
        break;
    }
    case 0xc058050f:
        if (verbose > 6)
            MME_LOG(5, "io_devctl", 190, 7, "RCV -> MME_DEVCTL_GET_EVENT");
        rc = mme_get_event(ocb, data);
        nbytes = 96;
        if (verbose > 6)
            MME_LOG(5, "io_devctl", 199, 7, "RTN <- MME_DEVCTL_GET_EVENT: \"rc=%d event_type=%d\"", rc, *data);
        status = 0;
        break;
    case 0xc020054b:
        if (verbose > 6)
            MME_LOG(5, "io_devctl", 203, 7, "RCV -> MME_DEVCTL_GET_PLAY_STATUS");
        rc = mme_get_play_status(ocb, data);
        nbytes = 32;
        status = 0;
        break;
    case 0xc030054c:
        if (verbose > 6)
            MME_LOG(5, "io_devctl", 211, 7, "RCV -> MME_DEVCTL_GET_COPY_STATUS");
        rc = mediacopier_get_status(data);
        nbytes = 48;
        status = 0;
        break;
    case 0xc0180510:
        if (verbose > 2)
            MME_LOG(5, "io_devctl", 219, 3, "RCV -> MME_DEVCTL_GETPHOTO");
        buf = 0;
        rc = mme_getphoto(ctp, ocb->hdl, data, &nbytes, &buf);
        if (rc != -1) {
            if (!buf) {
                nbytes += 16;
            } else {
                SETIOV(&iov[0], msg, 32);
                SETIOV(&iov[1], buf, nbytes);
                MsgReplyv(ctp->rcvid, 0, iov, 2);
                free(buf);
                return _RESMGR_NOREPLY;
            }
        }
        break;
    case 0xc018053f: {
        struct browse_msg *m = (void *)data;
        int len;
        int max;

        if (verbose > 2)
            MME_LOG(5, "io_devctl", 249, 3, "RCV -> MME_DEVCTL_BROWSE_ENTER_PATH: \"path=%s\"", m->path ? m->path : "NULL");
        len = ctp->size - (m->path - (char *)msg);
        max = ctp->msg_max_size - (m->path - (char *)ctp->msg);
        if (len > max || (len == max && m->path[len - 1] != 0)) {
            errno = 240;
            rc = -1;
            break;
        }
        if (len <= 0 || m->path[len - 1] != 0) {
            errno = EINVAL;
            rc = -1;
            break;
        }
        rc = browse_path(ocb, m->folderid, m->path, m->msid, &newid);
        m->folderid = newid;
        nbytes = 24;
        break;
    }
    case 0x80300516: {
        struct copy_msg *m = (void *)data;

        if (verbose > 2)
            MME_LOG(5, "io_devctl", 278, 3, "RCV -> MME_DEVCTL_MEDIACOPIER_ADD");
        if (&m->buf[MAX(MAX(m->src + m->srclen, m->dst + m->dstlen), m->name + m->namelen)] > (char *)ctp->msg + ctp->msg_max_size) {
            errno = 240;
            rc = -1;
            break;
        }
        if (m->srclen == 0 || m->dstlen == 0 || m->namelen == 0
            || m->buf[m->src + m->srclen - 1] != 0
            || m->buf[m->dst + m->dstlen - 1] != 0
            || m->buf[m->name + m->namelen - 1] != 0
            || (m->src + m->srclen > m->dst && m->src + m->srclen < m->dst + m->dstlen)
            || (m->dst + m->dstlen > m->name && m->dst + m->dstlen < m->name + m->namelen)
            || (m->name + m->namelen > m->src && m->name + m->namelen < m->src + m->srclen)
            || (m->name + m->namelen > m->dst && m->name + m->namelen < m->dst + m->dstlen)) {
            errno = EINVAL;
            rc = -1;
            break;
        }
        if (m->namelen > 1 && m->buf[m->name + m->namelen - 2] == ';') {
            m->buf[m->name + m->namelen - 2] = 0;
            m->namelen--;
        }
        rc = mediacopier_add(ocb->hdl, m->msid, &m->buf[m->src], &m->buf[m->dst], &m->buf[m->name], m->flags);
        break;
    }
    case 0xc008053d: {
        struct stmt_msg *m = (void *)data;

        if (verbose > 2)
            MME_LOG(5, "io_devctl", 363, 3, "RCV -> MME_DEVCTL_MEDIACOPIER_REMOVE: \"statement=%s\"", m->statement ? m->statement : "NULL");
        status = devctl_validate(ctp, msg, m);
        if (status) {
            errno = status;
            rc = -1;
            break;
        }
        rc = mediacopier_remove(ocb->hdl, m->statement);
        nbytes = 8;
        status = 1;
        break;
    }
    case 0xc108053b:
        if (verbose > 2)
            MME_LOG(5, "io_devctl", 376, 3, "RCV -> MME_DEVCTL_MEDIACOPIER_ENABLE");
        rc = mediacopier_enable(ocb->hdl, *data);
        nbytes = 264;
        break;
    case 0xc108053c:
        if (verbose > 2)
            MME_LOG(5, "io_devctl", 383, 3, "RCV -> MME_DEVCTL_MEDIACOPIER_DISABLE");
        rc = mediacopier_disable(ocb->hdl, *data);
        nbytes = 264;
        break;
    case 0xc0060544:
        if (verbose > 6)
            MME_LOG(5, "io_devctl", 390, 7, "RCV -> MME_DEVCTL_LANG_GET");
        rc = lang_get(ocb->hdl, data, &nbytes);
        break;
    case 0xc0060543:
        if (verbose > 2)
            MME_LOG(5, "io_devctl", 394, 3, "RCV -> MME_DEVCTL_LANG_SET");
        rc = lang_set(ocb->hdl, data);
        break;
    case 0xc0060547:
        if (verbose > 6)
            MME_LOG(5, "io_devctl", 398, 7, "RCV -> MME_DEVCTL_MEDIA_LANG_GET");
        rc = lang_media_get(ocb->hdl, data, &nbytes);
        break;
    case 0xc0060546:
        if (verbose > 2)
            MME_LOG(5, "io_devctl", 403, 3, "RCV -> MME_DEVCTL_MEDIA_LANG_SET");
        rc = cc_lang_media_set(ocb->ctx->cc, ocb->ioflag & 0xa0, data);
        break;
    case 0xc0100540:
        if (verbose > 6)
            MME_LOG(5, "io_devctl", 412, 7, "RCV -> MME_DEVCTL_SYNC_STATUS_GET");
        rc = sync_status_get(ctp, ocb->hdl, (void *)data, &nbytes);
        break;
    case 0xc0100549:
        if (verbose > 6)
            MME_LOG(5, "io_devctl", 420, 7, "RCV -> MME_DEVCTL_DVD_GET_DISC_REGION");
        rc = mme_dvd_get_disc_region(ocb->hdl, *(uint64_t *)data, &region);
        nbytes = 16;
        if (rc != -1)
            *data = region;
        break;
    case 0xc010054a:
        if (verbose > 2)
            MME_LOG(5, "io_devctl", 431, 3, "RCV -> MME_DEVCTL_DVD_SET_DRIVE_REGION");
        rc = mme_dvd_set_drive_region(ocb->hdl, data[2]);
        break;
    case 0x8004054d:
        if (verbose > 2)
            MME_LOG(5, "io_devctl", 437, 3, "RCV -> MME_DEVCTL_SET_PARENTAL_CONTROL");
        rc = mme_dvd_set_drive_parental_control(ocb->hdl, data);
        break;
    default:
        rc = -1;
        errno = ENOSYS;
        break;
    }
    if (is_unblocked(ocb) == 1)
        return _RESMGR_NOREPLY;
    if (rc == -1) {
        if (errno == 0)
            errno = EINVAL;
        return errno;
    }
    if (nbytes == 0)
        nbytes = 304;
    memset(&msg->o, 0, sizeof(msg->o));
    msg->o.ret_val = status;
    msg->o.nbytes = nbytes;
    ctp->status = 0;
    return _RESMGR_PTR(ctp, msg, nbytes + sizeof(msg->o));
}

static int devctl_validate(resmgr_context_t *ctp, io_devctl_t *msg, struct stmt_msg *m)
{
    int len;
    int max;
    char *p;

    len = ctp->size - (m->statement - (char *)msg);
    max = ctp->msg_max_size - (m->statement - (char *)ctp->msg);
    if (len > max || (len == max && *(m->statement + len - 1) != 0))
        return 240;
    if (len <= 0 || *(m->statement + len - 1) != 0)
        return EINVAL;
    if (len > 1) {
        p = m->statement + len - 2;
        if (*p == ';')
            *p = 0;
    }
    return 0;
}

int mme_dvd_set_drive_parental_control(void *hdl, void *data)
{
    void *res;
    int rc;
    int err;
    int n;
    char *path;

    rc = 0;
    err = 0;
    if (sql_exec(hdl, 333, "SELECT path FROM renderers", 0, 0, &res) == -1) {
        MME_LOG(2, "mme_dvd_set_drive_parental_control", 34, 0, "Could not get the path from the renderers table");
        return -1;
    }
    n = qdb_rows(res);
    if (n <= 0) {
        MME_LOG(2, "mme_dvd_set_drive_parental_control", 40, 0, "Unable to set parental control: no renderers found.");
        qdb_freeresult(res);
        return -1;
    }
    for (; n > 0; n--) {
        path = qdb_cell(res, n - 1, 0);
        if (path && iom_set_parental_control(path, data) == -1) {
            if (rc == 0) {
                rc = -1;
                err = errno;
            }
            MME_LOG(2, "mme_dvd_set_drive_parental_control", 55, 0, "Unable to set parental control on \"%s\": %s (%d).", path, strerror(errno), errno);
        }
    }
    qdb_freeresult(res);
    errno = err;
    return rc;
}
