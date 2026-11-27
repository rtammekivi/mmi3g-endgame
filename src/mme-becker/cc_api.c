#include "cc.h"

static int _setgenericvalue(struct cchdl *h, unsigned flags, int req, uint64_t a, uint64_t b);

struct cchdl *cc_connect(struct cc *cc)
{
    struct cchdl *h;

    if (cc == 0) {
        MME_LOG(1, "cc_connect", 44, 0, "Cannot connect to NULL");
        return 0;
    }
    if ((h = calloc(1, sizeof(*h))) == 0) {
        MME_LOG(1, "cc_connect", 50, 0, "Could not malloc cchdl");
        return 0;
    }
    if ((h->coid = ConnectAttach(0, 0, cc->chid, _NTO_SIDE_CHANNEL, 0)) == -1) {
        MME_LOG(1, "cc_connect", 56, 0, "Could not connect to controlcontext %lld", cc->id);
    } else {
        h->cc = cc;
        return h;
    }
    free(h);
    return 0;
}

int cc_disconnect(struct cchdl *h)
{
    if (ConnectDetach(h->coid) == -1)
        MME_LOG(2, "cc_disconnect", 70, 0, "Could not disconnect from cc");
    free(h);
    return 0;
}

int cc_destroy(struct cchdl *h)
{
    return _setgenericvalue(h, 0, 1, 0, 0);
}

int cc_play(struct cchdl *h, unsigned flags, uint64_t fid)
{
    return _setgenericvalue(h, flags, 2, fid, 0);
}

int cc_playfile(struct cchdl *h, unsigned flags, uint64_t fid, const char *file)
{
    struct cc_msg msg;
    struct sigevent ev;
    iov_t iov[3];
    uint64_t timeout;

    if (h == 0) {
        MME_LOG(2, "cc_playfile", 104, 0, "cchdl = NULL");
        return -1;
    }
    msg.req = 3;
    msg.flags = flags;
    SETIOV(&iov[0], &msg, sizeof(msg));
    SETIOV(&iov[1], &fid, sizeof(fid));
    SETIOV(&iov[2], file, strlen(file) + 1);
    if (flags & 0x80) {
        SIGEV_UNBLOCK_INIT(&ev);
        timeout = 0;
        TimerTimeout(CLOCK_REALTIME, _NTO_TIMEOUT_SEND, &ev, &timeout, 0);
    }
    if (MsgSendv(h->coid, iov, 3, 0, 0) == -1) {
        if (errno == ETIMEDOUT) {
            errno = EAGAIN;
            return -1;
        }
        MME_LOG(2, "cc_playfile", 125, 0, "Send Error for request=%d, errno %d", 3, errno);
        return -1;
    }
    return 0;
}

int cc_play_at(struct cchdl *h, unsigned flags, unsigned title, unsigned chapter)
{
    return _setgenericvalue(h, flags, 0x22, title, chapter);
}

int cc_playbookmark(struct cchdl *h, unsigned flags, uint64_t bmid)
{
    return _setgenericvalue(h, flags, 0x1a, bmid, 0);
}

int cc_next(struct cchdl *h, unsigned flags)
{
    return _setgenericvalue(h, flags, 0xb, 0, 0);
}

int cc_prev(struct cchdl *h, unsigned flags)
{
    return _setgenericvalue(h, flags, 10, 0, 0);
}

int cc_mediachange(struct cchdl *h, unsigned flags, uint64_t msid)
{
    return _setgenericvalue(h, flags, 0x26, msid, 0);
}

int cc_stop(struct cchdl *h, unsigned flags, uint64_t fid)
{
    int r;

    if (fid == 0) {
        atomic_add(&h->cc->stop_pending, 1);
        if ((r = _setgenericvalue(h, flags, 5, 0, 0)) != 0)
            atomic_sub(&h->cc->stop_pending, 1);
        return r;
    }
    r = _setgenericvalue(h, flags, 0x24, fid, 0);
    return r;
}

int cc_setspeed(struct cchdl *h, unsigned flags, int speed)
{
    return _setgenericvalue(h, flags, 4, speed, 0);
}

int cc_getspeed(struct cchdl *h, unsigned flags, int *speed)
{
    if (pthread_mutex_lock(&h->cc->cache_mutex) != 0) {
        MME_LOG(1, "cc_getspeed", 196, 0, "Could not lock read cache mutex");
        return -1;
    }
    *speed = h->cc->speed;
    pthread_mutex_unlock(&h->cc->cache_mutex);
    return 0;
}

