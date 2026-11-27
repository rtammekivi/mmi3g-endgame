/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: memset=0x08045954 */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807f8)

#define TRACEL(level, fmt, ...) \
    if (DBG->verbose > level) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose

struct graph_err {
    int code;
    int a;
    int b;
    int c;
};

struct dp_chapter {
    int title;
    int chapter;
    unsigned long long pos;
    unsigned long long dur;
};

struct dp_title_info {
    int chapters;
    int x4;
    unsigned long long length;
};

struct dp_angle {
    int angles;
    int angle;
};

struct dp_chapter_time {
    unsigned long long x0;
    unsigned long long offset;
    unsigned long long pos;
};

struct iom_graph {
    int x0;
    int x4;
    unsigned long long track;
    void *owner;
    void *err_handle;
    char gr_mutex[8];
    char event_mutex[8];
    char stop_mutex[8];
    char pad[0x84 - 0x30];
    char clock[0x98 - 0x84];
    unsigned long long pos;
    char pad1[0xc0 - 0xa0];
    struct dp_title_info title_info;
    struct dp_chapter chapter;
    char pad2[0xf4 - 0xe8];
    struct dp_angle angle;
    char pad20[0x1d0 - 0xfc];
    unsigned long long ev_pos;
    char pad3[0x1f0 - 0x1d8];
    int pml_wait;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_pml_wait[] __asm__("s_0829e894");
extern const char msg_stop_mutex[] __asm__("s_0829eef4");
extern const char msg_seek_chapter_failed[] __asm__("s_0829efdc");
extern const char msg_chapter_time_in[] __asm__("s_0829f008");
extern const char msg_gr_mutex[] __asm__("s_0829f01c");
extern const char msg_chapter_time_out[] __asm__("s_0829f030");
extern const char msg_chapter_info_in[] __asm__("s_0829f044");
extern const char msg_chapter_info_out[] __asm__("s_0829f058");
extern const char msg_title_info_in[] __asm__("s_0829f06c");
extern const char msg_title_mismatch[] __asm__("s_0829f088");
extern const char msg_title_info_out[] __asm__("s_0829f0c0");
extern const char msg_angle_info[] __asm__("s_0829f0dc");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
void *memset(void *d, int c, unsigned n);
}
void graph_error(void *h, struct graph_err *e, const char *msg, ...) __asm__("FUN_0807c5e0");
int nv_io_busy(void *p) __asm__("FUN_0807774c");
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");
int dp_play_chapter(struct iom_graph *g, int title, int chapter, int wait, unsigned long long pos) __asm__("FUN_08072288");

int discplayer_seek_chapter(struct iom_graph *g, int title, int chapter, unsigned long long pos) __asm__("FUN_080726a8");
int discplayer_get_chapter_time(struct iom_graph *g, struct dp_chapter_time *t, struct dp_chapter *c) __asm__("FUN_080727cc");
int discplayer_get_chapter_info(struct iom_graph *g, int title, int chapter, struct dp_chapter *c) __asm__("FUN_08072934");
int discplayer_get_title_info(struct iom_graph *g, int title, struct dp_title_info *t) __asm__("FUN_08072a64");
int discplayer_get_angle_info(struct iom_graph *g, struct dp_angle *a) __asm__("FUN_08072bf8");

int discplayer_seek_chapter(struct iom_graph *g, int title, int chapter, unsigned long long pos)
{
    int r;
    struct graph_err err;
    struct graph_err busy;

    dp_mutex_lock(g->stop_mutex, msg_stop_mutex, src_file, 2499);
    if (nv_io_busy(g->clock) && title && chapter) {
        if (g->pml_wait) {
            err.code = 0x30003;
            graph_error(g->err_handle, &err, msg_pml_wait);
            dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
            return -1;
        }
        r = dp_play_chapter(g, title, chapter, 1, pos);
    } else {
        memset(&busy, 0, 16);
        r = -1;
        graph_error(g->err_handle, &busy, msg_seek_chapter_failed);
    }
    dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
    return r;
}

int discplayer_get_chapter_time(struct iom_graph *g, struct dp_chapter_time *t, struct dp_chapter *c)
{
    TRACEL(5, fmt_line, msg_chapter_time_in);
    dp_mutex_lock(g->gr_mutex, msg_gr_mutex, src_file, 2521);
    t->x0 = 0;
    t->pos = g->pos;
    t->offset = t->pos - g->ev_pos;
    *c = g->chapter;
    dp_mutex_unlock(g->gr_mutex, msg_gr_mutex);
    TRACEL(5, fmt_line, msg_chapter_time_out);
    return 0;
}

int discplayer_get_chapter_info(struct iom_graph *g, int title, int chapter, struct dp_chapter *c)
{
    TRACEL(5, fmt_line, msg_chapter_info_in);
    dp_mutex_lock(g->gr_mutex, msg_gr_mutex, src_file, 2533);
    *c = g->chapter;
    dp_mutex_unlock(g->gr_mutex, msg_gr_mutex);
    TRACEL(5, fmt_line, msg_chapter_info_out);
    return 0;
}

int discplayer_get_title_info(struct iom_graph *g, int title, struct dp_title_info *t)
{
    int r;
    struct graph_err err;

    r = 0;
    TRACEL(5, fmt_line, msg_title_info_in);
    dp_mutex_lock(g->gr_mutex, msg_gr_mutex, src_file, 2555);
    if (g->chapter.title == title)
        *t = g->title_info;
    else {
        memset(&err, 0, 16);
        err.code = 0x30005;
        graph_error(g->err_handle, &err, msg_title_mismatch, title, g->chapter.title);
        r = -1;
    }
    dp_mutex_unlock(g->gr_mutex, msg_gr_mutex);
    TRACEL(5, fmt_line, msg_title_info_out);
    return r;
}

int discplayer_get_angle_info(struct iom_graph *g, struct dp_angle *a)
{
    dp_mutex_lock(g->gr_mutex, msg_gr_mutex, src_file, 2572);
    TRACEL(0, fmt_line, msg_angle_info);
    *a = g->angle;
    dp_mutex_unlock(g->gr_mutex, msg_gr_mutex);
    return 0;
}
