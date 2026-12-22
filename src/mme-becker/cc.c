#include "cc.h"

struct cc_resmap {
    int value;
    const char *name;
    int len;
};

struct cc_resmap cc_randommodes[] = {
    { 0, "off", sizeof("off") },
    { 1, "tracks", sizeof("tracks") },
    { 2, "albums", sizeof("albums") },
    { 3, "folder", sizeof("folder") },
    { 4, "subfolder", sizeof("subfolder") },
    { 0, 0, 0 },
};

struct cc_resmap cc_repeatmodes[] = {
    { 0, "off", sizeof("off") },
    { 1, "track", sizeof("track") },
    { 2, "all", sizeof("all") },
    { 3, "folder", sizeof("folder") },
    { 4, "subfolder", sizeof("subfolder") },
    { 0, 0, 0 },
};

static int iom_resource_max_len;

int _getresource(struct cc *cc, struct cc_resmap *map, const char *name, int *value) __asm__("FUN_081afa60");

int _getresource(struct cc *cc, struct cc_resmap *map, const char *name, int *value)
{
    char *buf;
    int len;
    int i;

    buf = alloca(iom_resource_max_len);
    if (buf == 0) {
        MME_LOG(2, "_getresource", 255, 0, "Error with alloca: %s", strerror(errno));
        return -1;
    }
    if ((len = iom_get_resource(cc->graph, name, buf, iom_resource_max_len)) == -1) {
        MME_LOG(2, "_getresource", 263, 0, "Could not get %s setting from io-media %s", name, strerror(errno));
        return -1;
    }
    if (len > iom_resource_max_len) {
        MME_LOG(2, "_getresource", 269, 0, "Unknown string (len %d) returned for resource %s: %s", len, name, buf);
        return -1;
    }
    for (i = 0; map[i].name; i++) {
        if (strncmp(map[i].name, buf, iom_resource_max_len) == 0) {
            *value = map[i].value;
            return 0;
        }
    }
    MME_LOG(2, "_getresource", 280, 0, "Unknown string returned for resource %s: %s", name, buf);
    errno = EINVAL;
    return -1;
}

int cc_global_init(void)
{
    unsigned i = 0;
    int max = -1;
    int len;

    for (; i < 5; i++) {
        len = strlen(cc_randommodes[i].name);
        if (max < len)
            max = len;
    }
    for (i = 0; i < 5; i++) {
        len = strlen(cc_randommodes[i].name);
        if (max < len)
            max = len;
    }
    iom_resource_max_len = max + 1;
    if (verbose > 2)
        MME_LOG(5, "cc_global_init", 304, 3, "mme_iom_resource_max_len %d", iom_resource_max_len);
    return 0;
}

struct cc *cc_create(unsigned id, const char *name, uint64_t zone)
{
    struct cc *cc;
    pthread_attr_t attr;

    if ((cc = calloc(1, sizeof(*cc))) == 0) {
        MME_LOG(1, "cc_create", 324, 0, "Could not allocate cc");
        return 0;
    }
    if ((cc->name = strdup(name)) == 0) {
        MME_LOG(1, "cc_create", 329, 0, "Could not allocate cc->name for ccid %d", id);
        free(cc);
        return 0;
    }
    cc->id = id;
    cc->zone = zone;
    cc->current_fid = 0;
    cc->trkcache_index = -1;
    if ((cc->trkcache = calloc(31, 0x1fb8)) == 0) {
        MME_LOG(1, "cc_create", 343, 0, "Could not allocate track cache for ccid %d", id);
        free(cc->name);
        free(cc);
        return 0;
    }
    if (outputdevices_init(cc->outputs) == -1) {
        MME_LOG(1, "cc_create", 350, 0, "Could not initialize output devices");
        goto fail_trkcache;
    }
    memset(&cc->cache_mutex, 0, sizeof(*cc) - offsetof(struct cc, cache_mutex));
    if (pthread_mutex_init(&cc->cache_mutex, 0) != 0) {
        MME_LOG(1, "cc_create", 359, 0, "Could not initialize a mutex");
        goto fail_outputs;
    }
    if (pthread_mutex_init(&cc->mutex, 0) != 0) {
        MME_LOG(1, "cc_create", 367, 0, "Could not initialize a mutex");
        pthread_mutex_destroy(&cc->cache_mutex);
        goto fail_outputs;
    }
    if ((cc->chid = ChannelCreate(0)) == -1) {
        MME_LOG(1, "cc_create", 380, 0, "Could not create a channel");
        goto fail_mutex;
    }
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    if (pthread_create(0, &attr, cc_main, cc) != 0) {
        MME_LOG(1, "cc_create", 395, 0, "Could not create control context thread.  errno %d", errno);
        ChannelDestroy(cc->chid);
fail_mutex:
        pthread_mutex_destroy(&cc->mutex);
        pthread_mutex_destroy(&cc->cache_mutex);
fail_outputs:
        outputdevices_free(cc->outputs);
fail_trkcache:
        free(cc->trkcache);
        free(cc->name);
        free(cc);
        return 0;
    }
    if (verbose > 1)
        MME_LOG(5, "cc_create", 406, 2, "Control Context %s Started", cc->name);
    return cc;
}

int full_play_count_update(void *db, uint64_t fid) __asm__("FUN_081b0080");
int handle_iom_ev_metadata(struct cc *cc) __asm__("FUN_081b0100");
int handle_iom_ev_error(struct cc *cc, int *ev) __asm__("FUN_081b02e0");
int handle_iom_ev_track(struct cc *cc, int *ev) __asm__("FUN_081b04a0");

struct iom_track_info {
    uint64_t fid;
    int a;
    int b;
};

int full_play_count_update(void *db, uint64_t fid)
{
    struct sql_arg arg;

    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &fid;
    if (sql_exec(db, 184, "UPDATE library_extra SET fullplay_count = fullplay_count + 1 WHERE fid = ?1;", &arg, 1, 0) == -1) {
        MME_LOG(2, "full_play_count_update", 423, 0, "Unable to update fullplay_count for fid %llu", fid);
        return -1;
    }
    return 0;
}

static void bt_update_metadata(struct cc *cc)
{
    if (bt_metadata_update(&cc->db, cc->id, cc->trk.mountpath, cc->trk.md_synced != 1)) {
        cc->trk.md_synced = 1;
        ntfy_add_event(cc->id, 1, 0x29, 0, 0);
    }
}

int handle_iom_ev_metadata(struct cc *cc)
{
    char md[0x1870];
    struct iom_track_info *ti;

    if (bt_track(&cc->trk)) {
        bt_update_metadata(cc);
        return 0;
    }
    if ((cc->trk.flags & 0x100) || cc->trk.md_synced != 1) {
        if ((ti = iom_get_track_info(cc->graph, 0, 0)) == 0) {
            MME_LOG(2, "handle_iom_ev_metadata", 449, 0, "Failed iom_get_track_info");
            return -1;
        }
        if (ti->fid != cc->curfid) {
            if (verbose > 0)
                MME_LOG(3, "handle_iom_ev_metadata", 461, 1, "Got track info for track_id %llu; expected %llu. Discarding", ti->fid, cc->curfid);
            iom_free_track_info(ti);
            return 0;
        }
        memset(md, 0, sizeof(md));
        if (addMMtoMMEMetadata(ti->a, ti->b, md) == -1) {
            MME_LOG(2, "handle_iom_ev_metadata", 468, 0, "Could not read in io-media metadata");
            iom_free_track_info(ti);
            return -1;
        }
        iom_free_track_info(ti);
        updatenowplaying_metadata(&cc->db, cc->id, md);
        if (option_update_library_from_nowplaying) {
            if (sync_update_file_metadata(&cc->db, cc->trk.msid, cc->trk.path, cc->trk.fid, md) >= 0)
                cc->trk.md_synced = 1;
        }
        ntfy_add_event(cc->id, 1, 0x29, 0, 0);
        cc->trk.md_synced = 1;
    }
    return 0;
}

int handle_iom_ev_finished(struct cc *cc) __asm__("FUN_081b0800");

int handle_iom_ev_error(struct cc *cc, int *ev)
{
    struct cc_error e;
    int r;

    e.u.head = 0;
    e.d.fid = 0;
    e.fid2 = 0;
    if (cc->graph == -1) {
        MME_LOG(1, "handle_iom_ev_error", 507, 0, "Got an IOM_EV_ERROR event but are not connected to io-media");
        return -1;
    }
    _getstatus(cc);
    e.d.fid = cc->trk.fid;
    if (ev[0] == 0x18)
        _mapiomerror(cc, &cc->trk.fid, ev + 2, &e);
    else if (device_mountpath_valid(cc->trk.mountpath))
        e.u.code = 4;
    else
        e.u.code = 11;
    r = play_error(cc, &cc->trk.fid, &e);
    if (r < -1) {
        ntfy_add_event(cc->id, 1, 0x2d, &cc->trksid, 8);
        play_stop(cc, 1);
    } else if (cc->state == 7) {
        if (verbose > 0)
            MME_LOG(5, "handle_iom_ev_error", 535, 1, "Play error for fid %llu, going to next track", cc->trk.fid);
        if (cc->x25d0 == 0)
            return handle_iom_ev_finished(cc);
        return handle_iom_ev_track(cc, 0);
    }
    return 0;
}


void _suspend_sync(struct cc *cc, uint64_t msid) __asm__("FUN_081b10a0");

int handle_iom_ev_track(struct cc *cc, int *ev)
{
    struct cc_track trk;
    uint64_t data[2];
    struct iom_status status;
    uint64_t next;
    uint64_t copied;

    next = cc->x25d0;
    cc->x25d0 = 0;
    if (ev && ev[0] == 0x10) {
        cc->curfid = *(uint64_t *)(ev + 2);
    } else {
        if (iom_get_status(cc->graph, &status) == -1) {
            MME_LOG(2, "handle_iom_ev_track", 570, 0, "Failed iom_get_status");
            return -1;
        }
        cc->curfid = status.fid;
    }
    if (!(cc->trk.playflags & 2)) {
        if (next == 0) {
            if (verbose > 1)
                MME_LOG(3, "handle_iom_ev_track", 582, 2, "Got unexpected IOM_EV_TRACK event.");
            return -1;
        }
        if (cc->x58 == 0 && !(cc->trk.playflags & 3))
            full_play_count_update(&cc->db, cc->trk.fid);
        if (trk_set_current(cc, next) == -1) {
            MME_LOG(2, "handle_iom_ev_track", 605, 0, "Could not set current");
            return -1;
        }
        copied = trk_copied_fid(&cc->db, cc->current_fid);
        if (copied != 0 && copied != cc->current_fid) {
            if (_getsingleparams(cc, &trk, copied) == -1) {
                MME_LOG(2, "handle_iom_ev_track", 614, 0, "Unable to get parameters for copied_fid %llu on TRACK event.", copied);
                return -1;
            }
            trk.copyfid = cc->current_fid;
        } else if (_getfileparams(cc, cc->current_fid, &trk) == -1) {
            MME_LOG(2, "handle_iom_ev_track", 624, 0, "Unable to get parameters for file ID %llu on TRACK event; cannot update parameters.", cc->current_fid);
            return -1;
        }
        cc->trk = trk;
    } else {
        cc->trk.x40 = 0;
    }
    _suspend_sync(cc, cc->trk.msid);
    if (_trkchange(cc, 1) == -1)
        return -1;
    data[0] = cc->trk.fid;
    data[1] = cc->trk.copyfid;
    _updatereadparams(cc);
    _getstatus(cc);
    ntfy_add_event(cc->id, 1, 2, data, sizeof(data));
    if (!(cc->x14 & 2) || (!(cc->trk.flags & 0x100) && cc->trk.md_synced == 1))
        ntfy_add_event(cc->id, 1, 0x29, 0, 0);
    return 0;
}

void _setupnext_wrap(struct cc *cc) __asm__("FUN_081b07e0");
int handle_iom_ev_finished(struct cc *cc) __asm__("FUN_081b0800");

void _setupnext_wrap(struct cc *cc)
{
    _setupnext(cc);
}

int handle_iom_ev_finished(struct cc *cc)
{
    if (cc->x25d0 != 0) {
        if (verbose > 1)
            MME_LOG(5, "handle_iom_ev_finished", 683, 2, "Received IOM_EV_FINISHED but expected IOM_EV_TRACKCHANGE.");
        return handle_iom_ev_track(cc, 0);
    }
    full_play_count_update(&cc->db, cc->trk.fid);
    if (cc->trksid == 0) {
        play_stop(cc, 1);
        return 0;
    }
    if (cc->seekpos >= 0) {
        if (play_at_end_of_seek)
            cc->seekpos = 1000;
        return _next(cc);
    }
    if (play_at_end_of_seek || (cc->trk.flags & 0x40)) {
        cc->seekpos = 1000;
        if (_setspeed(cc, 1000) == -1 || iom_play(cc->graph) == -1) {
            MME_LOG(2, "handle_iom_ev_finished", 711, 0, "Stopping playback, could not play at end of seek");
            ntfy_add_event(cc->id, 1, 0x2d, &cc->trksid, 8);
            _destroygraph(cc);
            return -1;
        }
        play_done(cc);
        return 0;
    }
    return _prev(cc);
}

struct mc_status {
    uint64_t x0;
    uint64_t srcfid;
    uint64_t fid;
    int state;
    int pad1c;
    uint64_t x20;
    uint64_t duration;
};

int handle_iom_ev_time(struct cc *cc, int *ev) __asm__("FUN_081b09c0");

int handle_iom_ev_time(struct cc *cc, int *ev)
{
    struct sql_arg arg;
    struct mc_status st;
    struct iom_time *t;

    if (ev[0] == 0x28) {
        t = (struct iom_time *)(ev + 2);
        if (!(cc->trk.playflags & 2) && *(uint64_t *)(ev + 2) != cc->curfid)
            return 0;
        cc->iomtime = *t;
        cc->time.time = cc->iomtime.time;
        if ((cc->trk.playflags & 2) || bt_track(&cc->trk)) {
            cc->trk.x40 = cc->iomtime.duration;
        } else if (cc->trk.x40 == 0) {
            if (mediacopier_get_status(&st) == 0 && st.fid == cc->trk.fid) {
                if (st.state == 1) {
                    cc->trk.x40 = st.duration;
                } else {
                    arg.idx = 1;
                    arg.type = 1;
                    arg.len = 8;
                    arg.data = &st.srcfid;
                    if (sql_exec_uint64(&cc->db, 183, "SELECT duration  FROM library_extra WHERE fid=?1 LIMIT 1;", &arg, 1, &cc->trk.x40) != 1) {
                        cc->trk.x40 = cc->iomtime.duration;
                        if (verbose > 0)
                            MME_LOG(3, "handle_iom_ev_time", 784, 1, "Unable to get proper duration for file with ID %llu.", cc->trk.fid);
                    }
                }
            } else {
                cc->trk.x40 = cc->iomtime.duration;
            }
        }
        cc->time.duration = cc->trk.x40;
        if (bt_track(&cc->trk))
            bt_update_metadata(cc);
    } else {
        play_done(cc);
    }
    _updatebufferstate(cc);
    if (cc->x201c == 0 || cc->x2024 == 0)
        _resume_sync(cc);
    else if (cc->x2024 != 0)
        _suspend_sync(cc, cc->trk.msid);
    _updatereadstatus(cc);
    ntfy_add_event(cc->id, 1, 1, &cc->time, sizeof(cc->time));
    return 0;
}

#define BT_CLOCK_PULSE 4
#define BT_CLOCK_NS 500000000

static timer_t bt_timer;
static char bt_timer_made;
static char bt_time_seen;
static char bt_resumed;

static void bt_clock_set(struct cc *cc, int on)
{
    struct sigevent event;
    struct itimerspec its;

    if (!bt_timer_made) {
        if (!on)
            return;
        SIGEV_PULSE_INIT(&event, cc->coid, SIGEV_PULSE_PRIO_INHERIT, BT_CLOCK_PULSE, 0);
        if (timer_create(CLOCK_MONOTONIC, &event, &bt_timer) == -1)
            return;
        bt_timer_made = 1;
    }
    memset(&its, 0, sizeof(its));
    if (on) {
        its.it_value.tv_nsec = BT_CLOCK_NS;
        its.it_interval.tv_nsec = BT_CLOCK_NS;
    }
    timer_settime(bt_timer, 0, &its, NULL);
}