int cc_getplayinginfo(struct cchdl *h, unsigned flags, struct cc_playinginfo *info)
{
    if (pthread_mutex_lock(&h->cc->cache_mutex) != 0) {
        MME_LOG(1, "cc_getplayinginfo", 205, 0, "Could not lock read cache mutex");
        return -1;
    }
    if (h->cc->status.state != 7)
        *info = h->cc->playinginfo;
    else
        memset(info, 0, sizeof(*info));
    pthread_mutex_unlock(&h->cc->cache_mutex);
    return 0;
}

int cc_setautopause(struct cchdl *h, unsigned flags, char on)
{
    if (on)
        return _setgenericvalue(h, flags, 7, 1, 0);
    return _setgenericvalue(h, flags, 7, 0, 0);
}

int cc_getautopause(struct cchdl *h, unsigned flags, char *on)
{
    if (pthread_mutex_lock(&h->cc->cache_mutex) != 0) {
        MME_LOG(1, "cc_getautopause", 228, 0, "Could not lock read cache mutex");
        return -1;
    }
    *on = h->cc->autopause;
    pthread_mutex_unlock(&h->cc->cache_mutex);
    return 0;
}

int cc_button(struct cchdl *h, unsigned flags, int button)
{
    return _setgenericvalue(h, flags, 6, button, 0);
}

int cc_setnotifyinterval(struct cchdl *h, unsigned flags, uint64_t interval)
{
    return _setgenericvalue(h, flags, 0x14, interval, 0);
}

int cc_getstatus(struct cchdl *h, unsigned flags, struct cc_status *st)
{
    if (pthread_mutex_lock(&h->cc->cache_mutex) != 0) {
        MME_LOG(1, "cc_getstatus", 255, 0, "Could not lock read cache mutex");
        return -1;
    }
    if (h->cc->status.state != 7)
        *st = h->cc->status;
    else {
        memset(st, 0, sizeof(*st));
        st->state = 7;
    }
    pthread_mutex_unlock(&h->cc->cache_mutex);
    return 0;
}

int cc_seektotime(struct cchdl *h, unsigned flags, uint64_t ms)
{
    return _setgenericvalue(h, flags, 9, ms, 0);
}

int cc_seektitlechapter(struct cchdl *h, unsigned flags, uint64_t title, uint64_t chapter)
{
    return _setgenericvalue(h, flags, 0x1f, title, chapter);
}

int cc_trkview_info(struct cchdl *h, unsigned flags, unsigned tvid, unsigned reserved, struct cc_trkview_info *info)
{
    memset(info, 0, sizeof(*info));
    if (pthread_mutex_lock(&h->cc->cache_mutex) != 0) {
        MME_LOG(1, "cc_trkview_info", 282, 0, "Could not lock read cache mutex");
    } else {
        info->trksession = h->cc->trksession;
        info->count = h->cc->trkcount;
        info->index = h->cc->trkindex;
        info->count2 = h->cc->trkcount2;
        info->index2 = h->cc->trkindex2;
        pthread_mutex_unlock(&h->cc->cache_mutex);
        if (tvid == 0 || tvid == info->count)
            return 0;
        errno = 48;
    }
    return -1;
}

int cc_setscanmode(struct cchdl *h, unsigned flags, uint64_t mode)
{
    return _setgenericvalue(h, flags, 0xc, mode, 0);
}

int cc_getscanmode(struct cchdl *h, unsigned flags, uint64_t *mode)
{
    if (pthread_mutex_lock(&h->cc->cache_mutex) != 0) {
        MME_LOG(1, "cc_getscanmode", 309, 0, "Could not lock read cache mutex");
        return -1;
    }
    *mode = h->cc->scanmode;
    pthread_mutex_unlock(&h->cc->cache_mutex);
    return 0;
}

int cc_resumemsid(struct cchdl *h, unsigned flags, uint64_t msid)
{
    return _setgenericvalue(h, flags, 0xd, msid, 0);
}

int cc_trkview_update(struct cchdl *h, unsigned flags)
{
    return _setgenericvalue(h, flags, 0x23, 0, 0);
}

