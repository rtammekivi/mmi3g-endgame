/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807c4)

#define TRACE(level, fmt, ...)                                                                     \
    do {                                                                                           \
        if (DBG->verbose > level)                                                                  \
            printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
        else                                                                                       \
            DBG->verbose = DBG->verbose;                                                           \
    } while (0)

struct timespec {
    long tv_sec;
    long tv_nsec;
};

struct a2dp {
    char pad0[0x10];
    void *filter;
    char stop_mutex[0x18];
    char bt_mutex[8];
    char cond[0x1c];
    int state;
    char pad1[0x90 - 0x54];
    int speed;
    char pad2[0xbc - 0x94];
    struct {
        char pad[0x14];
        char *a;
        char *next;
    } run;
};

extern const char fmt_trace[] __asm__("s_0829819c");
extern const char msg_mmstatus_stopped[] __asm__("s_08298554");
extern const char msg_mmstatus_paused[] __asm__("s_08298568");
extern const char msg_mmstatus_playing[] __asm__("s_08298578");
extern const char str_a2dp_player[] __asm__("s_0829ba4c");
extern const char msg_strange_filter_status_d[] __asm__("s_0829858c");
extern const char msg_bt_state_reports_stopped_onend_cb_wi[] __asm__("s_082985a8");
extern const char msg_gr_stop_mutex[] __asm__("s_082985e8");
extern const char src_file[] __asm__("s_082981d4");
extern const char msg_gr_bt_mutex[] __asm__("s_082985f8");

long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
int pthread_detach(int t);
int MmStatus(void *filter);
void free(void *p);
char *strdup(const char *s);
int clock_gettime(int clock, struct timespec *ts);
int pthread_cond_timedwait(void *cond, void *mutex, const struct timespec *ts);
int mutex_lock_dbg(void *m, const char *name, const char *file, int line) __asm__("FUN_08062710");
int mutex_unlock_dbg(void *m, const char *name) __asm__("FUN_08062830");
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
int wms_bt_rate(const char *url, int x) __asm__("FUN_0805e828");
void nv_track_open(struct a2dp *c, int x) __asm__("FUN_08059164");
void nvaudio_emit_status(struct a2dp *c) __asm__("FUN_08050a24");

void *a2dp_status_thread(void *arg) __asm__("FUN_08050cf4");

void *a2dp_status_thread(void *arg)
{
    struct a2dp *c = arg;
    struct timespec ts;
    unsigned long long ns;
    int state;
    int status;
    int speed;
    void *filter;

    while ((filter = c->filter)) {
        state = 4;
        speed = c->speed;
        status = MmStatus(filter);
        switch (status) {
        case 1:
        case 2:
        case 4:
        case 8:
        case 0x10:
            state = 1;
            TRACE(6, fmt_trace, msg_mmstatus_stopped);
            break;
        case 0x20:
        case 0x40:
            state = 2;
            speed = 0;
            TRACE(6, fmt_trace, msg_mmstatus_paused);
            break;
        case 0x80:
        case 0x100:
            state = 4;
            speed = 1000;
            TRACE(6, fmt_trace, msg_mmstatus_playing);
            break;
        case 0x200:
            if (speed <= 1000)
                speed = 2000;
            break;
        case 0x400:
            if (speed >= 0)
                speed = -2000;
            break;
        default:
            io_log(str_a2dp_player, 2, msg_strange_filter_status_d, status);
            break;
        }
        if (state != c->state) {
            if (state == 1) {
                TRACE(9, fmt_trace, msg_bt_state_reports_stopped_onend_cb_wi);
                if (c->state == 1 && c->run.next && wms_bt_rate(c->run.next, 0) > 0) {
                    free(c->run.a);
                    c->run.a = strdup(c->run.next);
                    mutex_lock_dbg(c->stop_mutex, msg_gr_stop_mutex, src_file, 551);
                    nv_track_open(c, 0);
                    mutex_unlock_dbg(c->stop_mutex, msg_gr_stop_mutex);
                }
            } else if (state == 4) {
                TRACE(6, fmt_trace, msg_mmstatus_playing);
                mutex_lock_dbg(c->stop_mutex, msg_gr_stop_mutex, src_file, 558);
                nv_track_open(c, 0);
                mutex_unlock_dbg(c->stop_mutex, msg_gr_stop_mutex);
            }
        }
        if (speed != c->speed) {
            c->speed = speed;
            nvaudio_emit_status(c);
        }
        clock_gettime(0, &ts);
        ns = ts.tv_nsec + 500000000;
        ts.tv_nsec = ns % 1000000000;
        ts.tv_sec += ns / 1000000000;
        mutex_lock_dbg(c->bt_mutex, msg_gr_bt_mutex, src_file, 571);
        pthread_cond_timedwait(c->cond, c->bt_mutex, &ts);
        mutex_unlock_dbg(c->bt_mutex, msg_gr_bt_mutex);
    }
    return 0;
}