static void bt_clock(struct cc *cc)
{
    struct {
        int size;
        int type;
        struct iom_time time;
    } ev;

    if (cc->graph == -1 || !bt_track(&cc->trk) || cc->state != 2) {
        bt_clock_set(cc, 0);
        bt_resumed = 1;
        return;
    }
    if (!bt_time_seen) {
        memset(&ev, 0, sizeof(ev));
        ev.size = sizeof(ev);
        ev.type = 2;
        ev.time = cc->iomtime;
        ev.time.fid = cc->curfid;
        if (bt_player_time(cc->trk.mountpath, bt_resumed, &ev.time.time, &ev.time.duration) == -1) {
            ev.time.time = 0;
            ev.time.duration = 0;
        }
        handle_iom_ev_time(cc, &ev.size);
        bt_resumed = 0;
    }
    bt_time_seen = 0;
}

int _checkiomevents(struct cc *cc, char *done) __asm__("FUN_081b0c20");

int _checkiomevents(struct cc *cc, char *done)
{
    int n;
    unsigned *ev;
    unsigned *p;
    unsigned size;
    void *data;
    uint64_t warning[11];

    for (;;) {
        n = iom_read_events(cc->graph, cc->evbuf, cc->evbufsize, &cc->event);
        if (n < 0) {
            MME_LOG(2, "_checkiomevents", 832, 0, "Could not read events from io-media. %s", strerror(errno));
            return -1;
        }
        if (n == 0) {
            *done = 1;
            return 0;
        }
        ev = cc->evbuf;
        if (ev[0] <= cc->evbufsize)
            break;
        if ((p = realloc(ev, ev[0] * 2)) != 0) {
            cc->evbuf = p;
            cc->evbufsize = ev[0] * 2;
            continue;
        }
        MME_LOG(1, "_checkiomevents", 854, 0, "Could not allocate memory (%d bytes) for event buffer: %s", ev[0] * 2, strerror(errno));
        return -1;
    }
    do {
        switch (ev[1]) {
        case 2:
            bt_time_seen = 1;
            handle_iom_ev_time(cc, (int *)ev);
            break;
        case 3:
            if (verbose > 3)
                MME_LOG(5, "_checkiomevents", 871, 4, "io-media TRACK received.");
            handle_iom_ev_track(cc, (int *)ev);
            break;
        case 4:
            if (verbose > 3)
                MME_LOG(5, "_checkiomevents", 876, 4, "io-media STATUS received");
            play_done(cc);
            if (cc->state == 2 && bt_track(&cc->trk))
                bt_clock_set(cc, 1);
            if (cc->state == 3 || cc->state == 7)
                _resume_sync(cc);
            break;
        case 1:
            if (verbose > 3)
                MME_LOG(5, "_checkiomevents", 884, 4, "io-media EOF received.");
            _setupnext_wrap(cc);
            break;
        case 5:
            if (verbose > 3)
                MME_LOG(5, "_checkiomevents", 888, 4, "io-media FINISHED received.");
            handle_iom_ev_finished(cc);
            break;
        case 11:
            data = ev + 2;
            ntfy_add_event(cc->id, 1, 0x23, data, 88);
            break;
        case 12:
            data = ev + 2;
            ntfy_add_event(cc->id, 1, 0x24, data, 12);
            break;
        case 8:
            if (verbose > 3)
                MME_LOG(5, "_checkiomevents", 912, 4, "io-media ERROR received.");
            handle_iom_ev_error(cc, (int *)ev);
            break;
        case 14:
            if (verbose > 3)
                MME_LOG(5, "_checkiomevents", 917, 4, "io-media METADATA received.");
            handle_iom_ev_metadata(cc);
            break;
        case 13:
            if (verbose > 3)
                MME_LOG(5, "_checkiomevents", 922, 4, "io-media WARNING received.");
            warning[0] = *(uint64_t *)(ev + 2);
            ntfy_add_event(cc->id, 1, 0x32, warning, sizeof(warning));
            break;
        default:
            if (verbose > 0)
                MME_LOG(3, "_checkiomevents", 943, 1, "Unhandled io-media event %d", ev[1]);
            break;
        }
        size = (ev[0] + 7) & ~7;
        n -= size;
        ev = (unsigned *)((char *)ev + size);
    } while (n > 7);
    *done = 0;
    return 0;
}

void _suspend_sync(struct cc *cc, uint64_t msid)
{
    if (cc->sync_msid != msid) {
        if (cc->sync_msid != 0 && cc->sync_msid != msid)
            _resume_sync(cc);
        if (verbose > 5)
            MME_LOG(5, "_suspend_sync", 972, 6, "Suspending sync:  ccid %llu, msid %llu", cc->id, msid);
        sync_suspend_on_ms(msid, 0);
        cc->sync_msid = msid;
    }
}

void _resume_sync(struct cc *cc)
{
    if (cc->sync_msid != 0) {
        if (verbose > 5)
            MME_LOG(5, "_resume_sync", 987, 6, "Resuming sync:  ccid %llu, msid %llu", cc->id, cc->sync_msid);
        sync_resume_on_ms(cc->sync_msid);
        cc->sync_msid = 0;
    }
}

int qdb_statement(void *hdl, const char *fmt, ...);
char *qdb_geterrmsg(void *hdl);
int mmpl_connect(void *db, const char *name);
void mmpl_disconnect(void *db);
int trk_set(void *db, uint64_t ccid, int *randommode, uint64_t trksid, int *repeatmode, int *x58);
int trk_getinfo(void *db, uint64_t trksid, uint64_t *position, uint64_t *count, void *a, void *b, void *c);
int trk_flush(uint64_t trksid);
int iom_set_time_notification(int graph, int ms);
int ntfy_add_event_play_error(uint64_t ntfy, int err, uint64_t fid);
extern const char *mmedb;