int cc_gettrksessioninfo(struct cchdl *h, unsigned flags, uint64_t *trksession, uint64_t *count, uint64_t *index)
{
    if (pthread_mutex_lock(&h->cc->cache_mutex) != 0) {
        MME_LOG(1, "cc_gettrksessioninfo", 336, 0, "Could not lock read cache mutex");
        return -1;
    }
    if (trksession)
        *trksession = h->cc->trksession;
    if (count) {
        if (h->cc->trkcount2 != 0)
            *count = h->cc->trkcount2;
        else
            *count = h->cc->trkcount;
    }
    if (index) {
        if (h->cc->trkindex2 != 0)
            *index = h->cc->trkindex2;
        else
            *index = h->cc->trkindex;
    }
    pthread_mutex_unlock(&h->cc->cache_mutex);
    return 0;
}

int cc_settrksession(struct cchdl *h, unsigned flags, uint64_t trksession)
{
    return _setgenericvalue(h, flags, 0xe, trksession, h->cc->playinginfo.fid);
}

int cc_trksessionsavestate(struct cchdl *h, unsigned flags)
{
    return _setgenericvalue(h, flags, 0x15, 0, 0);
}

int cc_trksessionresumestate(struct cchdl *h, unsigned flags)
{
    return _setgenericvalue(h, flags, 0x16, 0, 0);
}

int cc_trksessionsetmsid(struct cchdl *h, unsigned flags, uint64_t msid)
{
    return _setgenericvalue(h, flags, 0x17, msid, 0);
}

int cc_setrandom(struct cchdl *h, unsigned flags, unsigned mode)
{
    return _setgenericvalue(h, flags, 0xf, mode, 0);
}

int cc_getrandom(struct cchdl *h, unsigned flags, unsigned *mode)
{
    if (pthread_mutex_lock(&h->cc->cache_mutex) != 0) {
        MME_LOG(1, "cc_getrandom", 394, 0, "Could not lock read cache mutex");
        return -1;
    }
    *mode = h->cc->random;
    pthread_mutex_unlock(&h->cc->cache_mutex);
    return 0;
}

int cc_setrepeat(struct cchdl *h, unsigned flags, unsigned mode)
{
    return _setgenericvalue(h, flags, 0x10, mode, 0);
}

int cc_getrepeat(struct cchdl *h, unsigned flags, unsigned *mode)
{
    if (pthread_mutex_lock(&h->cc->cache_mutex) != 0) {
        MME_LOG(1, "cc_getrepeat", 407, 0, "Could not lock read cache mutex");
        return -1;
    }
    *mode = h->cc->repeat;
    pthread_mutex_unlock(&h->cc->cache_mutex);
    return 0;
}

int cc_bookmarkcreate(struct cchdl *h, unsigned flags, const char *name, uint64_t *bmid)
{
    struct cc_bmmsg msg;
    struct sigevent ev;
    uint64_t timeout;

    if (h == 0) {
        MME_LOG(2, "cc_bookmarkcreate", 422, 0, "cchdl = NULL");
        return -1;
    }
    memset(&msg, 0, sizeof(msg));
    msg.req = 0x18;
    msg.flags = flags;
    strncpy(msg.name, name, sizeof(msg.name));
    msg.name[sizeof(msg.name) - 1] = 0;
    if (flags & 0x80) {
        SIGEV_UNBLOCK_INIT(&ev);
        timeout = 0;
        TimerTimeout(CLOCK_REALTIME, _NTO_TIMEOUT_SEND, &ev, &timeout, 0);
    }
    if (MsgSend(h->coid, &msg, sizeof(msg), &msg, sizeof(*bmid)) == -1) {
        if (errno == ETIMEDOUT) {
            errno = EAGAIN;
            return -1;
        }
        MME_LOG(2, "cc_bookmarkcreate", 445, 0, "Send Error for request=%d, errno %d", msg.req, errno);
        return -1;
    }
    *bmid = msg.hdr[0];
    return 0;
}

int cc_bookmarkdelete(struct cchdl *h, unsigned flags, uint64_t bmid, uint64_t fid)
{
    struct cc_bmmsg msg;
    struct sigevent ev;
    uint64_t timeout;

    if (h == 0) {
        MME_LOG(2, "cc_bookmarkdelete", 461, 0, "cchdl = NULL");
        return -1;
    }
    memset(&msg, 0, sizeof(msg));
    msg.req = 0x19;
    msg.flags = flags;
    msg.fid = fid;
    msg.bmid = bmid;
    if (flags & 0x80) {
        SIGEV_UNBLOCK_INIT(&ev);
        timeout = 0;
        TimerTimeout(CLOCK_REALTIME, _NTO_TIMEOUT_SEND, &ev, &timeout, 0);
    }
    if (MsgSend(h->coid, &msg, sizeof(msg), &msg, 8) == -1) {
        if (errno == ETIMEDOUT) {
            errno = EAGAIN;
            return -1;
        }
        MME_LOG(2, "cc_bookmarkdelete", 483, 0, "Send Error for request=%d, errno %d", msg.req, errno);
        return -1;
    }
    return 0;
}

