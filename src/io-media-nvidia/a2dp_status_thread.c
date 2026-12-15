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
void a2dp_poll_metadata(struct a2dp *c, int *sent);
int a2dp_poll_position(struct a2dp *c);
void a2dp_flush_run(struct a2dp *c);
void a2dp_flush_end(struct a2dp *c);
int sprintf(char *s, const char *fmt, ...);
void iom_dbg_line(const char *line, int len);

void *a2dp_status_thread(void *arg) __asm__("FUN_08050cf4");

void *a2dp_status_thread(void *arg)
{
    struct a2dp *c = arg;
    struct timespec ts;
    unsigned long long ns;
    int state;
    int status;
    int speed;
    int cur;
    char line[80];
    void *filter;
    int tick = 0;
    int sent = 0;
    int down = 0;

    while ((filter = c->filter)) {
        a2dp_flush_run(c);
        state = 4;
        cur = speed = c->speed;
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
        if (speed != c->speed) {
            mutex_lock_dbg(c->stop_mutex, msg_gr_stop_mutex, src_file, 544);
            if (c->speed == cur) {
                iom_dbg_line(line, sprintf(line, "bt status=%x speed %d->%d state=%d\n", status, cur, speed, c->state));
                c->speed = speed;
                if (c->state == 2 || c->state == 4)
                    c->state = speed ? 4 : 2;
                nvaudio_emit_status(c);
            }
            mutex_unlock_dbg(c->stop_mutex, msg_gr_stop_mutex);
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
        if (state == 4) {
            if (++tick % (down ? 100 : 10) == 0)
                down = a2dp_poll_position(c) != 0;
            if (!down && tick % 40 == 0)
                a2dp_poll_metadata(c, &sent);
        }
        clock_gettime(0, &ts);
        ns = ts.tv_nsec + 50000000;
        ts.tv_nsec = ns % 1000000000;
        ts.tv_sec += ns / 1000000000;
        mutex_lock_dbg(c->bt_mutex, msg_gr_bt_mutex, src_file, 571);
        pthread_cond_timedwait(c->cond, c->bt_mutex, &ts);
        mutex_unlock_dbg(c->bt_mutex, msg_gr_bt_mutex);
    }
    a2dp_flush_end(c);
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