int _trk_savestate(struct cc *cc, char removal) __asm__("FUN_081b4060");
int trk_cache_clear(struct cc *cc, uint64_t fid) __asm__("FUN_081ba880");
void _pulse_ioaction(struct cc *cc) __asm__("FUN_081ba920");
void _msgplay(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b2120");
void _msgplayfile(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b2420");
void _msgsetspeed(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b6780");
void _msgcmd(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b3380");
void _msgsetoutputattr(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b4680");
void _msgseek(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b7140");
void _msgprev(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b49e0");
void _msgnext(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b4740");
void _msgsetscanmode(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b7300");
void _msgresumemsid(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b8200");
void _msgsettrksessionid(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b6bc0");
void _msgsetrandom(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b6260");
void _msgsetrepeat(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b6500");
struct cc_videoreq {
    uint64_t hdr;
    int type;
    int pad0c;
    int index;
    int pad14;
    int value;
    char props[1];
};

void _msgsetgetvideo(struct cc *cc, int rcvid, unsigned flags, int req, struct cc_videoreq *v) __asm__("FUN_081b77c0");
void _msgsetgetdvd(struct cc *cc, int rcvid, unsigned flags, int req, void *data) __asm__("FUN_081b7620");
void _msgtrksavestate(struct cc *cc, int rcvid, unsigned flags) __asm__("FUN_081b4240");
void _msgtrkresumestate(struct cc *cc, int rcvid, unsigned flags) __asm__("FUN_081b4380");
void _msg17(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b3f40");
void _msgbookmarkcreate(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b2820");
void _msgbookmarkdelete(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b2660");
void _msgplaybookmark(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b2f40");
void _msgattachoutput(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b34c0");
void _msgdetachoutput(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b38a0");
void _msgsetzone(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b3ba0");
void _msgdeletezone(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b3d40");
void _msgseekchapter(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b7220");
void _msggettitlechapter(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b7420");
void _msg21(struct cc *cc, int rcvid, unsigned flags, void *data) __asm__("FUN_081b7720");
void _trkreload(struct cc *cc, int rcvid, unsigned flags, void *msg) __asm__("FUN_081b6a80");
void _msglangmediaset(struct cc *cc, int rcvid, unsigned flags, void *data) __asm__("FUN_081b3fc0");

union cc_rmsg {
    struct _pulse pulse;
    struct {
        struct cc_msg h;
        uint64_t a;
    } m;
    struct cc_genmsg g;
    char buf[0xfc0];
};

void *cc_main(void *arg)
{
    struct cc *cc = arg;
    struct _msg_info info;
    struct sql_arg sarg;
    union cc_rmsg msg;
    char done;
    void *res;
    int rcvid = -1;
    int r;
    unsigned flags;
    char *err;
    char old;

    cc->graph = -1;
    cc->notifyinterval = 100;
    cc->defspeed = 1000;
    cc->seekpos = 1000;
    cc->outputlist = 0;
    _updatereadgeneric(cc);
    cc->evbufsize = 0x408;
    if ((cc->evbuf = malloc(0x408)) == 0) {
        MME_LOG(1, "cc_main", 1023, 0, "Could not allocate memory: %s", strerror(errno));
        goto out;
    }
    if ((cc->coid = ConnectAttach(0, 0, cc->chid, _NTO_SIDE_CHANNEL, 0)) == -1) {
        MME_LOG(1, "cc_main", 1029, 0, "Could not connect to self");
        goto out;
    }
    SIGEV_PULSE_INIT(&cc->event, cc->coid, -1, 5, 0);
    if (procmgr_event_notify(PROCMGR_EVENT_DAEMON_DEATH, &cc->event) == -1) {
        MME_LOG(1, "cc_main", 1036, 0, "Could not register with procmgr for daemon death events.  errno = %d", errno);
        goto out;
    }
    SIGEV_PULSE_INIT(&cc->event, cc->coid, -1, 2, 0);
    cc->db.hdl = 0;
    if (mmpl_connect(&cc->db, mmedb) == -1) {
        MME_LOG(1, "cc_main", 1047, 0, "Could not connect to Multi Media Playlist database");
        goto out;
    }
    if (qdb_statement(cc->db.hdl, "DELETE FROM nowplaying WHERE ccid=%lld;", cc->id) == -1) {
        err = qdb_geterrmsg(cc->db.hdl);
        MME_LOG(0xab, "cc_main", 1055, 0, "Could not delete nowplaying row for controlcontext. (qdb error: %s)", err ? err : "null");
        goto out;
    }
    if (qdb_statement(cc->db.hdl, "INSERT INTO nowplaying(ccid) VALUES(%lld);", cc->id) == -1) {
        err = qdb_geterrmsg(cc->db.hdl);
        MME_LOG(0xab, "cc_main", 1062, 0, "Could not create nowplaying row for controlcontext. (qdb error: %s)", err ? err : "null");
        goto out;
    }
    sarg.idx = 1;
    sarg.type = 1;
    sarg.len = 8;
    sarg.data = &cc->id;
    if (sql_exec(&cc->db, 0xa9, "SELECT renderers.path, controlcontexts.trksessionid  FROM renderers, controlcontexts WHERE ccid=?1   AND renderers.rendid = controlcontexts.rendid LIMIT 1;", &sarg, 1, &res) == -1) {
        MME_LOG(2, "cc_main", 1077, 0, "Could not get the path from renderers for ccid %lld", cc->id);
        goto out;
    }
    if (qdb_rows(res) != 1) {
        MME_LOG(2, "cc_main", 1082, 0, "renderer is not configured for controlcontext %lld", cc->id);
        qdb_freeresult(res);
        goto out;
    }
    cc->rendererpath = strdup(qdb_cell(res, 0, 0));
    qdb_freeresult(res);
    if (cc->rendererpath == 0) {
        MME_LOG(1, "cc_main", 1092, 0, "Could not allocate memory for rendererpath.  %d", errno);
        goto out;
    }
    if (cc->trksid != 0 && trk_set(&cc->db, cc->id, &cc->randommode, cc->trksid, &cc->repeatmode, &cc->x58) != -1)
        trk_getinfo(&cc->db, cc->trksid, &cc->position, &cc->count, 0, 0, 0);
    cc->state = 7;
    _updatereadgeneric(cc);
    for (;;) {
        memset(&msg, 0, sizeof(msg));
        info.pid = 0;
        if ((rcvid = MsgReceive(cc->chid, &msg, sizeof(msg), &info)) == -1) {
            if (verbose >= 0)
                MME_LOG(3, "cc_main", 1115, 0, "Warning: Error with MsgReceive %d", errno);
            continue;
        }
        if (rcvid == 0) {
            if (msg.pulse.code == 2) {
                done = 0;
                if (cc->graph != -1 && (r = _checkiomevents(cc, &done), !done) && r != -1)
                    MsgSendPulse(cc->coid, -1, 2, 0);
            } else if (msg.pulse.code == 3) {
                _pulse_ioaction(cc);
            } else if (msg.pulse.code == BT_CLOCK_PULSE) {
                bt_clock(cc);
            } else if (msg.pulse.code == 5) {
                char status[0x18];
                if (cc->graph != -1 && iom_get_status(cc->graph, status) == -1) {
                    MME_LOG(2, "cc_main", 1136, 0, "daemon death reported by proc, appears to be io-media.  Stopping.  errno = %d", errno);
                    _destroygraph(cc);
                }
            } else if (verbose > 0) {
                MME_LOG(3, "cc_main", 1145, 1, "Unknown or unhandled pulse received.  code=%d", msg.pulse.code);
            }
            continue;
        }
        flags = msg.m.h.flags;
        if (info.pid != getpid()) {
            if (verbose > 9)
                MME_LOG(5, "cc_main", 1155, 10, "rejecting messages that aren't from the mme process");
            MsgError(rcvid, EBADF);
            continue;
        }
        switch (msg.m.h.req) {
        case 1:
            MsgReply(rcvid, 0, 0, 0);
            goto out;
        case 3:
            _msgplayfile(cc, rcvid, flags, &msg);
            continue;
        case 13:
            _msgresumemsid(cc, rcvid, flags, &msg);
            continue;
        case 4:
            _msgsetspeed(cc, rcvid, flags, &msg);
            continue;
        case 5:
            if (!(flags & 0x20))
                MsgReply(rcvid, 0, 0, 0);
            _destroygraph(cc);
            atomic_sub(&cc->stop_pending, 1);
            if (!(flags & 0x20))
                continue;
            MsgReply(rcvid, 0, 0, 0);
            continue;
        case 0x24:
            if (!(flags & 0x20))
                MsgReply(rcvid, 0, 0, 0);
            if (msg.g.a == cc->trk.msid) {
                if (cc->state != 7) {
                    _trk_savestate(cc, 1);
                    ntfy_add_event_play_error(cc->id, 4, cc->trk.fid);
                    ntfy_add_event(cc->id, 1, 0x2d, &cc->trksid, 8);
                }
                _destroygraph(cc);
            }
            if (!(flags & 0x20))
                continue;
            MsgReply(rcvid, 0, 0, 0);
            continue;
        case 0x26:
            trk_cache_clear(cc, cc->trk.fid);
            MsgReply(rcvid, 0, 0, 0);
            continue;
        case 6:
            _msgcmd(cc, rcvid, flags, &msg);
            continue;
        case 7: {
            uint64_t v = msg.g.a;
            if (v <= 1) {
                old = cc->autopaused;
                cc->autopaused = v == 1;
                if (old != cc->autopaused) {
                    ntfy_add_event(cc->id, 1, 0x14, &msg.g.a, 8);
                    _updatereadgeneric(cc);
                }
                MsgReply(rcvid, 0, 0, 0);
                continue;
            }
            MsgError(rcvid, EINVAL);
            continue;
        }
        case 8:
            _msgsetoutputattr(cc, rcvid, flags, &msg);
            continue;
        case 9:
            _msgseek(cc, rcvid, flags, &msg);
            continue;
        case 0x1f:
            _msgseekchapter(cc, rcvid, flags, &msg);
            continue;
        case 11:
            _msgnext(cc, rcvid, flags, &msg);
            continue;
        case 10:
            _msgprev(cc, rcvid, flags, &msg);
            continue;
        case 12:
            _msgsetscanmode(cc, rcvid, flags, &msg);
            continue;
        case 0x18:
            _msgbookmarkcreate(cc, rcvid, flags, &msg);
            continue;
        case 0x19:
            _msgbookmarkdelete(cc, rcvid, flags, &msg);
            continue;
        case 0x1a:
            _msgplaybookmark(cc, rcvid, flags, &msg);
            continue;
        case 14:
            _msgsettrksessionid(cc, rcvid, flags, &msg);
            continue;
        case 0x23:
            _trkreload(cc, rcvid, flags, &msg);
            continue;
        case 0x27:
            if ((r = trk_flush(cc->trksid)) < 0) {
                MsgError(rcvid, errno);
                continue;
            }
            MsgReply(rcvid, 0, 0, 0);
            continue;
        case 15:
            _msgsetrandom(cc, rcvid, flags, &msg);
            continue;
        case 16:
            _msgsetrepeat(cc, rcvid, flags, &msg);
            continue;
        case 0x1b:
            _msgattachoutput(cc, rcvid, flags, &msg);
            continue;
        case 0x1c:
            _msgdetachoutput(cc, rcvid, flags, &msg);
            continue;
        case 0x1d:
            _msgsetzone(cc, rcvid, flags, &msg);
            continue;
        case 0x1e:
            _msgdeletezone(cc, rcvid, flags, &msg);
            continue;
        case 0x14:
            if (msg.g.a != 0)
                MsgReply(rcvid, 0, 0, 0);
            else
                MsgError(rcvid, EINVAL);
            cc->notifyinterval = msg.g.a;
            if (cc->graph != -1 && iom_set_time_notification(cc->graph, cc->notifyinterval) == -1)
                MME_LOG(2, "cc_main", 1301, 0, "Could not iom_set_time_notification %lld ms", cc->notifyinterval);
            continue;
        case 0x11:
        case 0x12:
            _msgsetgetvideo(cc, rcvid, flags, msg.m.h.req, (struct cc_videoreq *)&msg.m.a);
            continue;
        case 0x13:
            _msgsetgetdvd(cc, rcvid, flags, msg.m.h.req, &msg.m.a);
            continue;
        case 0x15:
            _msgtrksavestate(cc, rcvid, flags);
            continue;
        case 0x16:
            _msgtrkresumestate(cc, rcvid, flags);
            continue;
        case 0x17:
            _msg17(cc, rcvid, flags, &msg);
            continue;
        case 0x20:
            _msggettitlechapter(cc, rcvid, flags, &msg);
            continue;
        case 0x21:
            _msg21(cc, rcvid, flags, &msg.m.a);
            continue;
        case 2:
        case 0x22:
            _msgplay(cc, rcvid, flags, &msg);
            continue;
        case 0x25:
            _msglangmediaset(cc, rcvid, flags, &msg.m.a);
            continue;
        default:
            MME_LOG(1, "cc_main", 1342, 0, "Unknown msg type received!");
            MsgError(rcvid, ENOTSUP);
            continue;
        }
    }
out:
    if (cc->graph != -1)
        _destroygraph(cc);
    if (cc->coid != -1)
        ConnectDetach(cc->coid);
    if (cc->chid != -1)
        ChannelDestroy(cc->chid);
    if (cc->db.hdl != 0) {
        sarg.idx = 1;
        sarg.type = 1;
        sarg.len = 8;
        sarg.data = &cc->id;
        if (sql_exec(&cc->db, 0xaa, "DELETE FROM nowplaying WHERE ccid=?1;", &sarg, 1, 0) == -1)
            MME_LOG(2, "cc_main", 1367, 0, "Could not delete nowplaying row for controlcontext.");
        mmpl_disconnect(&cc->db);
    }
    pthread_mutex_lock(&cc->mutex);
    pthread_mutex_destroy(&cc->mutex);
    pthread_mutex_lock(&cc->cache_mutex);
    pthread_mutex_destroy(&cc->cache_mutex);
    outputdevices_free(cc->outputs);
    free(cc->name);
    free(cc);
    free(cc->evbuf);
    return 0;
}

int _play(struct cc *cc, uint64_t fid, const char *path, int b) __asm__("FUN_081b4d80");
int _playuntilok(struct cc *cc, uint64_t fid, int a, char next) __asm__("FUN_081b9360");
int trk_fid_current(struct cc *cc, uint64_t *fid) __asm__("FUN_081ba640");
int iom_error(struct cc *cc, int *err) __asm__("FUN_081b9f20");
int trk_saveoffset(uint64_t trksid, uint64_t offset);
int trk_offsettofid(void *db, uint64_t trksid, uint64_t offset, uint64_t *fid);
int iom_seek_title(int graph, unsigned short title, int a, int b);

void _msgplay(struct cc *cc, int rcvid, unsigned flags, void *m)
{
    struct cc_genmsg *msg = m;
    struct cc_error e;
    int ioerr[4];
    uint64_t fid;
    unsigned off;

    fid = msg->a;
    cc->seekpos = 1000;
    if (cc->trksid == 0) {
        cc->x58 = 0;
        if (!(flags & 0x20))
            MsgReply(rcvid, 0, 0, 0);
        if (_play(cc, fid, 0, 0) == -1)
            goto fail;
        goto reply;
    } else {
        if (msg->u.s.req == 2) {
            if (fid == 0) {
                trk_saveoffset(cc->trksid, 0);
                if (trk_fid_current(cc, &fid) == -1)
                    fid = 0;
                if (fid == 0) {
                    MME_LOG(2, "_msgplay", 1423, 0, "Could not find fid to play");
                    goto error;
                }
            }
        } else if (msg->u.s.req == 0x22) {
            off = msg->a - 1;
            if (cc->trk.playflags & 2) {
                if (!(flags & 0x20))
                    MsgReply(rcvid, 0, 0, 0);
                if (iom_seek_title(cc->graph, off + 1, 0, 0) == -1) {
                    iom_error(cc, ioerr);
                    MME_LOG(2, "_msgplay", 1447, 0, "Could not jump to device track %u, errno (%d)", off, errno);
                    if (flags & 0x20)
                        MsgError(rcvid, errno);
                    _mapiomerror(cc, &cc->trk.fid, ioerr, &e);
                    play_error(cc, &cc->trk.fid, &e);
                    return;
                }
reply:
                if (flags & 0x20)
                    MsgReply(rcvid, 0, 0, 0);
                return;
            }
            if (trk_offsettofid(&cc->db, cc->trksid, off, &fid) == -1) {
                MME_LOG(2, "_msgplay", 1464, 0, "Could not find track to play at offset %u", off);
                goto error;
            }
        }
        if (!(flags & 0x20))
            MsgReply(rcvid, 0, 0, 0);
        if (_playuntilok(cc, fid, 0, 1) != -1)
            goto done;
    }
fail:
    if (!(flags & 0x20))
        return;
error:
    MsgError(rcvid, errno);
    return;
done:
    if (flags & 0x20)
        MsgReply(rcvid, 0, 0, 0);
}

struct cc_playfilemsg {
    uint64_t hdr[2];
    int req;
    unsigned flags;
    uint64_t msid;
    char filename[0xfc0 - 0x20];
};

void _msgplayfile(struct cc *cc, int rcvid, unsigned flags, void *m)
{
    struct cc_playfilemsg *msg = m;
    char *filename;
    struct sql_arg args[2];
    uint64_t msid;
    void *res;
    uint64_t fid;
    struct sql_arg *a;

    msid = msg->msid;
    filename = msg->filename;
    if (cc->trksid == 0) {
        MME_LOG(2, "_msgplayfile", 1497, 0, "Cannot use mme_playfile without a track session set.");
        MsgError(rcvid, EINVAL);
    } else {
        msg->filename[sizeof(msg->filename) - 1] = 0;
        cc->seekpos = 1000;
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &msid;
        a = &args[1];
        a->idx = 2;
        a->type = 1;
        a->value = 5;
        a->len = 8;
        a->data = &a->value;
        if (sql_exec(&cc->db, 0xa7, "SELECT min(fid)  FROM library WHERE library.msid=?1   AND library.ftype=?2", args, 2, &res) == -1) {
            MME_LOG(2, "_msgplayfile", 1519, 0, "playfile failed with msid %llu, filename %s", msid, filename);
            MsgError(rcvid, errno);
            return;
        } else {
            if (qdb_rows(res) != 1 || qdb_cell(res, 0, 0) == 0) {
                MME_LOG(2, "_msgplayfile", 1526, 0, "Mediastore %llu does not have a device fid to support playfile API or the track session doesn't contain that fid", msid);
                qdb_freeresult(res);
                MsgError(rcvid, EINVAL);
                return;
            }
            fid = *(uint64_t *)qdb_cell(res, 0, 0);
            qdb_freeresult(res);
            if (!(flags & 0x20))
                MsgReply(rcvid, 0, 0, 0);
            if (_play(cc, fid, filename, 0) != -1)
                goto done;
            if (!(flags & 0x20))
                return;
        }
        MsgError(rcvid, errno);
    }
    return;
done:
    if (flags & 0x20)
        MsgReply(rcvid, 0, 0, 0);
}

void _msgbookmarkdelete(struct cc *cc, int rcvid, unsigned flags, void *m)
{
    struct cc_bmmsg *msg = m;
    struct sql_arg arg;
    uint64_t fid;
    uint64_t bmid;
    int r;

    bmid = msg->bmid;
    fid = msg->fid;
    if (fid == 0 && bmid == 0) {
        if (verbose > 0)
            MME_LOG(3, "_msgbookmarkdelete", 1563, 1, "fid or bookmarkid must be specified as non-zero for deletion");
        MsgError(rcvid, EINVAL);
        return;
    }
    if (fid != 0 && bmid != 0) {
        if (verbose > 0)
            MME_LOG(3, "_msgbookmarkdelete", 1571, 1, "Cannot specify both fid(%lld) and bookmarkid(%lld) for deletion", fid, bmid);
        MsgError(rcvid, EINVAL);
        return;
    }
    if (fid != 0) {
        arg.idx = 1;
        arg.type = 1;
        arg.len = 8;
        arg.data = &fid;
        r = sql_exec(&cc->db, 0xab, "DELETE FROM bookmarks WHERE fid=?1;", &arg, 1, 0);
    } else {
        arg.idx = 1;
        arg.type = 1;
        arg.len = 8;
        arg.data = &bmid;
        r = sql_exec(&cc->db, 0xac, "DELETE FROM bookmarks WHERE bookmarkid=?1;", &arg, 1, 0);
    }
    if (r == -1) {
        MME_LOG(2, "_msgbookmarkdelete", 1590, 0, "Could not delete bookmarks for bookmarkid=%lld, fid=%lld", bmid, fid);
        MsgError(rcvid, errno);
        return;
    }
    MsgReply(rcvid, 0, 0, 0);
}

int iom_save_state(int graph, void *buf, int size);

void _msgbookmarkcreate(struct cc *cc, int rcvid, unsigned flags, void *m)
{
    struct cc_bmmsg *msg = m;
    struct sql_arg args[4];
    uint64_t reply[30];
    uint64_t fid;
    uint64_t msid;
    uint64_t type;
    uint64_t state;
    int mode;
    int size;
    int r;
    void *buf;
    char *name;
    char *err;

    fid = cc->playinginfo.fid;
    msid = cc->playinginfo.msid;
    type = cc->playinginfo.mediatype;
    state = cc->playinginfo.state;
    name = msg->name;
    mode = cc->playinginfo.mode;
    if (mode == 1) {
        MsgError(rcvid, EINVAL);
        if (verbose > 0)
            MME_LOG(3, "_msgbookmarkcreate", 1631, 1, "Cannot create bookmarks in browse mode");
        return;
    }
    if (fid == 0 || cc->graph == -1) {
        MsgError(rcvid, EINVAL);
        if (verbose > 0)
            MME_LOG(3, "_msgbookmarkcreate", 1637, 1, "Cannot create bookmarks if nothing is playing");
        return;
    }
    if (type == 8) {
        MsgError(rcvid, EINVAL);
        if (verbose > 0)
            MME_LOG(3, "_msgbookmarkcreate", 1643, 1, "Cannot create bookmarks on iPods");
        return;
    }
    if (state == 5 && (type == 6 || type == 3 || type == 4 || type == 5)) {
        size = iom_save_state(cc->graph, 0, 0);
        if (size > 0) {
            if ((buf = calloc(1, size)) == 0) {
                MsgError(rcvid, ENOMEM);
                MME_LOG(1, "_msgbookmarkcreate", 1655, 0, "Could not allocate memory to save dvd state");
                return;
            }
        } else {
            MsgError(rcvid, errno);
            MME_LOG(2, "_msgbookmarkcreate", 1661, 0, "Invalid size for dvd state buffer returned.  %d", size);
            return;
        }
        if ((r = iom_save_state(cc->graph, buf, size)) == -1) {
            MME_LOG(2, "_msgbookmarkcreate", 1669, 0, "Error inserting bookmark.  io-media failed to return DVD state");
            MsgError(rcvid, errno);
            free(buf);
            return;
        }
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &fid;
        args[1].idx = 2;
        args[1].type = 1;
        args[1].len = 8;
        args[1].data = &msid;
        args[2].idx = 3;
        args[2].type = 3;
        args[2].len = strlen(name);
        args[2].data = name;
        args[3].idx = 4;
        args[3].type = 5;
        args[3].len = size;
        args[3].data = buf;
        r = sql_exec(&cc->db, 0xad, "INSERT INTO bookmarks(fid, msid, name, data) VALUES(?1, ?2, ?3, ?4);", args, 4, 0);
        free(buf);
    } else {
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &fid;
        args[1].idx = 2;
        args[1].type = 1;
        args[1].len = 8;
        args[1].data = &msid;
        args[2].idx = 3;
        args[2].type = 3;
        args[2].len = strlen(name);
        args[2].data = name;
        args[3].idx = 4;
        args[3].type = 1;
        args[3].value = cc->time.time;
        args[3].len = 8;
        args[3].data = &args[3].value;
        r = sql_exec(&cc->db, 0xae, "INSERT INTO bookmarks(fid, msid, name, data) VALUES(?1, ?2, ?3, ?4);", args, 4, 0);
    }
    if (r == -1) {
        MsgError(rcvid, EINVAL);
        err = qdb_geterrmsg(cc->db.hdl);
        MME_LOG(0xab, "_msgbookmarkcreate", 1697, 0, "Error inserting bookmark.  fid=%lld, name='%s' (qdb error: %s)", fid, name, err ? err : "null");
        return;
    }
    memset(reply, 0, sizeof(reply));
    reply[0] = qdb_last_insert_rowid(cc->db.hdl, 0);
    MsgReply(rcvid, 0, reply, 8);
}

int iom_restore_state(int graph, void *buf, int size);
int _seektotime(struct cc *cc, uint64_t time) __asm__("FUN_081b7040");
int _resumefid(struct cc *cc, uint64_t fid, unsigned flags, void *data, int len) __asm__("FUN_081b2c80");

int _resumefid(struct cc *cc, uint64_t fid, unsigned flags, void *data, int len)
{
    struct cc_error e;
    int ioerr[4];
    int r;

    e.u.head = 0;
    e.d.fid = 0;
    e.fid2 = 0;
    if (flags & 2) {
        r = _play(cc, fid, 0, 2);
        if (r < 0) {
            ntfy_add_event(cc->id, 1, 0x2d, &cc->trksid, 8);
            play_stop(cc, 1);
        }
    } else {
        r = _playuntilok(cc, fid, 2, 1);
    }
    if (r < 0) {
        if (verbose > 0)
            MME_LOG(3, "_resumefid", 1739, 1, "Failed resuming fid %llu", fid);
        return r;
    }
    if (flags & 1) {
        if ((r = iom_restore_state(cc->graph, data, len)) == -1) {
            iom_error(cc, ioerr);
            if (ioerr[0] == 0x20001 || ioerr[0] == 0x30005 || ioerr[0] == 1)
                e.u.code = 0x14;
            else
                _mapiomerror(cc, &cc->trk.fid, ioerr, &e);
            if (verbose > 0)
                MME_LOG(3, "_resumefid", 1756, 1, "Could not restore state for fid %llu", fid);
            play_error(cc, &cc->trk.fid, &e);
            ntfy_add_event(cc->id, 1, 0x2d, &cc->trksid, 8);
            play_stop(cc, 1);
            errno = EINVAL;
            return -1;
        }
    } else if (fid == cc->trk.fid && len == 8) {
        r = _seektotime(cc, *(uint64_t *)data);
    }
    if (r >= 0) {
        cc->seekpos = 1000;
        r = _setspeed(cc, 1000);
    }
    if (r < 0) {
        iom_error(cc, ioerr);
        MME_LOG(2, "_resumefid", 1784, 0, "Could not set position/speed after resume. fid=%lld", fid);
        _mapiomerror(cc, &cc->trk.fid, ioerr, &e);
        play_error(cc, &cc->trk.fid, &e);
        ntfy_add_event(cc->id, 1, 0x2d, &cc->trksid, 8);
        play_stop(cc, 1);
        return -1;
    }
    return 0;
}

int qdb_cell_length(void *res, int row, int col);

void _msgplaybookmark(struct cc *cc, int rcvid, unsigned flags, void *m)
{
    struct cc_genmsg *msg = m;
    struct sql_arg arg;
    uint64_t bmid;
    void *res;
    uint64_t fid;
    void *res2;
    void *data;
    int len;
    uint64_t stype;
    uint64_t ftype;
    unsigned mode;

    bmid = msg->a;
    if (bmid == 0) {
        MME_LOG(2, "_msgplaybookmark", 1821, 0, "Invalid bookmarkid 0 cannot be played");
        MsgError(rcvid, EINVAL);
        return;
    }
    if (cc->trksid == 0) {
        MME_LOG(2, "_msgplaybookmark", 1827, 0, "No trksession set!");
        MsgError(rcvid, EINVAL);
        return;
    }
    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &bmid;
    if (sql_exec(&cc->db, 0xaf, "SELECT fid, data  FROM bookmarks WHERE bookmarkid=?1 LIMIT 1;", &arg, 1, &res) == -1) {
        MME_LOG(2, "_msgplaybookmark", 1842, 0, "Could not find bookmarkid %lld for playback", bmid);
        MsgError(rcvid, errno);
        return;
    }
    if (qdb_rows(res) != 1) {
        MME_LOG(2, "_msgplaybookmark", 1847, 0, "Could not find bookmarkid %lld for playback", bmid);
        MsgError(rcvid, errno);
        qdb_freeresult(res);
        return;
    }
    fid = *(uint64_t *)qdb_cell(res, 0, 0);
    data = qdb_cell(res, 0, 1);
    len = qdb_cell_length(res, 0, 1);
    if (fid == 0) {
        if (verbose > 0)
            MME_LOG(3, "_msgplaybookmark", 1858, 1, "Cannot play fid 0 from saved bookmark %lld", bmid);
        MsgError(rcvid, EINVAL);
        qdb_freeresult(res);
        return;
    }
    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &fid;
    if (sql_exec(&cc->db, 0xb9, "SELECT storage_type,       (SELECT ftype FROM library WHERE fid=?1)  FROM mediastores WHERE msid=(SELECT msid FROM library WHERE fid=?1);", &arg, 1, &res2) == -1) {
        MME_LOG(2, "_msgplaybookmark", 1873, 0, "Could not find fid %lld for bookmark playback", bmid);
        MsgError(rcvid, errno);
        qdb_freeresult(res);
        return;
    }
    if (qdb_rows(res2) != 1) {
        MME_LOG(2, "_msgplaybookmark", 1879, 0, "Could not find fid %lld for bookmark playback", bmid);
        MsgError(rcvid, errno);
        qdb_freeresult(res);
        qdb_freeresult(res2);
        return;
    }
    stype = *(uint64_t *)qdb_cell(res2, 0, 0);
    ftype = *(uint64_t *)qdb_cell(res2, 0, 1);
    qdb_freeresult(res2);
    if (stype == 8) {
        MsgError(rcvid, ENOTSUP);
        MME_LOG(2, "_msgplaybookmark", 1891, 0, "Bookmarks are not supported on iPod");
    } else {
        if (!(flags & 0x20))
            MsgReply(rcvid, 0, 0, 0);
        mode = 0;
        if (ftype == 5 && (stype == 6 || stype == 3 || stype == 4 || stype == 5))
            mode = 1;
        mode |= 2;
        if (_resumefid(cc, fid, mode, data, len) >= 0)
            goto done;
        if (flags & 0x20)
            MsgError(rcvid, EINVAL);
    }
    qdb_freeresult(res);
    return;
done:
    if (flags & 0x20)
        MsgReply(rcvid, 0, 0, 0);
    qdb_freeresult(res);
}

int iom_send_command(int graph, int cmd);

void _msgcmd(struct cc *cc, int rcvid, unsigned flags, void *m)
{
    struct cc_genmsg *msg = m;
    struct cc_error e;
    int ioerr[4];

    e.u.head = 0;
    e.d.fid = 0;
    e.fid2 = 0;
    if (verbose > 0)
        MME_LOG(5, "_msgcmd", 1930, 1, "Sending button command  %lld.", msg->a);
    if (cc->graph == -1) {
        MsgError(rcvid, EBADF);
        return;
    }
    if (!(flags & 0x20))
        MsgReply(rcvid, 0, 0, 0);
    if (iom_send_command(cc->graph, msg->a) != -1)
        goto done;
    iom_error(cc, ioerr);
    _mapiomerror(cc, &cc->trk.fid, ioerr, &e);
    e.d.cmd.type = 2;
    e.d.cmd.value = msg->a;
    ntfy_add_event(cc->id, 1, 0x16, &e, 0x18);
    if (flags & 0x20)
        MsgError(rcvid, errno);
    return;
done:
    if (flags & 0x20)
        MsgReply(rcvid, 0, 0, 0);
}

void *qdb_getresult(void *hdl);
int iom_attach_output_to_graph(int graph, const char *name);
int iom_detach_output_from_graph(int graph, int outid);
int sql_lock(void *db, int mode);
int sql_commit(void *db);
int sql_rollback(void *db);
int trk_setmsid(void *db, uint64_t trksid, uint64_t msid);
int lang_media_set(void *db, const char *lang);
int trk_savestate(void *db, uint64_t trksid, void *buf, int size);
int trk_getsavedstate(void *db, uint64_t trksid, uint64_t *fid, void **data, int *len);
int trk_fid_next(struct cc *cc, uint64_t *fid) __asm__("FUN_081ba600");
int trk_fid_prev(struct cc *cc, uint64_t *fid) __asm__("FUN_081ba620");
int _attachinput(struct cc *cc, struct cc_track *t, char retry) __asm__("FUN_081b5ec0");
int iom_detach_input(int graph);
int _appendinput(struct cc *cc, uint64_t fid, void *row) __asm__("FUN_081b4c80");
int lock_mediastore(uint64_t msid) __asm__("FUN_081b9200");
void release_mediastore(uint64_t msid) __asm__("FUN_081b9240");
const char *_getgraphtype(struct cc *cc, struct cc_track *t) __asm__("FUN_081b56e0");
int _getgraph(struct cc *cc, struct cc_track *trk) __asm__("FUN_081b57a0");
void _trkupdate(struct cc *cc) __asm__("FUN_081babe0");
int _getplayfileparams(struct cc *cc, struct cc_track *trk, uint64_t fid, const char *path) __asm__("FUN_081bb0e0");
int iom_set_resource(int graph, const char *name, const void *data, int size);
extern char option_skip_unplayable;

struct cc_outattrmsg {
    uint64_t hdr[2];
    int req;
    unsigned flags;
    uint64_t outputid;
    struct cc_outputattr attr;
};
extern char mme_conf_device_removal_saves_state;


void _msgattachoutput(struct cc *cc, int rcvid, unsigned flags, void *m)
{
    struct cc_genmsg *msg = m;
    struct sql_arg args[2];
    uint64_t zoneid;
    uint64_t outid;
    struct cc_output *out;
    void *res;
    char *err;
    int type;
    char *name;
    int h;

    zoneid = msg->a;
    outid = msg->b;
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &zoneid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &outid;
    if (sql_exec(&cc->db, 0xb0, " INSERT INTO zoneoutputs(zoneid, outputdeviceid) SELECT ?1, outputdeviceid   FROM outputdevices  WHERE outputdeviceid=?2    AND outputdeviceid NOT IN        (SELECT outputdeviceid FROM zoneoutputs WHERE zoneid=?1);", args, 2, 0) == -1) {
        MME_LOG(2, "_msgattachoutput", 1985, 0, "Could not attach output %lld to zone %llu", outid, zoneid);
        MsgError(rcvid, errno);
        return;
    }
    if (qdb_rowchanges(cc->db.hdl, 0) != 1) {
        MME_LOG(2, "_msgattachoutput", 1993, 0, "Could not attach output %llu to zone %llu.Check that the outputdevice exists, and that it isn't already in the zone.", outid, zoneid);
        MsgError(rcvid, errno);
        return;
    }
    if (cc->zone == zoneid && cc->graph != -1) {
        if (qdb_statement(cc->db.hdl, "SELECT type, devicepath FROM outputdevices WHERE outputdeviceid=%llu;", outid) == -1) {
            err = qdb_geterrmsg(cc->db.hdl);
            MME_LOG(0xab, "_msgattachoutput", 2012, 0, "Could not get devicepath and type for outputid %llu (qdb error: %s)", outid, err ? err : "null");
            MsgError(rcvid, errno);
            return;
        }
        if ((res = qdb_getresult(cc->db.hdl)) == 0) {
            err = qdb_geterrmsg(cc->db.hdl);
            MME_LOG(0xab, "_msgattachoutput", 2021, 0, "Could not get devicepath and type for outputid %llu (qdb error: %s)", outid, err ? err : "null");
            MsgError(rcvid, errno);
            return;
        }
        if (qdb_rows(res) != 1) {
            err = qdb_geterrmsg(cc->db.hdl);
            MME_LOG(0xab, "_msgattachoutput", 2028, 0, "Could not get devicepath and type for outputid %llu (qdb error: %s)", outid, err ? err : "null");
            MsgError(rcvid, errno);
            qdb_freeresult(res);
            return;
        }
        type = *(int *)qdb_cell(res, 0, 0);
        name = qdb_cell(res, 0, 1);
        if (!(flags & 0x20))
            MsgReply(rcvid, 0, 0, 0);
        if ((h = iom_attach_output_to_graph(cc->graph, name)) == -1) {
            if (verbose >= 0)
                MME_LOG(3, "_msgattachoutput", 2044, 0, "Could not iom_attach_output_to_graph. name=%s", name);
            if (flags & 0x20)
                MsgError(rcvid, errno);
            qdb_freeresult(res);
            return;
        }
        if (_addoutput(cc, &out, type, outid, h, name) == -1) {
            if (flags & 0x20)
                MsgError(rcvid, errno);
            qdb_freeresult(res);
            return;
        }
        if (flags & 0x20)
            MsgReply(rcvid, 0, 0, 0);
        qdb_freeresult(res);
        return;
    }
    MsgReply(rcvid, 0, 0, 0);
}

void _msgdetachoutput(struct cc *cc, int rcvid, unsigned flags, void *m)
{
    struct cc_genmsg *msg = m;
    struct sql_arg args[2];
    uint64_t zoneid;
    uint64_t outid;
    struct cc_output *o;
    int iomid;

    zoneid = msg->a;
    outid = msg->b;
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &zoneid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &outid;
    if (sql_exec(&cc->db, 0xb1, "DELETE FROM zoneoutputs WHERE zoneid=?1 AND outputdeviceid=?1;", args, 2, 0) == -1) {
        MME_LOG(2, "_msgdetachoutput", 2085, 0, "Could not detach output %llu from zone %llu", outid, zoneid);
        MsgError(rcvid, errno);
        return;
    }
    if (qdb_rowchanges(cc->db.hdl, 0) == 0) {
        MME_LOG(2, "_msgdetachoutput", 2093, 0, "Could not detach output %llu from zone %llu.  Delete did not occur", outid, zoneid);
        MsgError(rcvid, errno);
        return;
    }
    if (cc->zone == zoneid && cc->graph != -1 && cc->outputlist != 0) {
        do {
        } while (0);
        for (o = cc->outputlist; o; o = o->next) {
            if (o->id != outid)
                continue;
            iomid = o->iomid;
            if (o == cc->outputlist && o->next == 0) {
                MsgReply(rcvid, 0, 0, 0);
                play_stop(cc, 1);
                _delalloutputdevices(cc);
                return;
            }
            if (pthread_mutex_lock(&cc->mutex) != 0)
                MME_LOG(1, "_msgdetachoutput", 2118, 0, "Could not lock output mutex");
            if (o->prev)
                o->prev->next = o->next;
            if (o->next)
                o->next->prev = o->prev;
            free(o);
            o = 0;
            pthread_mutex_unlock(&cc->mutex);
            if (!(flags & 0x20))
                MsgReply(rcvid, 0, 0, 0);
            if (iom_detach_output_from_graph(cc->graph, iomid) == -1) {
                MME_LOG(2, "_msgdetachoutput", 2133, 0, "Could not detach output %llu:%d from io-media", outid, iomid);
                if (flags & 0x20)
                    MsgError(rcvid, errno);
                return;
            }
            if (flags & 0x20)
                MsgReply(rcvid, 0, 0, 0);
            return;
        }
    }
    MsgReply(rcvid, 0, 0, 0);
}

void _msgsetzone(struct cc *cc, int rcvid, unsigned flags, void *m)
{
    struct cc_genmsg *msg = m;
    struct sql_arg args[2];
    uint64_t zoneid;

    zoneid = msg->a;
    if (cc->zone == zoneid) {
        MsgReply(rcvid, 0, 0, 0);
        return;
    }
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &zoneid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &cc->id;
    if (sql_exec(&cc->db, 0xba, "UPDATE controlcontexts   SET zoneid=?1 WHERE ccid=?2   AND ?1=(SELECT zoneid FROM zones WHERE zoneid=?1);", args, 2, 0) == -1) {
        MME_LOG(2, "_msgsetzone", 2177, 0, "Could not update zoneid to %llu for ccid %llu", zoneid, cc->id);
        MsgError(rcvid, errno);
        return;
    }
    if (qdb_rowchanges(cc->db.hdl, 0) != 1) {
        if (verbose > 0)
            MME_LOG(3, "_msgsetzone", 2183, 1, "Invalid zoneid to set zone (%llu)", zoneid);
        MsgError(rcvid, EINVAL);
        return;
    }
    cc->zone = zoneid;
    _updatereadgeneric(cc);
    MsgReply(rcvid, 0, 0, 0);
    play_stop(cc, 1);
}

void _msgdeletezone(struct cc *cc, int rcvid, unsigned flags, void *m)
{
    struct cc_genmsg *msg = m;
    struct sql_arg arg;
    uint64_t zoneid;

    zoneid = msg->a;
    if (sql_lock(&cc->db, 4) == -1) {
        MsgError(rcvid, errno);
        return;
    }
    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &zoneid;
    if (sql_exec(&cc->db, 0xb2, "DELETE  FROM zoneoutputs WHERE zoneid=?1   AND zoneid NOT IN (SELECT distinct(zoneid) FROM controlcontexts);", &arg, 1, 0) == -1) {
        MME_LOG(2, "_msgdeletezone", 2217, 0, "Failed to delete zoneid %lld", zoneid);
        sql_rollback(&cc->db);
        MsgError(rcvid, errno);
        return;
    }
    if (sql_exec(&cc->db, 0xb3, "DELETE  FROM zones WHERE zoneid=?1   AND zoneid NOT IN (SELECT distinct(zoneid) FROM controlcontexts);", &arg, 1, 0) == -1) {
        MME_LOG(2, "_msgdeletezone", 2230, 0, "Failed to delete zoneid %lld", zoneid);
        sql_rollback(&cc->db);
        MsgError(rcvid, errno);
        return;
    }
    if (qdb_rowchanges(cc->db.hdl, 0) == 0) {
        if (verbose >= 0)
            MME_LOG(3, "_msgdeletezone", 2239, 0, "Could not delete zoneid %lld. Verify that it exists and that it isn't in use by any control contexts", zoneid);
        sql_rollback(&cc->db);
        MsgError(rcvid, EBUSY);
        return;
    }
    sql_commit(&cc->db);
    MsgReply(rcvid, 0, 0, 0);
}

void _msg17(struct cc *cc, int rcvid, unsigned flags, void *m)
{
    struct cc_genmsg *msg = m;
    uint64_t msid;

    msid = msg->a;
    if (trk_setmsid(&cc->db, cc->trksid, msid) == -1)
        MsgError(rcvid, errno);
    MsgReply(rcvid, 0, 0, 0);
}

void _msglangmediaset(struct cc *cc, int rcvid, unsigned flags, void *data)
{
    int r;

    if (!(flags & 0x20))
        MsgReply(rcvid, 0, 0, 0);
    r = lang_media_set(&cc->db, data);
    if (flags & 0x20) {
        if (r == -1)
            MsgError(rcvid, errno);
        else
            MsgReply(rcvid, 0, 0, 0);
    }
}

int _trk_savestate(struct cc *cc, char removal)
{
    void *buf;
    int size;
    int type;

    if (removal == 1 && !mme_conf_device_removal_saves_state)
        return 0;
    if ((cc->trk.state == 5 && ((type = cc->trk.mediatype) == 6 || type == 3 || type == 4 || type == 5)) || (cc->trk.flags & 0x10000)) {
        if (verbose > 3)
            MME_LOG(5, "_trk_savestate", 2307, 4, "Attempting to save trksession %llu position as navigator.", cc->trksid);
        size = iom_save_state(cc->graph, 0, 0);
        if (size <= 0) {
            MME_LOG(2, "_trk_savestate", 2316, 0, "Error saving track session; invalid size for DVD state buffer returned (%d).", size);
            return -1;
        }
        if ((buf = alloca(size)) == 0)
            return -1;
        if (iom_save_state(cc->graph, buf, size) == -1) {
            MME_LOG(2, "_trk_savestate", 2328, 0, "Error saving track session. io-media failed to return DVD state.");
            return -1;
        }
    } else {
        if (verbose > 3)
            MME_LOG(5, "_trk_savestate", 2333, 4, "Attempting to save trksession %llu position at time %llu.", cc->trksid, cc->time.time);
        buf = &cc->time.time;
        size = 8;
    }
    return trk_savestate(&cc->db, cc->trksid, buf, size);
}

void _msgtrksavestate(struct cc *cc, int rcvid, unsigned flags)
{
    if (cc->trksid == 0) {
        MME_LOG(2, "_msgtrksavestate", 2347, 0, "trksession not set");
        MsgError(rcvid, errno = EINVAL);
        return;
    }
    if (cc->state == 7) {
        MME_LOG(2, "_msgtrksavestate", 2354, 0, "Can't save, not currently playing");
        MsgError(rcvid, errno = ENODATA);
        return;
    }
    if (cc->x58 != 0) {
        if (verbose > 0)
            MME_LOG(3, "_msgtrksavestate", 2365, 1, "Saving track session state supported only in library mode.");
        MsgError(rcvid, errno = ENOTSUP);
        return;
    }
    if (_trk_savestate(cc, 0) == -1) {
        MsgError(rcvid, errno);
        return;
    }
    MsgReply(rcvid, 0, 0, 0);
}

void _msgtrkresumestate(struct cc *cc, int rcvid, unsigned flags)
{
    struct sql_arg arg;
    uint64_t fid;
    void *data;
    int len;
    void *res;
    unsigned nav;

    data = 0;
    len = 0;
    if (cc->trksid == 0) {
        MME_LOG(2, "_msgtrkresumestate", 2391, 0, "trksession not set");
        MsgError(rcvid, errno = EINVAL);
        return;
    }
    if (trk_getsavedstate(&cc->db, cc->trksid, &fid, &data, &len) == -1) {
        MsgError(rcvid, errno);
        return;
    }
    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &fid;
    if (sql_exec(&cc->db, 0xa8, "SELECT library.ftype, mediastores.storage_type, mediastores.capabilities  FROM library, mediastores WHERE library.msid = mediastores.msid   AND library.fid = ?1 LIMIT 1", &arg, 1, &res) == -1) {
        MsgError(rcvid, errno);
        return;
    }
    if (qdb_rows(res) != 1) {
        qdb_freeresult(res);
        MME_LOG(2, "_msgtrkresumestate", 2419, 0, "Could not get ftype and storage type for fid %llu to resume with track session %llu", fid, cc->trksid);
        MsgError(rcvid, ENOENT);
        return;
    }
    if ((*(uint64_t *)qdb_cell(res, 0, 0) == 5
         && (*(uint64_t *)qdb_cell(res, 0, 1) == 6 || *(uint64_t *)qdb_cell(res, 0, 1) == 3
             || *(uint64_t *)qdb_cell(res, 0, 1) == 4 || *(uint64_t *)qdb_cell(res, 0, 1) == 5))
        || (*(uint64_t *)qdb_cell(res, 0, 2) & 0x10000))
        nav = 1;
    else
        nav = 0;
    qdb_freeresult(res);
    if (!(flags & 0x20))
        MsgReply(rcvid, 0, 0, 0);
    if (_resumefid(cc, fid, nav, data, len) < 0) {
        if (flags & 0x20)
            MsgError(rcvid, errno);
        MME_LOG(2, "_msgtrkresumestate", 2440, 0, "Resuming trksession %llu failed", cc->trksid);
        free(data);
        return;
    }
    if (flags & 0x20)
        MsgReply(rcvid, 0, 0, 0);
}

void _msgsetoutputattr(struct cc *cc, int rcvid, unsigned flags, void *m)
{
    struct cc_outattrmsg *msg = m;
    uint64_t outputid;
    struct cc_outputattr *attr;
    int r;

    outputid = msg->outputid;
    attr = &msg->attr;
    if (!(flags & 0x20))
        MsgReply(rcvid, 0, 0, 0);
    r = _setoutputattr(cc, outputid, attr);
    if (r == -1) {
        if (flags & 0x20)
            MsgError(rcvid, errno);
    } else if (flags & 0x20) {
        MsgReply(rcvid, 0, 0, 0);
    }
}

void _msgnext(struct cc *cc, int rcvid, unsigned flags, void *msg)
{
    uint64_t fid;
    int r;

    fid = 0;
    if (cc->trksid == 0) {
        MME_LOG(2, "_msgnext", 2484, 0, "No trksession set!");
        MsgError(rcvid, EINVAL);
        return;
    }
    if (cc->graph != -1 && bt_track(&cc->trk)) {
        if (iom_send_command(cc->graph, 0) == -1)
            MsgError(rcvid, errno);
        else
            MsgReply(rcvid, 0, 0, 0);
        return;
    }
    r = trk_fid_next(cc, &fid);
    if (fid == 0 || r == -1) {
        if (errno == ENODATA) {
            if (verbose >= 1)
                MME_LOG(5, "_msgnext", 2492, 1, "No more files to play.  Failed next");
        } else {
            MME_LOG(2, "_msgnext", 2494, 0, "Could not find fid to play.  Failed next");
        }
        MsgError(rcvid, errno);
        ntfy_add_event(cc->id, 1, 5, &cc->trksid, 8);
        play_stop(cc, 1);
        return;
    }
    if ((flags & 0x20) == 0)
        MsgReply(rcvid, 0, 0, 0);
    if (_playuntilok(cc, fid, 0, 1) == -1) {
        if (flags & 0x20)
            MsgError(rcvid, errno);
    } else if (flags & 0x20)
        MsgReply(rcvid, 0, 0, 0);
}

int _next(struct cc *cc)
{
    uint64_t fid;
    int r;

    fid = 0;
    r = trk_fid_next(cc, &fid);
    if (fid == 0 || r == -1) {
        MME_LOG(2, "_next", 2524, 0, "Could not find fid to play");
        ntfy_add_event(cc->id, 1, 5, &cc->trksid, 8);
        play_stop(cc, 1);
        return -1;
    }
    return _playuntilok(cc, fid, 0, 1);
}

void _msgprev(struct cc *cc, int rcvid, unsigned flags, void *msg)
{
    uint64_t fid;
    int r;

    fid = 0;
    if (cc->trksid == 0) {
        MME_LOG(2, "_msgprev", 2539, 0, "No trksession set!");
        MsgError(rcvid, EINVAL);
        return;
    }
    if (cc->graph != -1 && bt_track(&cc->trk)) {
        if (iom_send_command(cc->graph, 1) == -1)
            MsgError(rcvid, errno);
        else
            MsgReply(rcvid, 0, 0, 0);
        return;
    }
    r = trk_fid_prev(cc, &fid);
    if (fid == 0 || r == -1) {
        if (errno == ENODATA) {
            if (verbose >= 1)
                MME_LOG(5, "_msgprev", 2547, 1, "No more files to play.  Failed prev");
        } else {
            MME_LOG(2, "_msgprev", 2549, 0, "Could not find fid to play.  Failed prev");
        }
        MsgError(rcvid, errno);
        ntfy_add_event(cc->id, 1, 5, &cc->trksid, 8);
        play_stop(cc, 1);
        return;
    }
    if ((flags & 0x20) == 0)
        MsgReply(rcvid, 0, 0, 0);
    if (_playuntilok(cc, fid, 0, 0) == -1) {
        if (flags & 0x20)
            MsgError(rcvid, errno);
    } else if (flags & 0x20)
        MsgReply(rcvid, 0, 0, 0);
}

int _prev(struct cc *cc)
{
    uint64_t fid;
    int r;

    fid = 0;
    r = trk_fid_prev(cc, &fid);
    if (fid == 0 || r == -1) {
        MME_LOG(2, "_prev", 2579, 0, "Could not find fid to play");
        ntfy_add_event(cc->id, 1, 5, &cc->trksid, 8);
        play_stop(cc, 1);
        return -1;
    }
    return _playuntilok(cc, fid, 0, 0);
}

int _appendinput(struct cc *cc, uint64_t fid, void *row)
{
    if (cc->inputattached && iom_detach_input(cc->graph) == -1) {
        if (verbose > 0)
            MME_LOG(3, "append_input", 2594, 1, "Could not detach file from io-media (%d).", errno);
        return -1;
    }
    if (_attachinput(cc, row, 0) < 0) {
        cc->inputattached = 0;
        if (verbose >= 0)
            MME_LOG(3, "append_input", 2613, 0, "Could not attach new input file to io-media.");
        return -1;
    }
    cc->inputattached = 1;
    iom_play(cc->graph);
    cc->x25d0 = fid;
    return 0;
}

int _play(struct cc *cc, uint64_t fid, const char *path, int flags)
{
    uint64_t data[2];
    struct cc_track trk;
    struct cc_track copy;
    struct cc_track *t;
    uint64_t copyfid;
    struct iom_status status;
    int ioerr[4];
    struct cc_error e;
    int r;

    copyfid = 0;
    play_stop(cc, 0);
    if (fid == 0) {
        MME_LOG(2, "_play", 2657, 0, "Cannot play fid=0");
        return -1;
    }
    if (cc->trksid != 0) {
        if (trk_set_current(cc, fid) == -1) {
            MME_LOG(2, "_play", 2664, 0, "Could not update the trksession");
            return -1;
        }
        _trkupdate(cc);
        if (path != 0) {
            if (_getplayfileparams(cc, &trk, fid, path) != 0) {
                MME_LOG(2, "_play", 2672, 0, "Could not get play params for fid %llu", fid);
                ntfy_add_event_play_error(cc->id, 0x11, fid);
                return -2;
            }
        } else if (_getfileparams(cc, fid, &trk) == -1) {
            copyfid = trk_copied_fid(&cc->db, fid);
            if (copyfid != 0 && copyfid != fid) {
                if (verbose > 2)
                    MME_LOG(5, "_play", 2684, 3, "Found copied fid %llu for fid %llu", copyfid, fid);
            } else {
                MME_LOG(2, "_play", 2686, 0, "Could not set the mme_play_info for %llu", fid);
                ntfy_add_event_play_error(cc->id, 0x11, fid);
                return -2;
            }
        }
    } else {
        MME_LOG(2, "_play", 2693, 0, "Cannot play without a track session set");
        return -2;
    }
    t = &trk;
    if (path == 0) {
        if (copyfid == 0)
            copyfid = trk_copied_fid(&cc->db, fid);
        if (copyfid != fid && copyfid != 0) {
            if (_getsingleparams(cc, &copy, copyfid) == -1) {
                MME_LOG(2, "_play", 2728, 0, "Could not get single params for copied fid %llu", copyfid);
            } else {
                copy.copyfid = fid;
                t = &copy;
            }
        }
    }
    if (!t->playable && option_skip_unplayable) {
        if (verbose > 0)
            MME_LOG(5, "_play", 2739, 1, "Skipping file because it is known to be not playable.  fid=%llu, filename='%s'", t->fid, t->path);
        errno = ENODATA;
        return -1;
    }
    if (_getgraph(cc, t) == -1) {
        MME_LOG(2, "_play", 2746, 0, "Could not create a graph");
        return -1;
    }
    _suspend_sync(cc, t->msid);
    if ((flags & 2) || cc->autopaused) {
        if (_setspeed(cc, 0) == -1) {
            if (verbose >= 0)
                MME_LOG(3, "_play", 2763, 0, "Could not set play speed to 0 for resume/autopause. %d", errno);
        } else if (cc->autopaused) {
            ntfy_add_event(cc->id, 1, 0x15, 0, 0);
            if (verbose) {
                if (verbose > 0)
                    MME_LOG(5, "_play", 2769, 1, "Playing %s with autopause enabled", t->path);
            }
        }
    } else if (_setspeed(cc, cc->seekpos) == -1 && verbose >= 0) {
        MME_LOG(3, "_play", 2775, 0, "Could not set play speed to %d. errno %d", cc->seekpos, errno);
    }
    if (!(flags & 1)) {
        if ((r = _attachinput(cc, t, 1)) < 0) {
            _resume_sync(cc);
            MME_LOG(2, "_play", 2788, 0, "Could not attach file %s", t->path);
            return r;
        }
        if (t->playflags & 0x10) {
            if (iom_set_resource(cc->graph, "shuffle", cc_randommodes[cc->randommode].name, cc_randommodes[cc->randommode].len) == -1 && verbose > 0)
                MME_LOG(3, "_play", 2800, 1, "Warning:  Error setting shuffle, Continuing anyways.");
            if (iom_set_resource(cc->graph, "repeat", cc_repeatmodes[cc->repeatmode].name, cc_repeatmodes[cc->repeatmode].len) == -1 && verbose > 0)
                MME_LOG(3, "_play", 2806, 1, "Warning:  Error setting repeat, Continuing anyways.");
        }
    }
    if (lock_mediastore(t->msid) == -1) {
        play_stop(cc, 0);
        return -1;
    }
    if (iom_play(cc->graph) == -1) {
        iom_error(cc, ioerr);
        MME_LOG(2, "_play", 2822, 0, "Could not iom_play");
        release_mediastore(t->msid);
        play_stop(cc, 0);
        _mapiomerror(cc, &t->fid, ioerr, &e);
        return play_error(cc, &t->fid, &e);
    }
    cc->trk = *t;
    if (flags & 1)
        _trkchange(cc, 1);
    else
        _trkchange(cc, 0);
    data[0] = cc->trk.fid;
    data[1] = cc->trk.copyfid;
    if (iom_get_status(cc->graph, &status) == -1) {
        MME_LOG(2, "_play", 2850, 0, "Failed iom_get_status");
        return -1;
    }
    cc->curfid = status.fid;
    _updatereadparams(cc);
    _getstatus(cc);
    ntfy_add_event(cc->id, 1, 2, data, sizeof(data));
    if (!(cc->x14 & 2) || (!(cc->trk.flags & 0x100) && cc->trk.md_synced == 1))
        ntfy_add_event(cc->id, 1, 0x29, 0, 0);
    return 0;
}

int iom_stop(int graph);
int iom_destroy_graph(int graph);

int play_stop(struct cc *cc, char done)
{
    if (cc->graph == -1)
        return 0;
    _resume_sync(cc);
    release_mediastore(cc->trk.msid);
    iom_stop(cc->graph);
    cc->x25d0 = 0;
    if (done)
        play_done(cc);
    else
        _getstatus(cc);
    return 0;
}

int _destroygraph(struct cc *cc)
{
    play_stop(cc, 0);
    _delalloutputdevices(cc);
    if (cc->graph != -1 && iom_destroy_graph(cc->graph) == -1)
        MME_LOG(1, "_destroygraph", 2909, 0, "Could not destroy graph.  Leaking a graph. (%d)", errno);
    cc->graph = -1;
    cc->inputattached = 0;
    cc->x25d0 = 0;
    cc->x14 = 0;
    cc->x25d8 = 0;
    play_done(cc);
    memset(&cc->trk, 0, sizeof(cc->trk));
    _updatereadparams(cc);
    return 0;
}

const char *_getgraphtype(struct cc *cc, struct cc_track *t)
{
    const char *type;

    if (t->driver->getgraphtype != 0 && (type = t->driver->getgraphtype(&cc->db)) != 0)
        return type;
    switch (t->mediatype) {
    case 3:
    case 4:
    case 5:
    case 6:
        return t->state == 5 ? "dvdnavigator" : "dvdtrackplayer";
    case 1:
        return "cdtrackplayer";
    default:
        return "trackplayer";
    }
}

int _samegraph(struct cc *cc, struct cc_track *t) __asm__("FUN_081b5b60");
int _attachoutputs(struct cc *cc) __asm__("FUN_081b5be0");
char *qdb_mprintf(const char *fmt, ...);
int iom_create_graph(const char *device, const char *name, int flags);
int iom_set_transition(int graph, void *trans);
int iom_graph_capabilities(int graph, int caps, int x);
int iom_set_input_device(int graph, const char *device);
int iom_set_device(int graph, const char *device);

int _getgraph(struct cc *cc, struct cc_track *t)
{
    char path[4000];
    struct {
        int a;
        int b;
        uint64_t time;
    } trans;
    char *device;
    int caps;

    snprintf(path, sizeof(path), "%s/%s", t->mountpath, t->path);
    if (_samegraph(cc, t) == 1) {
        if (verbose > 1)
            MME_LOG(5, "_getgraph", 2996, 2, "Detaching input from graph on controlcontext %lld", cc->id);
        if (cc->inputattached && iom_detach_input(cc->graph) == -1) {
            if (verbose > 0)
                MME_LOG(3, "_getgraph", 3003, 1, "Could not detach file from io-media (%d).  Deleting graph", errno);
            _destroygraph(cc);
        } else {
            cc->inputattached = 0;
            return 0;
        }
    }
    if (cc->graph != -1)
        _destroygraph(cc);
    device = qdb_mprintf("%s/graphs/%s", cc->rendererpath, t->mstype);
    if (device == 0) {
        MME_LOG(1, "_getgraph", 3022, 0, "Could not allocate graphdevice %d", errno);
        return -1;
    }
    if ((cc->graph = iom_create_graph(device, cc->name, 0)) == -1) {
        MME_LOG(2, "_getgraph", 3028, 0, "Could not create graph. device=%s, name=%s", device, cc->name);
        free(device);
        return -1;
    }
    free(device);
    MsgSendPulse(cc->coid, -1, 2, 0);
    if (iom_set_time_notification(cc->graph, cc->notifyinterval) == -1) {
        MME_LOG(2, "_getgraph", 3040, 0, "Could not iom_set_time_notification %lld ms", cc->notifyinterval);
    } else {
        trans.a = 0;
        trans.b = 0;
        trans.time = cc->transition;
        if (iom_set_transition(cc->graph, &trans) == -1 && verbose > 0)
            MME_LOG(3, "_getgraph", 3050, 1, "Warning:  Error calling iom_set_transition. Continuing anyways.");
        caps = iom_graph_capabilities(cc->graph, 3, 0);
        if (caps == -1 && verbose >= 0)
            MME_LOG(3, "_getgraph", 3055, 0, "Warning:  Failed to set graph capabilities for metadata");
        cc->x14 = caps;
        if (strcmp(t->mstype, "mediafs_2wire") == 0) {
            if (iom_set_input_device(cc->graph, "Mic") == -1 && verbose > 0)
                MME_LOG(3, "_getgraph", 3066, 1, "Warning: calling iom_set_input_device failed");
            cc->x25d8 = t->msid;
            if (iom_set_device(cc->graph, t->mountpath) == -1) {
                MME_LOG(2, "_getgraph", 3072, 0, "Could not set input device (%s) to io-media. (%d)", t->mountpath, errno);
                _destroygraph(cc);
                return -1;
            }
        }
        if (_attachoutputs(cc) != -1)
            return 0;
    }
    _destroygraph(cc);
    return -1;
}

int _samegraph(struct cc *cc, struct cc_track *t)
{
    if (cc->graph != -1 && (cc->trk.state != 5 || strcmp(t->mstype, "mediafs_2wire") == 0)
        && cc->trk.msid == t->msid && strcmp(cc->trk.mstype, t->mstype) == 0)
        return 1;
    return 0;
}


int _attachoutputs(struct cc *cc)
{
    struct sql_arg arg;
    void *res;
    struct cc_output *out;
    int i;
    int added;
    uint64_t id;
    char *path;
    int type;
    int iomid;

    added = 0;
    if (cc->graph == -1) {
        MME_LOG(1, "_attachoutputs", 3141, 0, "Cannot attach outputs to a non-existant graph");
        return -1;
    }
    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &cc->zone;
    if (sql_exec(&cc->db, 180, "SELECT outputdeviceid, devicepath, type  FROM outputdevices WHERE outputdeviceid IN       (SELECT outputdeviceid          FROM zoneoutputs         WHERE zoneid=?1) ORDER BY outputdeviceid;", &arg, 1, &res) == -1) {
        MME_LOG(2, "_attachoutputs", 3156, 0, "Could not get outputdevices");
        return -1;
    }
    if (qdb_rows(res) == 0) {
        qdb_freeresult(res);
        if (verbose > 0)
            MME_LOG(3, "_attachoutputs", 3162, 1, "No outputdevices are configured for zone %lld", cc->zone);
        return -1;
    }
    for (i = 0; i != qdb_rows(res); i++) {
        id = *(uint64_t *)qdb_cell(res, i, 0);
        path = qdb_cell(res, i, 1);
        type = *(int *)qdb_cell(res, i, 2);
        iomid = iom_attach_output_to_graph(cc->graph, path);
        if (iomid == -1)
            MME_LOG(2, "_attachoutputs", 3181, 0, "Could not iom_attach_output_to_graph. name=%s", path);
        else {
            if (_addoutput(cc, &out, type, id, iomid, path) == -1) {
                qdb_freeresult(res);
                return -1;
            }
            added++;
        }
        if (verbose > 1)
            MME_LOG(5, "_attachoutputs", 3190, 2, "Attached outputdevice %s to controlcontext %s.  id=%d", path, cc->name, iomid);
    }
    qdb_freeresult(res);
    if (i == 0) {
        if (verbose >= 0)
            MME_LOG(3, "_attachoutputs", 3198, 0, "There were no output devices to add to the zone %lld", cc->zone);
        return -1;
    }
    if (added == 0) {
        if (verbose >= 0)
            MME_LOG(3, "_attachoutputs", 3204, 0, "No outputdevices were successfully added to the zone %lld", cc->zone);
        return -1;
    }
    return 0;
}

extern short option_debug;
int iom_attach_input(int graph, const char *url, uint64_t fid);
int iom_set_audio(int graph, unsigned a, unsigned b);
char *play_url(struct cc_db *db, struct cc_track *t) __asm__("FUN_081b8bc0");

int _attachinput(struct cc *cc, struct cc_track *t, char retry)
{
    int ioerr[4];
    struct cc_error e;
    struct timespec t0, t1;
    char *url;
    int r;
    double elapsed;

    if (!t->playable && option_skip_unplayable) {
        if (verbose > 0)
            MME_LOG(5, "_attachinput", 3236, 1, "Skipping file because it is known to be not playable.  fid=%llu, filename='%s'", t->fid, t->path);
        errno = ENODATA;
        return -1;
    }
    if (option_debug > 3 && clock_gettime(CLOCK_REALTIME, &t0) == -1)
        fprintf(stderr, "clock gettime error %d\n", errno);
    if ((cc->x25d8 != t->msid && t->state == 5) || bt_track(t)) {
        cc->x25d8 = t->msid;
        r = iom_set_device(cc->graph, t->mountpath);
        if (r == -1) {
            iom_error(cc, ioerr);
            MME_LOG(2, "_attachinput", 3259, 0, "Could not set input device(%s) to controlcontext %s.  errno=%d", t->mountpath, cc->name, errno);
        }
    } else {
        url = play_url(&cc->db, t);
        if (url == 0)
            return -1;
        r = iom_attach_input(cc->graph, url, t->fid);
        if (r == -1) {
            iom_error(cc, ioerr);
            MME_LOG(2, "_attachinput", 3272, 0, "Could not attach input (%s) to controlcontext %s (fid=%lld).  errno=%d", url, cc->name, t->fid, errno);
            free(url);
        } else {
            cc->inputattached = 1;
            if (verbose > 2)
                MME_LOG(5, "_attachinput", 3276, 3, "Attached input url (%s)", url);
            free(url);
            if ((t->mediatype == 6 || t->mediatype == 3) && iom_set_audio(cc->graph, t->audio1, t->audio2) == -1)
                MME_LOG(2, "_attachinput", 3291, 0, "Unable to set audio: %s (%d);  continuing anyway.", strerror(errno), errno);
        }
    }
    if (option_debug > 3) {
        if (clock_gettime(CLOCK_REALTIME, &t1) == -1)
            fprintf(stderr, "clock gettime error %d\n", errno);
        elapsed = (double)(unsigned long)(t1.tv_sec - t0.tv_sec) + (double)(t1.tv_nsec - t0.tv_nsec) / 1000000000.0;
        fprintf(stderr, "io-media iom_attach_input time=%0.3f\n", elapsed);
    }
    if (retry && r == -1) {
        _mapiomerror(cc, &t->fid, ioerr, &e);
        return play_error(cc, &t->fid, &e);
    }
    return r;
}

void save_track_offset(struct cc *cc) __asm__("FUN_081b69e0");
int _updatetrackposition(struct cc *cc) __asm__("FUN_081bb800");
int trk_setrandom(void *db, uint64_t ccid, uint64_t trksid, int random, uint64_t fid);
int trk_setrepeat(uint64_t ccid, uint64_t trksid, int repeat);

void _msgsetrandom(struct cc *cc, int rcvid, unsigned flags, void *m)
{
    struct cc_genmsg *msg = m;
    unsigned mode;

    mode = msg->a;
    if (cc->randommode == mode) {
        MsgReply(rcvid, 0, 0, 0);
        ntfy_add_event(cc->id, 1, 10, &cc->randommode, 4);
        return;
    }
    if (mode > 4) {
        if (verbose > 0)
            MME_LOG(3, "_msgsetrandom", 3342, 1, "Invalid request for random setting (%d)", mode);
        MsgError(rcvid, EINVAL);
        return;
    }
    if (!(flags & 0x20))
        MsgReply(rcvid, 0, 0, 0);
    cc->randommode = mode;
    if ((cc->trk.playflags & 2) && iom_set_resource(cc->graph, "shuffle", cc_randommodes[mode].name, cc_randommodes[mode].len) == -1) {
        MME_LOG(2, "_msgsetrandom", 3358, 0, "Could not set random %d with io-media (%d)", cc->randommode, errno);
        if (flags & 0x20)
            MsgError(rcvid, errno);
        return;
    }
    if (cc->trksid != 0) {
        trk_cache_clear(cc, cc->trk.fid);
        if (!(cc->trk.playflags & 2) && trk_setrandom(&cc->db, cc->id, cc->trksid, cc->randommode, cc->trk.fid) == -1) {
            MME_LOG(2, "_msgsetrandom", 3377, 0, "Error setting random for ccid %lld, trksession %lld, random %d", cc->id, cc->trksid, cc->randommode);
            if (flags & 0x20) {
                MsgError(rcvid, errno);
                return;
            }
        }
        save_track_offset(cc);
        _validatenexttrack(cc);
    }
    _updatetrackposition(cc);
    _updatereadgeneric(cc);
    ntfy_add_event(cc->id, 1, 10, &cc->randommode, 4);
    if (flags & 0x20)
        MsgReply(rcvid, 0, 0, 0);
}

void _msgsetrepeat(struct cc *cc, int rcvid, unsigned flags, void *m)
{
    struct cc_genmsg *msg = m;
    unsigned mode;

    mode = msg->a;
    if (cc->repeatmode == mode) {
        MsgReply(rcvid, 0, 0, 0);
        ntfy_add_event(cc->id, 1, 9, &cc->repeatmode, 4);
        return;
    }
    if (mode > 4) {
        if (verbose > 0)
            MME_LOG(3, "_msgsetrepeat", 3428, 1, "Invalid request for repeat setting (%d)", mode);
        MsgError(rcvid, EINVAL);
        return;
    }
    if (!(flags & 0x20))
        MsgReply(rcvid, 0, 0, 0);
    cc->repeatmode = mode;
    if ((cc->trk.playflags & 2) && iom_set_resource(cc->graph, "repeat", cc_repeatmodes[mode].name, cc_repeatmodes[mode].len) == -1) {
        MME_LOG(2, "_msgsetrepeat", 3445, 0, "Could not set repeat %d with io-media (%d)", cc->randommode, errno);
        if (flags & 0x20)
            MsgError(rcvid, errno);
        return;
    }
    if (cc->trksid != 0) {
        if (!(cc->trk.playflags & 2) && trk_setrepeat(cc->id, cc->trksid, cc->repeatmode) == -1)
            MME_LOG(2, "_msgsetrepeat", 3459, 0, "Error setting repeat for ccid %lld, trksession %lld, repeat %d", cc->id, cc->trksid, cc->repeatmode);
        _validatenexttrack(cc);
    }
    _updatetrackposition(cc);
    _updatereadgeneric(cc);
    ntfy_add_event(cc->id, 1, 9, &cc->repeatmode, 4);
    if (flags & 0x20)
        MsgReply(rcvid, 0, 0, 0);
}

int _restoreinput(struct cc *cc) __asm__("FUN_081b8d00");

void _msgsetspeed(struct cc *cc, int rcvid, unsigned flags, void *m)
{
    struct cc_genmsg *msg = m;
    struct iom_status status;
    int speed;

    speed = msg->a;
    if (cc->transition != 0 && speed < 0) {
        MsgError(rcvid, ENOTSUP);
        return;
    }
    cc->seekpos = speed;
    if (speed == cc->defspeed || cc->graph == -1 || cc->state == 7) {
        MsgReply(rcvid, 0, 0, 0);
        return;
    }
    if (!(flags & 0x20))
        MsgReply(rcvid, 0, 0, 0);
    if (cc->x25d0 != 0 && _restoreinput(cc) == -1) {
        MME_LOG(2, "_msgsetspeed", 3513, 0, "Could not restore input to perform speed setting (%d).", errno);
        if (flags & 0x20)
            MsgError(rcvid, errno);
    }
    if (_setspeed(cc, cc->seekpos) == -1) {
        MME_LOG(2, "_msgsetspeed", 3522, 0, "Failed setting setting speed to %d. (%d)", cc->seekpos, errno);
        if (flags & 0x20)
            MsgError(rcvid, errno);
        return;
    }
    if (verbose > 1)
        MME_LOG(5, "_msgsetspeed", 3527, 2, "Setting speed to %d", speed);
    if (flags & 0x20)
        MsgReply(rcvid, 0, 0, 0);
    _suspend_sync(cc, cc->trk.msid);
    _updatetrackposition(cc);
    _updatereadgeneric(cc);
    if (iom_get_status(cc->graph, &status) == -1)
        MME_LOG(2, "_msgsetspeed", 3544, 0, "Failed iom_get_status");
    cc->curfid = status.fid;
    play_done(cc);
}

int trk_findoffset(void *db, uint64_t trksid, uint64_t fid, uint64_t *offset);

void save_track_offset(struct cc *cc)
{
    uint64_t offset;
    uint64_t fid;

    fid = cc->trk.fid;
    if (fid != 0) {
        if (trk_findoffset(&cc->db, cc->trksid, fid, &offset) != -1)
            trk_saveoffset(cc->trksid, offset);
    } else
        trk_saveoffset(cc->trksid, 0);
}

int trk_reload(void *db, uint64_t trksid);

void _trkreload(struct cc *cc, int rcvid, unsigned flags, void *msg)
{
    uint64_t position;
    uint64_t count;

    if (cc->trksid == 0) {
        MsgError(rcvid, EINVAL);
        return;
    }
    trk_cache_clear(cc, cc->trk.fid);
    if (trk_reload(&cc->db, cc->trksid) == -1) {
        MsgError(rcvid, errno);
        return;
    }
    save_track_offset(cc);
    _validatenexttrack(cc);
    trk_getinfo(&cc->db, cc->trksid, &position, &count, 0, 0, 0);
    if (position != cc->position || count != cc->count) {
        cc->count = count;
        cc->position = position;
        _updatereadgeneric(cc);
        ntfy_add_event(cc->id, 1, 0x25, &cc->trksid, 8);
    }
    MsgReply(rcvid, 0, 0, 0);
}

int trk_containsid(void *db, uint64_t trksid, uint64_t fid);

void _msgsettrksessionid(struct cc *cc, int rcvid, unsigned flags, void *m)
{
    struct cc_genmsg *msg = m;
    struct iom_status status;
    int random;
    int repeat;
    int x58;
    uint64_t trksid;
    int repeatchanged;
    int randomchanged;
    uint64_t fid;
    char detached;

    repeatchanged = 0;
    randomchanged = 0;
    detached = 0;
    trksid = msg->a;
    fid = msg->b;
    if (cc->trksid == trksid) {
        MsgReply(rcvid, 0, 0, 0);
        return;
    }
    if (cc->state != 7) {
        if (trksid == 0) {
            MME_LOG(2, "_msgsettrksessionid", 3634, 0, "Current state is %d, not stopped", cc->state);
            MsgError(rcvid, EBUSY);
            return;
        }
        if (cc->trk.fid != fid) {
            MsgError(rcvid, ECANCELED);
            return;
        }
        if (cc->x25d0 != 0) {
            if (iom_detach_input(cc->graph) == -1) {
                MsgError(rcvid, ECANCELED);
                return;
            }
            cc->inputattached = 0;
            if (iom_get_status(cc->graph, &status) == -1) {
                MME_LOG(2, "_msgsettrksessionid", 3661, 0, "Unable to get status (%d).", errno);
                MsgError(rcvid, errno);
                return;
            }
            if (status.fid != cc->trk.fid) {
                MsgError(rcvid, ECANCELED);
                return;
            }
            cc->x25d0 = 0;
            detached = 1;
        }
        if (trk_containsid(&cc->db, trksid, fid) == 0) {
            MsgError(rcvid, ECANCELED);
            if (detached)
                _setupnext(cc);
            return;
        }
        if (trk_getinfo(&cc->db, trksid, 0, 0, &random, &repeat, &x58) == -1 || trk_set_current(cc, fid) == -1) {
            if (detached)
                _setupnext(cc);
            MsgError(rcvid, ECANCELED);
            return;
        }
    } else {
        _destroygraph(cc);
        fid = 0;
    }
    if (trk_set(&cc->db, cc->id, &random, trksid, &repeat, &x58) == -1) {
        MME_LOG(2, "_msgsettrksessionid", 3719, 0, "Error calling trk_set");
        MsgError(rcvid, errno);
        return;
    }
    if (!(flags & 0x20))
        MsgReply(rcvid, 0, 0, 0);
    trk_cache_clear(cc, fid);
    cc->trksid = trksid;
    cc->x58 = x58;
    if (cc->state != 7)
        save_track_offset(cc);
    if (trksid != 0) {
        if (random != cc->randommode) {
            cc->randommode = random;
            randomchanged = 1;
        }
        if (repeat != cc->repeatmode) {
            cc->repeatmode = repeat;
            repeatchanged = 1;
        }
        if (_updatetrackposition(cc) == -1) {
            MME_LOG(2, "_msgsettrksessionid", 3751, 0, "Could not get tracksession information");
            if (flags & 0x20)
                MsgError(rcvid, errno);
            return;
        }
    } else {
        cc->position = 0;
        cc->count = 0;
        cc->x48 = 0;
        cc->x50 = 0;
    }
    _updatereadgeneric(cc);
    ntfy_add_event(cc->id, 1, 0x25, &trksid, 8);
    if (repeatchanged)
        ntfy_add_event(cc->id, 1, 9, &cc->repeatmode, 4);
    if (randomchanged)
        ntfy_add_event(cc->id, 1, 10, &cc->randommode, 4);
    if (detached)
        _setupnext(cc);
    if (flags & 0x20)
        MsgReply(rcvid, 0, 0, 0);
}

int iom_get_time(int graph, struct iom_time *t);
int iom_seek_time(int graph, uint64_t fid, uint64_t time);

int _seektotime(struct cc *cc, uint64_t time)
{
    struct iom_time cur;

    if (cc->graph == -1)
        return -1;
    if (cc->x25d0 != 0 && _restoreinput(cc) == -1) {
        MME_LOG(2, "_seektotime", 3799, 0, "Could not restore input to perform seek (%d).", errno);
        return -1;
    }
    if (iom_get_time(cc->graph, &cur) == -1) {
        MME_LOG(2, "_seektotime", 3805, 0, "Error %d calling iom_get_time", errno);
        return -1;
    }
    if (iom_seek_time(cc->graph, cur.fid, time) == -1) {
        MME_LOG(2, "_seektotime", 3810, 0, "Error %d calling iom_seek_time", errno);
        return -1;
    }
    return 0;
}

void _msgseek(struct cc *cc, int rcvid, unsigned flags, void *m)
{
    struct cc_genmsg *msg = m;
    uint64_t time;
    int r;

    time = msg->a;
    if (cc->graph == -1) {
        MsgError(rcvid, EBADF);
        return;
    }
    if (cc->trk.flags & 0x40) {
        MsgError(rcvid, ENOTSUP);
        return;
    }
    if (!(flags & 0x20))
        MsgReply(rcvid, 0, 0, 0);
    r = _seektotime(cc, time);
    if (flags & 0x20) {
        if (r == -1)
            MsgError(rcvid, errno);
        else
            MsgReply(rcvid, 0, 0, 0);
    }
}

int iom_seek_chapter(int graph, unsigned short title, unsigned short chapter, uint64_t x);

void _msgseekchapter(struct cc *cc, int rcvid, unsigned flags, void *m)
{
    struct cc_genmsg *msg = m;
    struct cc_error e;
    int ioerr[4];
    uint64_t title;
    uint64_t chapter;
    int r;

    title = msg->a;
    chapter = msg->b;
    if (cc->graph == -1) {
        MsgError(rcvid, EBADF);
        return;
    }
    r = iom_seek_chapter(cc->graph, title, chapter, 0);
    if (r == -1) {
        iom_error(cc, ioerr);
        _mapiomerror(cc, &cc->trk.fid, ioerr, &e);
        play_error(cc, &cc->trk.fid, &e);
    }
    if (r == -1)
        MsgError(rcvid, errno);
    else
        MsgReply(rcvid, 0, 0, 0);
}

void _msgsetscanmode(struct cc *cc, int rcvid, unsigned flags, void *m)
{
    struct cc_genmsg *msg = m;
    struct {
        int a;
        int b;
        uint64_t time;
    } trans;
    uint64_t scan;

    scan = msg->a;
    if (scan != 0 && cc->seekpos < 0) {
        MsgError(rcvid, ENOTSUP);
        return;
    }
    cc->transition = scan;
    if (!(flags & 0x20))
        MsgReply(rcvid, 0, 0, 0);
    if (cc->graph != -1) {
        trans.a = 0;
        trans.b = 0;
        trans.time = scan;
        if (iom_set_transition(cc->graph, &trans) == -1 && verbose > 0)
            MME_LOG(3, "_msgsetscanmode", 3919, 1, "Warning:  Error calling iom_set_transition. Continuing anyways.");
    }
    _updatereadgeneric(cc);
    ntfy_add_event(cc->id, 1, 0xb, &scan, 8);
    if (flags & 0x20)
        MsgReply(rcvid, 0, 0, 0);
}

struct iom_chaptertime {
    unsigned title;
    unsigned chapter;
    uint64_t time;
    uint64_t duration;
};

int iom_get_device_info(int graph, unsigned *info);
int iom_get_chapter_time(int graph, int x, struct iom_chaptertime *ct);
int iom_get_title_info(int graph, unsigned title, unsigned *info);
int iom_get_dvd_status(int graph, void *status);

void _msggettitlechapter(struct cc *cc, int rcvid, unsigned flags, void *m)
{
    unsigned dev[4];
    unsigned ti[4];
    struct iom_chaptertime ct;
    uint64_t prev;
    int err;
    uint64_t *reply = m;

    if (cc->graph == -1) {
        MsgError(rcvid, ENXIO);
        return;
    }
    if (iom_get_device_info(cc->graph, dev) == -1) {
        MME_LOG(2, "_msggettitlechapter", 3949, 0, "Error %d calling iom_get_device_info", errno);
        MsgError(rcvid, errno);
        return;
    }
    if (iom_get_chapter_time(cc->graph, 0, &ct) == -1) {
        MME_LOG(2, "_msggettitlechapter", 3958, 0, "Error %d calling iom_get_chapter_time", errno);
        MsgError(rcvid, errno);
        return;
    }
    while (prev = ct.title, iom_get_title_info(cc->graph, prev, ti) != 0) {
        err = errno;
        if (iom_get_chapter_time(cc->graph, 0, &ct) == -1) {
            MME_LOG(2, "_msggettitlechapter", 3980, 0, "Error %d calling iom_get_chapter_time", errno);
            MsgError(rcvid, errno);
            return;
        }
        if (ct.title == prev) {
            MME_LOG(2, "_msggettitlechapter", 3989, 0, "Error %d calling iom_get_title_info", err);
            MsgError(rcvid, err);
            return;
        }
    }
    reply[0] = ct.title;
    reply[1] = dev[0];
    reply[2] = ct.chapter;
    reply[3] = ti[0];
    MsgReply(rcvid, 0, reply, 32);
}

void _msgsetgetdvd(struct cc *cc, int rcvid, unsigned flags, int req, void *data)
{
    int r;

    r = -1;
    if (cc->graph == -1) {
        MsgError(rcvid, ENXIO);
        return;
    }
    if (req == 0x13) {
        r = iom_get_dvd_status(cc->graph, data);
        if (r != -1)
            MsgReply(rcvid, 0, data, 0x50);
    } else {
        MME_LOG(1, "_msgsetgetdvd", 4022, 0, "Invalid DVD request type %d.", req);
        errno = EINVAL;
    }
    if (r == -1)
        MsgError(rcvid, errno);
}

struct iom_trackinfo {
    char pad[0xc];
    void *text;
};

void _msg21(struct cc *cc, int rcvid, unsigned flags, void *data)
{
    struct iom_trackinfo *ti;

    if (cc->graph == -1) {
        MsgError(rcvid, ENXIO);
        return;
    }
    ti = iom_get_track_info(cc->graph, 0, 0);
    if (ti == 0) {
        MsgError(rcvid, errno);
        return;
    }
    if (ti->text != 0)
        MsgReply(rcvid, 0, ti->text, 64);
    else
        MsgError(rcvid, ENOTSUP);
    iom_free_track_info(ti);
}

int iom_get_angle_info(int graph, void *info);
int iom_get_audio_info(int graph, int index, void *info);
int iom_get_subtitle_info(int graph, int index, void *info);
int iom_get_video_status(int graph, void *status);
int iom_get_video_info(int graph, void *info);
int iom_set_angle(int graph, int index, int value);
int iom_set_subtitle(int graph, int index, int value);
int iom_set_video_properties(int graph, void *props);

void _msgsetgetvideo(struct cc *cc, int rcvid, unsigned flags, int req, struct cc_videoreq *v)
{
    int r;
    int size;

    r = -1;
    size = 0;
    if (cc->graph == -1) {
        errno = ENXIO;
    } else {
        switch (req) {
        case 0x11:
            switch (v->type) {
            case 4:
                r = iom_get_video_info(cc->graph, v);
                size = 0x44;
                break;
            case 0:
                r = iom_get_angle_info(cc->graph, v);
                size = 8;
                break;
            case 1:
                r = iom_get_audio_info(cc->graph, v->index, v);
                size = 0x38;
                break;
            case 2:
                r = iom_get_subtitle_info(cc->graph, v->index, v);
                size = 0x68;
                break;
            case 3:
                r = iom_get_video_status(cc->graph, v);
                size = 0xc;
                break;
            }
            break;
        case 0x12:
            switch (v->type) {
            case 4:
                r = iom_set_video_properties(cc->graph, v->props);
                break;
            case 0:
                r = iom_set_angle(cc->graph, v->index, v->value);
                break;
            case 1:
                r = iom_set_audio(cc->graph, v->index, v->value);
                break;
            case 2:
                r = iom_set_subtitle(cc->graph, v->index, v->value);
                break;
            case 3:
                errno = EINVAL;
                break;
            }
            break;
        default:
            MME_LOG(1, "_msgsetgetvideo", 4132, 0, "Invalid video request type %d.", req);
            errno = EINVAL;
            break;
        }
    }
    if (r == -1) {
        if (verbose > 1)
            MME_LOG(3, "_msgsetgetvideo", 4140, 2, "Error on video request %d: %s (%d)", v->type, strerror(errno), errno);
        MsgError(rcvid, errno);
    } else
        MsgReply(rcvid, 0, size ? v : 0, size);
}

void _getstatus(struct cc *cc)
{
    if (cc->graph == -1)
        goto reset;
    if (iom_get_status(cc->graph, &cc->iomstatus) == -1) {
        MME_LOG(2, "_getstatus", 4166, 0, "Graph failed to return state (%s)", strerror(errno));
        goto reset;
    }
    memset(&cc->iomtime, 0, sizeof(cc->iomtime));
    if (cc->iomstatus.state != 0 && iom_get_time(cc->graph, &cc->iomtime) == -1) {
        MME_LOG(2, "_getstatus", 4174, 0, "Error calling iom_get_time (%s) in state %d", strerror(errno), cc->iomstatus.state);
        goto reset;
    }
    cc->time.time = cc->iomtime.time;
    cc->time.duration = cc->iomtime.duration;
    _updatebufferstate(cc);
    switch (cc->iomstatus.state) {
    case 0:
        cc->state = 7;
        cc->defspeed = 0;
        break;
    case 1:
        cc->state = 7;
        cc->defspeed = 0;
        break;
    case 2:
        cc->state = 3;
        cc->defspeed = 0;
        break;
    case 3:
    case 4:
        cc->defspeed = cc->iomstatus.speed;
        if (cc->iomstatus.speed == 1000)
            cc->state = 2;
        else if (cc->iomstatus.speed > 1000)
            cc->state = 4;
        else if (cc->iomstatus.speed >= 1)
            cc->state = 8;
        else if (cc->iomstatus.speed < -1000)
            cc->state = 5;
        else if (cc->iomstatus.speed < 0)
            cc->state = 9;
        else if (cc->iomstatus.speed == 0)
            cc->state = 3;
        break;
    default:
        MME_LOG(1, "_getstatus", 4219, 0, "Unknown io-media state! %d", cc->iomstatus.state);
        goto reset;
    }
    _updatereadstatus(cc);
    return;
reset:
    cc->time.time = 0;
    cc->time.duration = 0;
    cc->state = 7;
    _updatereadstatus(cc);
}

int iom_get_buffering_status(int graph, unsigned *status);

int _updatebufferstate(struct cc *cc)
{
    unsigned bs;

    cc->x2020 = cc->iomtime.x18;
    cc->x2024 = cc->iomtime.x1c;
    cc->x201c = 1;
    if (cc->iomtime.x1c != 0) {
        if (iom_get_buffering_status(cc->graph, &bs) == -1)
            MME_LOG(2, "_updatebufferstate", 4251, 0, "Could not get buffering status from io-media: %d.", errno);
        else {
            switch (bs) {
            case 0:
                cc->x201c = 1;
                break;
            case 1:
                cc->x201c = 2;
                break;
            case 2:
                cc->x201c = 0;
                break;
            default:
                MME_LOG(2, "_updatebufferstate", 4265, 0, "Invalid buffer state received from io-media: %u", bs);
                break;
            }
        }
    }
    return 0;
}

int updatenowplaying_find_current_fid(void *db, uint64_t msid, const char *mountpath, uint64_t *fid);
int updatenowplaying(void *db, uint64_t ccid, int x58, uint64_t fid, char flag);

int _trkchange(struct cc *cc, char find)
{
    uint64_t fid;
    char flag;

    flag = 0;
    if (cc->trk.playflags & 2) {
        if (cc->x58 == 0) {
            fid = cc->trk.fid;
            if (find) {
                if (updatenowplaying_find_current_fid(&cc->db, cc->trk.msid, cc->trk.mountpath, &cc->trk.fid) == -1)
                    flag |= 1;
                if (fid != cc->trk.fid)
                    cc->trk.copyfid = cc->trk.fid;
            }
        } else if (cc->trk.flags & 0x80)
            flag |= 1;
    }
    if (_updatetrackposition(cc) == -1) {
        MME_LOG(2, "_trkchange", 4334, 0, "Could not get tracksession information");
        return -1;
    }
    _updatereadgeneric(cc);
    return updatenowplaying(&cc->db, cc->id, cc->x58, cc->trk.fid, flag);
}

int _updatereadgeneric(struct cc *cc)
{
    if (pthread_mutex_lock(&cc->cache_mutex) != 0) {
        MME_LOG(1, "_updatereadgeneric", 4351, 0, "Could not lock read cache mutex");
        return -1;
    }
    cc->autopause = cc->autopaused;
    cc->zoneid = cc->zone;
    cc->random = cc->randommode;
    cc->repeat = cc->repeatmode;
    cc->autopause = cc->autopaused;
    cc->trksession = cc->trksid;
    cc->trkcount = cc->position;
    cc->trkindex = cc->count;
    cc->trkcount2 = cc->x48;
    cc->trkindex2 = cc->x50;
    cc->speed = cc->defspeed;
    cc->scanmode = cc->transition;
    pthread_mutex_unlock(&cc->cache_mutex);
    return 0;
}

int _updatereadparams(struct cc *cc)
{
    if (pthread_mutex_lock(&cc->cache_mutex) != 0) {
        MME_LOG(1, "_updatereadparams", 4374, 0, "Could not lock read cache mutex");
        return -1;
    }
    cc->playinginfo = *(struct cc_playinginfo *)&cc->trk;
    pthread_mutex_unlock(&cc->cache_mutex);
    return 0;
}

int _updatereadstatus(struct cc *cc)
{
    if (pthread_mutex_lock(&cc->cache_mutex) != 0) {
        MME_LOG(1, "_updatereadstatus", 4386, 0, "Could not lock read cache mutex");
        return -1;
    }
    cc->status = *(struct cc_status *)&cc->time;
    pthread_mutex_unlock(&cc->cache_mutex);
    return 0;
}

struct mss_driver *getMssPlugin(const char *name);
int trk_new(void *db, const char *sql, uint64_t a, int b, uint64_t *trksid);

void _msgresumemsid(struct cc *cc, int rcvid, unsigned flags, void *m)
{
    struct cc_genmsg *msg = m;
    struct sql_arg arg;
    char query[200];
    uint64_t msid;
    void *res;
    uint64_t info;
    uint64_t newtrksid;
    int random;
    int repeat;
    int x58;
    uint64_t fid;
    int val;
    uint64_t trksid;
    uint64_t savedfid;
    uint64_t offset;
    int randomchanged;
    int repeatchanged;
    struct mss_driver *mss;
    char *err;
    int r;

    randomchanged = 0;
    repeatchanged = 0;
    msid = msg->a;
    if (msid == 0) {
        MsgError(rcvid, EINVAL);
        return;
    }
    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &msid;
    r = sql_exec(&cc->db, 0xa6, "SELECT storage_type, mssname, active  FROM mediastores WHERE msid=?1", &arg, 1, &res);
    if (r == -1 || qdb_rows(res) == 0) {
        MME_LOG(2, "_msgresumemsid", 4423, 0, "Invalid mediastore requested for resume");
        MsgError(rcvid, ENODATA);
        if (r != -1)
            qdb_freeresult(res);
        return;
    }
    if (*(uint64_t *)qdb_cell(res, 0, 2) != 1) {
        qdb_freeresult(res);
        MME_LOG(2, "_msgresumemsid", 4431, 0, "Cannot resume playback on msid %llu that is not active", msid);
        MsgError(rcvid, EINVAL);
        return;
    }
    qdb_cell(res, 0, 0);
    mss = getMssPlugin(qdb_cell(res, 0, 1));
    qdb_freeresult(res);
    if (mss == NULL) {
        MME_LOG(2, "_msgresumemsid", 4439, 0, "Could not find mss for msid %llu", msid);
        MsgError(rcvid, EINVAL);
        return;
    }
    info = 0;
    mss->getinfo(&cc->db, msid, &info);
    if (info & 0x80) {
        if (!(flags & 0x20))
            MsgReply(rcvid, 0, 0, 0);
        sprintf(query, "SELECT fid  FROM library WHERE msid=%llu ORDER BY fid LIMIT 1", msid);
        if (trk_new(&cc->db, query, 0, 0, &newtrksid) == -1) {
            MME_LOG(2, "_msgresumemsid", 4462, 0, "Could not create tracksession for resuming msid %lld", msid);
            goto fail;
        }
        if (trk_set(&cc->db, cc->id, &random, newtrksid, &repeat, &x58) == -1) {
            MME_LOG(2, "_msgresumemsid", 4466, 0, "Error calling trk_set");
            goto fail;
        }
        trk_cache_clear(cc, 0);
        cc->trksid = newtrksid;
        cc->x58 = x58;
        _updatereadgeneric(cc);
        ntfy_add_event(cc->id, 1, 0x25, &newtrksid, 8);
        trk_saveoffset(cc->trksid, 0);
        if (trk_fid_current(cc, &fid) == -1) {
            MME_LOG(2, "_msgresumemsid", 4485, 0, "Could not get fid to play,verify that an FTYPE_DEVICE fid exists for msid %llu", msid);
            goto fail;
        }
        trk_cache_clear(cc, fid);
        cc->seekpos = 1000;
        if (_play(cc, fid, 0, 1) < 0) {
            MME_LOG(2, "_msgresumemsid", 4493, 0, "unable to play fid %llu to resume playback", fid);
            goto fail;
        }
        if (_setspeed(cc, 1000) == -1 || _getresource(cc, cc_randommodes, "shuffle", &val) == -1)
            goto fail;
        random = val;
        if (_getresource(cc, cc_repeatmodes, "repeat", &val) == -1)
            goto fail;
        repeat = val;
        if (random != cc->randommode) {
            cc->randommode = random;
            randomchanged = 1;
        }
        if (repeat != cc->repeatmode) {
            cc->repeatmode = repeat;
            repeatchanged = 1;
        }
        if (_updatetrackposition(cc) == -1) {
            MME_LOG(2, "_msgresumemsid", 4521, 0, "Could not get tracksession information");
            goto fail;
        }
        _updatereadgeneric(cc);
        if (repeatchanged)
            ntfy_add_event(cc->id, 1, 9, &cc->repeatmode, 4);
        if (randomchanged)
            ntfy_add_event(cc->id, 1, 10, &cc->randommode, 4);
    } else {
        arg.idx = 1;
        arg.type = 1;
        arg.len = 8;
        arg.data = &msid;
        if (sql_exec(&cc->db, 0xb5, "SELECT trksessionid, savedposition  FROM trksessions WHERE trksessionid=       (SELECT mediastores.trksessionid          FROM mediastores         WHERE mediastores.msid=?1);", &arg, 1, &res) == -1) {
            MsgError(rcvid, errno);
            MME_LOG(2, "_msgresumemsid", 4556, 0, "Failed statement to get a trksession for msid '%lld'", msid);
            return;
        }
        if (qdb_rows(res) != 1) {
            err = qdb_geterrmsg(cc->db.hdl);
            MME_LOG(0xab, "_msgresumemsid", 4562, 0, "Failed to find active trksession for msid '%lld' (qdb error: %s)", msid, err ? err : "null");
            qdb_freeresult(res);
            MsgError(rcvid, ENODATA);
            return;
        }
        trksid = *(uint64_t *)qdb_cell(res, 0, 0);
        offset = *(uint64_t *)qdb_cell(res, 0, 1);
        qdb_freeresult(res);
        if (cc->trksid != trksid) {
            if (trk_set(&cc->db, cc->id, &random, trksid, &repeat, &x58) == -1) {
                MME_LOG(2, "_msgresumemsid", 4578, 0, "Error calling trk_set");
                MsgError(rcvid, errno);
                return;
            }
        } else {
            random = cc->randommode;
            repeat = cc->repeatmode;
            x58 = cc->x58;
        }
        if (x58 == 1) {
            if (VERBOSE >= 0)
                MME_LOG(3, "_msgresumemsid", 4584, 0, "Invalid to resume playback from a tracksession in browse mode");
            MsgError(rcvid, EINVAL);
            return;
        }
        if (!(flags & 0x20))
            MsgReply(rcvid, 0, 0, 0);
        _destroygraph(cc);
        cc->trksid = trksid;
        cc->x58 = x58;
        if (random != cc->randommode) {
            cc->randommode = random;
            randomchanged = 1;
        }
        if (repeat != cc->repeatmode) {
            cc->repeatmode = repeat;
            repeatchanged = 1;
        }
        if (_updatetrackposition(cc) == -1) {
            MME_LOG(2, "_msgresumemsid", 4610, 0, "Could not get tracksession information");
            goto fail;
        }
        _updatereadgeneric(cc);
        ntfy_add_event(cc->id, 1, 0x25, &trksid, 8);
        if (repeatchanged)
            ntfy_add_event(cc->id, 1, 9, &cc->repeatmode, 4);
        if (randomchanged)
            ntfy_add_event(cc->id, 1, 10, &cc->randommode, 4);
        if (trk_getsavedstate(&cc->db, cc->trksid, &savedfid, 0, 0) == -1) {
            MME_LOG(2, "_msgresumemsid", 4631, 0, "Could not resume msid %lld", msid);
            goto fail;
        }
        if (_resumefid(cc, savedfid, 0, &offset, 8) < 0) {
            if (flags & 0x20)
                MsgError(rcvid, errno);
            _destroygraph(cc);
            MME_LOG(2, "_msgresumemsid", 4641, 0, "Resuming trksession %llu failed", cc->trksid);
            return;
        }
    }
    if (flags & 0x20)
        MsgReply(rcvid, 0, 0, 0);
    return;
fail:
    _destroygraph(cc);
    ntfy_add_event(cc->id, 1, 0x2d, &cc->trksid, 8);
    if (flags & 0x20)
        MsgError(rcvid, errno);
}

int mediacopier_check_copyfid(struct cc_db *db, uint64_t fid);

char *play_url(struct cc_db *db, struct cc_track *t)
{
    char *url;

    if (strcmp(t->mstype, "mediafs_2wire") == 0)
        url = qdb_mprintf("%s", t->path);
    else if (t->mediatype == 1)
        url = qdb_mprintf("cdda://%s/%d?dts=%s", t->mountpath, t->track, t->dts == 6 ? "yes" : "no");
    else if (t->mediatype == 6 || t->mediatype == 3)
        url = qdb_mprintf("dvd://%s/%d/%d", t->mountpath, t->audio1, t->track);
    else if (t->mediatype == 4 || t->mediatype == 5)
        url = qdb_mprintf("vcd://%s/%d/%d", t->mountpath, t->audio1, t->track);
    else if (*(int *)0x0822ba40 == 1 && mediacopier_check_copyfid(db, t->fid) == 1)
        url = qdb_mprintf("tmpfile://%s", t->path);
    else
        url = qdb_mprintf("%s", t->path);
    return url;
}

int iom_set_play_speed(int graph, int speed);

int _restoreinput(struct cc *cc)
{
    struct iom_status status;
    struct iom_time time;
    char *url;

    if (bt_track(&cc->trk)) {
        cc->x25d0 = 0;
        return 0;
    }
    if (VERBOSE > 2)
        MME_LOG(5, "graph_input_restore", 4749, 3, "Attempting to restore playing track %llu to input queue.", cc->trk.fid);
    if (iom_set_play_speed(cc->graph, 0) == -1) {
        MME_LOG(2, "graph_input_restore", 4756, 0, "Unable to pause (%d).", errno);
        return -1;
    }
    if (iom_get_status(cc->graph, &status) == -1) {
        MME_LOG(2, "graph_input_restore", 4764, 0, "Unable to get status (%d).", errno);
        return -1;
    }
    if (status.fid != cc->trk.fid) {
        MME_LOG(2, "graph_input_restore", 4769, 0, "Expected track (%llu) not playing; playing track (%llu).", cc->trk.fid, status.fid);
        errno = EINVAL;
        return -1;
    }
    if (iom_get_time(cc->graph, &time) == -1) {
        MME_LOG(2, "graph_input_restore", 4778, 0, "Unable to get current time information (%d).", errno);
        return -1;
    }
    if (iom_stop(cc->graph) == -1) {
        MME_LOG(2, "graph_input_restore", 4786, 0, "Unable to stop current track (%d).", errno);
        return -1;
    }
    if (iom_detach_input(cc->graph) == -1) {
        MME_LOG(2, "graph_input_restore", 4794, 0, "Unable to detect queued track (%d).", errno);
        return -1;
    }
    cc->inputattached = 0;
    cc->x25d0 = 0;
    url = play_url(&cc->db, &cc->trk);
    if (url == NULL) {
        MME_LOG(2, "graph_input_restore", 4806, 0, "Unable to make input URL string.");
        return -1;
    }
    if (iom_attach_input(cc->graph, url, status.fid) == -1) {
        MME_LOG(2, "graph_input_restore", 4814, 0, "Unable to attach input of \"%s\" (%d).", url, errno);
        free(url);
        return -1;
    }
    free(url);
    cc->inputattached = 1;
    if (iom_set_play_speed(cc->graph, cc->defspeed) == -1) {
        MME_LOG(2, "graph_input_restore", 4826, 0, "Unable to set play speed (%d).", errno);
        return -1;
    }
    if (iom_seek_time(cc->graph, status.fid, time.time) != 0) {
        MME_LOG(2, "graph_input_restore", 4834, 0, "Unable to set position (%d).", errno);
        return -1;
    }
    if (iom_play(cc->graph) == -1) {
        MME_LOG(2, "graph_input_restore", 4842, 0, "Unable to play track (%d).", errno);
        return -1;
    }
    return 0;
}

int abs(int);

int _setspeed(struct cc *cc, int speed)
{
    struct iom_status status;
    int interval;

    if (iom_set_play_speed(cc->graph, speed) == -1) {
        MME_LOG(2, "_setspeed", 4859, 0, "Could not set play speed to %d (%d)", speed, errno);
        return -1;
    }
    if (iom_get_status(cc->graph, &status) == -1) {
        MME_LOG(2, "_setspeed", 4863, 0, "Could not get status in setspeed (%d)", errno);
        return -1;
    }
    cc->defspeed = status.speed;
    cc->iomstatus.speed = status.speed;
    if (speed != 0)
        interval = cc->notifyinterval * 1000 / abs(speed);
    else
        interval = cc->notifyinterval;
    if (iom_set_time_notification(cc->graph, interval) == -1 && VERBOSE >= 0)
        MME_LOG(3, "_setspeed", 4886, 0, "Could not iom_set_time_notification %d ms.  requested was %lld", interval, cc->notifyinterval);
    _updatereadgeneric(cc);
    return 0;
}

int mme_ms_lock(uint64_t msid, int type);
int mme_ms_unlock(uint64_t msid, int type);

int lock_mediastore(uint64_t msid)
{
    if (mme_ms_lock(msid, 2) != 0)
        return -1;
    return 0;
}

void release_mediastore(uint64_t msid)
{
    if (msid != 0)
        mme_ms_unlock(msid, 2);
}

uint64_t mediacopier_get_copyfid(void *db, uint64_t fid);
uint64_t mediacopier_set_priority(void *db, uint64_t fid);

uint64_t trk_copied_fid(void *db, uint64_t fid)
{
    uint64_t copyfid;
    int mode;

    mode = *(int *)0x0822ba40;
    if (mode == 1) {
        copyfid = mediacopier_get_copyfid(db, fid);
        if (copyfid != 0) {
            if (VERBOSE > 0)
                MME_LOG(5, "_setcopyparamsfid", 4918, 1, "Playing copied fid %lld instead of source fid %lld (already copied)", copyfid, fid);
            fid = copyfid;
        } else {
            copyfid = mediacopier_set_priority(db, fid);
            if (copyfid == 0)
                return fid;
            if (VERBOSE > 0)
                MME_LOG(5, "_setcopyparamsfid", 4925, 1, "Playing from copying fid %lld instead of source fid %lld (currently copying)", copyfid, fid);
            fid = copyfid;
        }
    }
    return fid;
}