static int _sendmsg(struct cchdl *h, unsigned flags, int req, void *data, int hdrlen, int datalen, void *reply, int replylen)
{
    struct cc_msg msg;
    struct sigevent ev;
    iov_t siov[2];
    iov_t riov;
    uint64_t timeout;
    int sparts = 1;
    int rparts = 0;
    int r;

    msg.req = req;
    msg.flags = flags;
    SETIOV(&siov[0], &msg, hdrlen);
    if (hdrlen == 0)
        siov[0].iov_len = sizeof(msg);
    if (data && datalen) {
        sparts++;
        SETIOV(&siov[1], data, datalen);
    }
    if (reply && replylen) {
        rparts = 1;
        SETIOV(&riov, reply, replylen);
    }
    if (flags & 0x80) {
        SIGEV_UNBLOCK_INIT(&ev);
        timeout = 0;
        TimerTimeout(CLOCK_REALTIME, _NTO_TIMEOUT_SEND, &ev, &timeout, 0);
    }
    if ((r = MsgSendv(h->coid, siov, sparts, rparts ? &riov : 0, rparts)) == -1) {
        if (errno == ETIMEDOUT) {
            errno = EAGAIN;
            return r;
        }
        return -1;
    }
    return 0;
}

int cc_getvideo(struct cchdl *h, unsigned flags, void *video, void *status)
{
    return _sendmsg(h, flags, 0x11, video, 0x18, 0x50, status, 0x68);
}

int cc_setvideo(struct cchdl *h, unsigned flags, void *video)
{
    return _sendmsg(h, flags, 0x12, video, 0x18, 0x50, 0, 0);
}

int cc_getdvdstatus(struct cchdl *h, unsigned flags, void *status)
{
    return _sendmsg(h, flags, 0x13, 0, 0, 0, status, 0x50);
}

int cc_getaudiostatus(struct cchdl *h, unsigned flags, void *status)
{
    return _sendmsg(h, flags, 0x21, 0, 0, 0, status, 0x40);
}

int cc_gettitlechapter(struct cchdl *h, unsigned flags, uint64_t *title, uint64_t *chapter, uint64_t *titles, uint64_t *chapters)
{
    struct cc_titlechapter tc;
    int r;

    if ((r = _sendmsg(h, flags, 0x20, 0, 0, 0, &tc, sizeof(tc))) == 0) {
        *title = tc.title;
        *chapter = tc.chapter;
        *titles = tc.titles;
        *chapters = tc.chapters;
    }
    return r;
}

int cc_setoutputattr(struct cchdl *h, unsigned flags, uint64_t outputid, struct cc_outputattr *attr)
{
    struct cc_attrmsg msg;
    struct sigevent ev;
    uint64_t timeout;

    if (h == 0) {
        MME_LOG(2, "cc_setoutputattr", 597, 0, "cchdl = NULL");
        return -1;
    }
    msg.hdr[0] = 0;
    msg.hdr[1] = 0;
    msg.u.cmd = 0;
    msg.attr.b = 0;
    msg.attr.c = 0;
    msg.u.s.req = 8;
    msg.u.s.flags = flags;
    msg.outputid = outputid;
    msg.attr = *attr;
    if (flags & 0x80) {
        SIGEV_UNBLOCK_INIT(&ev);
        timeout = 0;
        TimerTimeout(CLOCK_REALTIME, _NTO_TIMEOUT_SEND, &ev, &timeout, 0);
    }
    if (MsgSend(h->coid, &msg, sizeof(msg), 0, 0) == -1) {
        if (errno == ETIMEDOUT) {
            errno = EAGAIN;
            return -1;
        }
        MME_LOG(2, "cc_setoutputattr", 620, 0, "Send Error for request=%d, errno %d", 8, errno);
        return -1;
    }
    return 0;
}