struct flags {
    char pad[0xebc + 0x34];
    unsigned flags;
};

unsigned flags_update(struct flags *f, unsigned set, unsigned clear) __asm__("FUN_08051244");

unsigned flags_update(struct flags *f, unsigned set, unsigned clear)
{
    if (set || clear)
        f->flags = (f->flags | (set & ~4)) & ~clear | 1;
    return f->flags;
}

#include "a2dp_avrcp.h"

struct avrcp_error {
    int code;
    int x4;
    long long err;
};

int pthread_cond_wait(void *cond, void *mutex);
int TimerTimeout(int id, int flags, const void *notify, const unsigned long long *ntime, unsigned long long *otime);
int read(int fd, void *buf, unsigned n);
int delay(unsigned ms);
int open(const char *path, int flags, ...);
int close(int fd);
int devctl(int fd, int cmd, void *data, int n, int *info);
int strnicmp(const char *a, const char *b, unsigned n);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int pthread_cond_signal(void *c);
int pthread_join(int t, void **v);
void *memcpy(void *d, const void *s, unsigned n);
void iom_emit_event(void *owner, int what, void *data, int len) __asm__("FUN_0807b580");
void owner_hold(void *owner) __asm__("FUN_0807ba00");
void owner_release(void *owner) __asm__("FUN_0807ba40");
void avrcp_emit_status(struct avrcp_graph *c) __asm__("FUN_08050a24");
int avrcp_track_open(struct avrcp_graph *c, int x) __asm__("FUN_08059164");

static int avrcp_gone(struct avrcp_graph *c, struct avrcp *v)
{
    struct avrcp_error ev;
    int r;

    r = mdev_get_status(v->mdev);
    if (r == 9 || r == 48) {
        io_log(str_a2dp_player, 2, "device is no longer available (err =%d)", r);
        ev.code = 0x40001;
        ev.x4 = 1;
        ev.err = r;
        iom_emit_event(c->owner, 8, &ev, 16);
        return -1;
    }
    return 0;
}

static unsigned short avrcp_sync(struct avrcp_graph *c, struct avrcp *v, unsigned short mask, int *start)
{
    long long track;

    mdev_get_info(v->mdev, &v->info, 1);
    if (mask) {
        if (mask & v->info.changed & 1) {
            TRACE(0, fmt_trace, "SYNCSTATE REPORTING TITLE CHANGE!:");
            c->pos.ptm = v->info.pos;
        }
        if (mask & v->info.changed & 2) {
            track = c->pos.track;
            memcpy(&c->pos, &v->info.id, sizeof c->pos);
            c->pos.track = track;
        }
        if (mask & v->info.changed & 4)
            TRACE(0, fmt_trace, "SYNCSTATE REPORTING METADATA CHANGE!:");
        if ((mask & v->info.changed & 8) && c->state > 1) {
            if (!(v->info.flags & 4) || v->info.speed < 1) {
                TRACE(0, fmt_trace, "Syncstate switching to PAUSED state to match device");
                c->speed = 0;
            } else {
                c->speed = v->info.speed;
                *start = 1;
            }
        }
    }
    return v->info.changed;
}

