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

typedef unsigned long long u64 __attribute__((aligned(4)));

struct pos {
    long long track;
    unsigned long long ptm;
    unsigned long long duration;
    unsigned long long pad;
};

struct graph {
    void *owner;
    char pad0[8];
    void *graph;
    void *filter;
    char pad1a[0x1c - 0x14];
    char gr_mutex[8];
    char event_mutex[0x2c];
    int state;
    char pad1[4];
    char x58[0xc];
    unsigned flags64;
    char pad2[0x7c - 0x68];
    unsigned interval;
    char pad3[8];
    unsigned long long scan;
    int speed;
    char pad4[4];
    struct pos pos;
    char pad5[0xbc - 0xb8];
    struct {
        char pad[0xc];
        u64 last;
        const char *a;
        char pad1[0x10];
        const char *b;
        unsigned flags;
    } run;
    char pad6[0x128 - 0xec];
    unsigned flags128;
};

extern const char msg_nmsdk_onptm_orig_lld[] __asm__("s_08298e78");
extern const char msg_llu_llu[] __asm__("s_08298ea0");
extern const char msg_emitting_eof_based_on_remaining_ptm[] __asm__("s_08298ec0");
extern const char msg_gr_gr_mutex[] __asm__("s_08298f58");
extern const char src_file[] __asm__("s_082981d4");
extern const char msg_onend_flagged_track_for_finished_eve[] __asm__("s_08298f68");
extern const char msg_onend_attempting_stop[] __asm__("s_08298f94");
extern const char msg_nvtrack_mme_track_id_lld_onptm_value[] __asm__("s_08298fac");
extern const char msg_gr_event_mutex[] __asm__("s_08298474");
extern const char msg_time_from_start_llu[] __asm__("s_08298ff8");
extern const char msg_exceeded_scan_time_aborting[] __asm__("s_08299020");
extern const char msg_ptm_notify_setting_ptm_seen[] __asm__("s_08299040");
extern const char fmt_trace[] __asm__("s_0829819c");

long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
int mutex_lock_dbg(void *m, const char *name, const char *file, int line) __asm__("FUN_08062710");
int mutex_unlock_dbg(void *m, const char *name) __asm__("FUN_08062830");
void iom_emit_event(void *owner, int type, void *data, int size) __asm__("FUN_0807b580");
void nvaudio_on_end(struct graph *g) __asm__("FUN_0805d2b8");
void nv_stop_request(void *x, int v) __asm__("FUN_0804c878");
long long *MmGetResourceValue(void *o, const char *name);

static void a2dp_phone_pos(void *filter, struct pos *p)
{
    long long *pos = MmGetResourceValue(filter, "Position");
    long long *dur = MmGetResourceValue(filter, "Duration");

    if (pos && dur && *dur > 0 && *pos >= 0) {
        p->ptm = *pos < *dur ? *pos : *dur;
        p->duration = *dur;
    }
}

void nvaudio_on_ptm(struct graph *g, long long ptm) __asm__("FUN_080549a0");

void nvaudio_on_ptm(struct graph *g, long long ptm)
{
    unsigned long long ms;
    int k;
    long long remain;

    TRACE(6, msg_nmsdk_onptm_orig_lld, ptm);
    if (g->run.flags & 0x10) {
        if (ptm < 0)
            ms = 0;
        else
            ms = (unsigned long long)ptm / 90;
        TRACE(6, msg_llu_llu, ms, g->pos.duration);
        if (g->speed < 0)
            remain = ms / ((k = g->speed / 1000) ? -k : 1);
        else
            remain = (g->pos.duration - ms) / ((k = g->speed / 1000) ? k : 1);
        if (!g->filter && !(g->run.flags & 2) && remain <= 2999) {
            g->run.flags |= 2;
            TRACE(0, msg_emitting_eof_based_on_remaining_ptm, remain);
            iom_emit_event(g->owner, 1, &g->pos, 8);
        }
        if (!g->filter && remain <= 249 && (g->speed < 0 || !g->run.a || !(g->flags128 & 0x20000)) &&
            mutex_lock_dbg(g->gr_mutex, msg_gr_gr_mutex, src_file, 1260) == 0) {
            if (!(g->run.flags & 0x60) && g->state > 1) {
                if (!(g->run.flags & 0x2000) && !(g->flags64 & 2) && !(g->run.flags & 0x200) && !g->run.a) {
                    g->run.flags |= 0x8000;
                    TRACE(0, fmt_trace, msg_onend_flagged_track_for_finished_eve);
                }
                mutex_unlock_dbg(g->gr_mutex, msg_gr_gr_mutex);
                TRACE(0, fmt_trace, msg_onend_attempting_stop);
                nvaudio_on_end(g);
            } else {
                nv_stop_request(g->x58, 1);
                mutex_unlock_dbg(g->gr_mutex, msg_gr_gr_mutex);
            }
        }
        g->pos.ptm = ms;
        if (g->interval && ms - g->run.last >= g->interval) {
            struct pos p = g->pos;

            if (g->filter)
                a2dp_phone_pos(g->filter, &p);
            TRACE(4, msg_nvtrack_mme_track_id_lld_onptm_value, p.track, p.ptm, p.duration);
            mutex_lock_dbg(g->event_mutex, msg_gr_event_mutex, src_file, 1281);
            iom_emit_event(g->owner, 2, &p, 32);
            g->run.last = ms;
            mutex_unlock_dbg(g->event_mutex, msg_gr_event_mutex);
        }
        if (g->scan && g->state > 1) {
            remain = g->speed < 0 ? (g->pos.duration - ms) / ((k = g->speed / 1000) ? -k : 1) : ms;
            TRACE(0, msg_time_from_start_llu, remain);
            if ((unsigned long long)remain >= g->scan) {
                TRACE(4, fmt_trace, msg_exceeded_scan_time_aborting);
                g->run.flags |= 0x8000;
                nvaudio_on_end(g);
            }
        }
    } else {
        g->run.flags |= 0x10;
        TRACE(6, fmt_trace, msg_ptm_notify_setting_ptm_seen);
    }
}