int cc_getoutputattr(struct cchdl *h, unsigned flags, void *db, void *attr, uint64_t outputid)
{
    struct sql_arg arg;
    void *res;

    if (outputid == 0) {
        arg.idx = 1;
        arg.type = 1;
        arg.len = 8;
        arg.data = &h->cc->id;
        if (sql_exec(db, 329, "SELECT min(outputdeviceid) AS mmeid FROM zoneoutputs  WHERE zoneid=(SELECT zoneid FROM controlcontexts WHERE ccid=?1) LIMIT 1;", &arg, 1, &res) == -1) {
            MME_LOG(2, "cc_getoutputattr", 648, 0, "Could not get first output device in CC %lld's zone", h->cc->id);
            return -1;
        }
        if (qdb_rows(res) == 0) {
            if (verbose > 0)
                MME_LOG(3, "cc_getoutputattr", 652, 1, "No output devices to get volume for");
            qdb_freeresult(res);
            return -1;
        }
        outputid = *(uint64_t *)qdb_cell(res, 0, 0);
        qdb_freeresult(res);
    } else {
        arg.idx = 1;
        arg.type = 1;
        arg.len = 8;
        arg.data = &outputid;
        if (sql_exec(db, 330, "SELECT 1 FROM outputdevices WHERE outputdeviceid=?1;", &arg, 1, &res) == -1) {
            MME_LOG(2, "cc_getoutputattr", 666, 0, "Could not verify that outputdeviceid %lld exists", outputid);
            return -1;
        }
        if (qdb_rows(res) == 0) {
            if (verbose > 0)
                MME_LOG(3, "cc_getoutputattr", 670, 1, "No such output device id");
            qdb_freeresult(res);
            errno = EINVAL;
            return -1;
        }
        qdb_freeresult(res);
    }
    return outputdevices_getattr(db, h->cc->outputs, outputid, attr);
}

int cc_outputsetpermanent(struct cchdl *h, unsigned flags, void **db, unsigned permanent, uint64_t outputid)
{
    struct sql_arg args[2];

    if (permanent > 1) {
        MME_LOG(2, "cc_outputsetpermanent", 692, 0, "Invalid permanent value %d passed in to output set permanent", permanent);
        errno = EINVAL;
        return -1;
    }
    args[0].idx = 1;
    args[0].type = 1;
    args[0].value = (int)permanent;
    args[0].len = 8;
    args[0].data = &args[0].value;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &outputid;
    if (sql_exec(db, 331, "UPDATE outputdevices   SET permanent=?1 WHERE outputdeviceid=?2;", args, 2, 0) == -1) {
        MME_LOG(2, "cc_outputsetpermanent", 706, 0, "Could not set outputdeviceid %llu to permanent=%d", outputid, permanent);
        return -1;
    }
    if (qdb_rowchanges(*db, 0) != 1) {
        MME_LOG(2, "cc_outputsetpermanent", 713, 0, "Failed to set permanent value to %d for outputid %lld.  Verify that the output device exists", permanent, outputid);
        errno = ENODATA;
        return -1;
    }
    return 0;
}

struct cc_md {
    int id;
    struct cc_mdparse {
        int a;
        int b;
        int count;
    } p;
};

int cc_trkview_metadata(struct cchdl *h, unsigned flags, struct cc_md *md, unsigned reserved, unsigned tvid, unsigned index, unsigned reserved2, int arg, int *count)
{
    char path[0x400];
    int fd;
    int len;
    uint64_t msid, trkcount, mflags;

    if (pthread_mutex_lock(&h->cc->cache_mutex) != 0) {
        MME_LOG(1, "cc_trkview_metadata", 728, 0, "Could not lock read cache mutex");
        return -1;
    }
    trkcount = h->cc->trkcount;
    mflags = h->cc->playinginfo.flags;
    msid = h->cc->playinginfo.msid;
    if (trkcount != tvid || !(mflags & 0x8000)) {
        pthread_mutex_unlock(&h->cc->cache_mutex);
        errno = ENOTSUP;
        return -1;
    }
    pthread_mutex_unlock(&h->cc->cache_mutex);
    if (mme_ms_mountpath_get(msid, path, sizeof(path)) == -1)
        return -1;
    len = strlen(path);
    snprintf(path + len, sizeof(path) - len, "/.FS_info./playback/song~%u", index - 1);
    if ((fd = open(path, O_RDONLY)) == -1)
        return -1;
    md->p.count = 0;
    metadata_parse(&md->p, &fd, arg);
    close(fd);
    *count = md->p.count;
    return 0;
}

int cc_outputattach(struct cchdl *h, unsigned flags, uint64_t outputid, uint64_t arg)
{
    return _setgenericvalue(h, flags, 0x1b, outputid, arg);
}