void *a2dp_avrcp_thread(void *arg)
{
    struct avrcp_graph *c = arg;
    struct avrcp *v = AVRCP(c);
    struct timespec ts;
    unsigned long long ns;
    long long d;
    int count = 5;
    int meta = 1;
    int wait = 100;
    int speed;
    int start;
    int r;

    mutex_lock_dbg(c->bt_mutex, msg_gr_bt_mutex, src_file, 845);
    TRACE(0, fmt_trace, "AVRCP status thread running...");
    while (v->open) {
        if (c->state == 0) {
            if (pthread_cond_wait(c->cond, c->bt_mutex) != 0)
                break;
            continue;
        }
        clock_gettime(0, &ts);
        ns = ts.tv_nsec + ((v->info.attr & 1) ? 100000000 : 500000000);
        ts.tv_nsec = ns % 1000000000;
        ts.tv_sec += ns / 1000000000;
        r = pthread_cond_timedwait(c->cond, c->bt_mutex, &ts);
        if (r != 0 && r != 260) {
            io_log(str_a2dp_player, 2, "statusthread failed timedwait on condvar (err =%d)", r);
            break;
        }
        if (!v->open)
            break;
        if (!((c->flags | c->flags128) & 0x1000) || c->state <= 1) {
            TRACE(6, fmt_trace, "AVRCP STATUS gr->flags & BT_STARTED == 0, not watching anymore");
            continue;
        }
        mutex_unlock_dbg(c->bt_mutex, msg_gr_bt_mutex);
        mutex_lock_dbg(c->stop_mutex, msg_gr_stop_mutex, src_file, 879);
        mutex_lock_dbg(c->bt_mutex, msg_gr_bt_mutex, src_file, 880);
        if (!v->open) {
            mutex_unlock_dbg(c->stop_mutex, msg_gr_stop_mutex);
            break;
        }
        owner_hold(c->owner);
        if (avrcp_gone(c, v) != 0) {
            owner_release(c->owner);
            mutex_unlock_dbg(c->stop_mutex, msg_gr_stop_mutex);
            break;
        }
        speed = c->speed;
        start = 0;
        if (mdev_state(v->mdev))
            avrcp_sync(c, v, 0xffff, &start);
        if (mdev_check_track(v->mdev)) {
            avrcp_sync(c, v, 0xffff, &start);
            TRACE(0, fmt_trace, "AVRCP triggering EV_TRACK");
            iom_emit_event(c->owner, 3, &c->pos, 8);
            avrcp_sync(c, v, 0xffff, &start);
            c->last = c->interval;
            c->pos.ptm = 0;
            meta = 1;
        }
        avrcp_sync(c, v, 0xffff, &start);
        if (c->interval) {
            d = c->pos.ptm - c->last;
            if (d >= (long long)c->interval || -d >= (long long)c->interval) {
                iom_emit_event(c->owner, 2, &c->pos, 32);
                c->last = c->pos.ptm;
            }
        }
        if (mdev_check_info(v->mdev, v->meta.ptr) == 0) {
            if (r == 0 && --count == 0) {
                meta = 1;
                count = 5;
            }
        } else {
            avrcp_sync(c, v, 0xffff, &start);
            meta = 1;
        }
        avrcp_sync(c, v, 0xffff, &start);
        if (c->speed != speed) {
            avrcp_emit_status(c);
            if (speed == 0) {
                meta = 1;
                wait = 1000;
            }
        }
        if (start && c->state > 1 && c->state != 4) {
            if (!c->a && c->next)
                c->a = strdup(c->next);
            if (c->a) {
                mutex_unlock_dbg(c->bt_mutex, msg_gr_bt_mutex);
                avrcp_track_open(c, 0);
                mutex_lock_dbg(c->bt_mutex, msg_gr_bt_mutex, src_file, 930);
            }
        }
        mutex_unlock_dbg(c->stop_mutex, msg_gr_stop_mutex);
        if (meta && (c->ev_flags & 2) && v->open) {
            TRACE(0, fmt_trace, "METADATA EVENT OUT!!!");
            mutex_unlock_dbg(c->bt_mutex, msg_gr_bt_mutex);
            delay(wait);
            iom_emit_event(c->owner, 14, 0, 0);
            mutex_lock_dbg(c->bt_mutex, msg_gr_bt_mutex, src_file, 940);
            wait = 100;
        }
        meta = 0;
        owner_release(c->owner);
    }
    mutex_unlock_dbg(c->bt_mutex, msg_gr_bt_mutex);
    TRACE(0, fmt_trace, "AVRCP STATUS THREAD TERMING");
    return 0;
}

void a2dp_avrcp_close(struct avrcp_graph *c)
{
    struct avrcp *v = AVRCP(c);

    if (!v->mdev)
        return;
    pthread_mutex_lock(c->bt_mutex);
    v->open = 0;
    pthread_cond_signal(c->cond);
    pthread_mutex_unlock(c->bt_mutex);
    if (v->started) {
        TRACE(0, fmt_trace, "Joining bluetooth status thread");
        pthread_join(c->thread, 0);
        v->started = 0;
    }
    pthread_mutex_lock(c->bt_mutex);
    mdev_stop(v->mdev);
    pthread_mutex_unlock(c->bt_mutex);
    mdev_free(v->mdev);
    v->mdev = 0;
    if (v->ctl) {
        close(v->ctl - 1);
        v->ctl = 0;
    }
}

void a2dp_avrcp_eof(struct avrcp_graph *c)
{
    struct avrcp *v = AVRCP(c);
    const char *name = v->stream;
    int ev[4] = { 5, 0, 0, 0 };
    unsigned long long ns = 20000000;
    char b[4];
    int fd;
    int r;

    if (!strnicmp(name, "wms:", 4))
        name += 4;
    if (name[0] && (fd = open(name, 0)) != -1) {
        r = devctl(fd, 0x532, 0, 0, 0);
        if (r != 0) {
            if (r != 89 && r != 25)
                TRACE(0, fmt_trace, "BT_EOF devctl to BT stack failed!");
            TimerTimeout(0, 0x50, ev, &ns, 0);
            read(fd, b, 1);
        }
        close(fd);
    }
}