int cc_outputdetach(struct cchdl *h, unsigned flags, uint64_t outputid, uint64_t arg)
{
    return _setgenericvalue(h, flags, 0x1c, outputid, arg);
}

int cc_setzone(struct cchdl *h, unsigned flags, uint64_t zoneid)
{
    return _setgenericvalue(h, flags, 0x1d, zoneid, 0);
}

int cc_getzone(struct cchdl *h, unsigned flags, uint64_t *zoneid)
{
    if (pthread_mutex_lock(&h->cc->cache_mutex) != 0) {
        MME_LOG(1, "cc_getzone", 782, 0, "Could not lock read cache mutex");
        return -1;
    }
    *zoneid = h->cc->zoneid;
    pthread_mutex_unlock(&h->cc->cache_mutex);
    return 0;
}

int cc_createzone(struct cchdl *h, unsigned flags, void **db, const char *name, uint64_t *zoneid)
{
    struct sql_arg arg;

    if (name == 0) {
        MME_LOG(2, "cc_createzone", 795, 0, "Invalid name NULL passed in create zone");
        errno = EINVAL;
        return -1;
    }
    arg.idx = 1;
    arg.type = 3;
    arg.len = strlen(name);
    arg.data = (void *)name;
    if (sql_exec(db, 332, "INSERT INTO zones(name) VALUES(?1);", &arg, 1, 0) == -1) {
        MME_LOG(2, "cc_createzone", 804, 0, "Could not create zone '%s'", name);
        return -1;
    }
    *zoneid = qdb_last_insert_rowid(*db, 0);
    if (*zoneid == 0)
        return -1;
    return 0;
}

int cc_deletezone(struct cchdl *h, unsigned flags, uint64_t zoneid)
{
    return _setgenericvalue(h, flags, 0x1e, zoneid, 0);
}

static int _setgenericvalue(struct cchdl *h, unsigned flags, int req, uint64_t a, uint64_t b)
{
    struct cc_genmsg msg;
    struct sigevent ev;
    uint64_t timeout;
    int r;

    if (h == 0) {
        MME_LOG(2, "_setgenericvalue", 830, 0, "cchdl = NULL");
        return -1;
    }
    msg.hdr[0] = 0;
    msg.hdr[1] = 0;
    msg.u.cmd = 0;
    msg.pad = 0;
    msg.u.s.req = req;
    msg.u.s.flags = flags;
    msg.a = a;
    msg.b = b;
    if (flags & 0x80) {
        SIGEV_UNBLOCK_INIT(&ev);
        timeout = 0;
        TimerTimeout(CLOCK_REALTIME, _NTO_TIMEOUT_SEND, &ev, &timeout, 0);
    }
    if ((r = MsgSend(h->coid, &msg, sizeof(msg), &msg, 24)) == -1) {
        if (errno == ETIMEDOUT) {
            errno = EAGAIN;
            return r;
        }
        MME_LOG(2, "_setgenericvalue", 852, 0, "Send Error for request=%d, value=%lld.  errno %d", req, a, errno);
        return -1;
    }
    return 0;
}

int cc_lang_media_set(struct cchdl *h, unsigned flags, const char *lang)
{
    struct cc_langmsg msg;
    struct sigevent ev;
    uint64_t timeout;
    int r;

    if (h == 0) {
        MME_LOG(2, "cc_lang_media_set", 867, 0, "cchdl = NULL");
        return -1;
    }
    msg.hdr[0] = 0;
    msg.hdr[1] = 0;
    msg.u.cmd = 0;
    msg.l.v = 0;
    msg.u.s.req = 0x25;
    msg.u.s.flags = flags;
    strncpy(msg.l.lang, lang, 6);
    msg.l.lang[5] = 0;
    if (flags & 0x80) {
        SIGEV_UNBLOCK_INIT(&ev);
        timeout = 0;
        TimerTimeout(CLOCK_REALTIME, _NTO_TIMEOUT_SEND, &ev, &timeout, 0);
    }
    if ((r = MsgSend(h->coid, &msg, sizeof(msg), 0, 0)) == -1) {
        if (errno == ETIMEDOUT) {
            errno = EAGAIN;
            return r;
        }
        return -1;
    }
    return 0;
}

int cc_trkview_flush(struct cchdl *h, unsigned flags)
{
    return _setgenericvalue(h, flags, 0x27, 0, 0);
}
