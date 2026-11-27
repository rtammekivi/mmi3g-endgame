/* asmtree-cflags: -O0 -fomit-frame-pointer */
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
#define TRACE(fmt, ...) TRACEL(0, fmt, __VA_ARGS__)

struct dp_block {
    int x0;
    unsigned long long limit;
    int error;
    int err;
};

struct dp_title_info {
    int x0;
    int chapters;
    int x8;
    unsigned long long length;
    int title;
    int chapter;
    unsigned long long pos;
};

struct dp_flags {
    int x0;
    int x4;
    unsigned flags;
};

struct dp_time_event {
    unsigned long long track;
    unsigned long long pos;
    unsigned long long length;
    int x18;
    int x1c;
};

struct dp_status {
    int x0;
    int x4;
    unsigned mode;
    int code;
    int x10;
    int x14;
};

struct pml_event {
    char pad[0xc];
    unsigned domain;
    char pad0[0x28 - 0x10];
    int sp_total;
    int sp;
    char pad1[0x50 - 0x30];
    int x50;
    int x54;
};

struct iom_graph {
    unsigned long long last_pos;
    unsigned long long track;
    void *owner;
    int x14;
    char gr_mutex[8];
    char pad[0x44 - 32];
    struct dp_flags *cfg;
    char pad0[0x7c - 0x48];
    unsigned state;
    unsigned interval;
    char pad1[0x98 - 0x84];
    unsigned long long pos;
    char pad2[0xbc - 0xa0];
    struct dp_title_info info;
    char pad3[0x1a0 - 0xbc - sizeof(struct dp_title_info)];
    struct dp_status status;
    struct pml_event ev;
    char pad4[0x23c - 0x210];
    struct dp_block block;
};

struct dp_nav {
    char pad[48];
    int sp;
    int sp_total;
    int sp_on;
    char pad1[0xb0a8 - 60];
    struct iom_graph *graph;
};

extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_on_time[] __asm__("s_0829d2dc");
extern const char msg_time_event[] __asm__("s_0829d318");
extern const char msg_on_time_end[] __asm__("s_0829d34c");
extern const char src_file[] __asm__("s_0829c444");
extern const char msg_gr_mutex[] __asm__("s_0829c9c0");
extern const char msg_on_sub_picture[] __asm__("s_0829d354");
extern const char msg_on_sub_picture_end[] __asm__("s_0829d364");
extern const char msg_on_button[] __asm__("s_0829d39c");
extern const char msg_menu_activate[] __asm__("s_0829d428");
extern const char msg_menu_suppressed[] __asm__("s_0829d47c");
extern const char msg_on_terminate[] __asm__("s_0829d4e8");
extern const char msg_on_terminate_end[] __asm__("s_0829d52c");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
}
void nv_emit(void *owner, int what, void *data, int len) __asm__("FUN_0807b580");
unsigned nv_time_seconds(void *t) __asm__("FUN_08113440");
void dp_stop(struct iom_graph *p) __asm__("FUN_0806f014");

int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");

void dp_on_time(struct dp_nav *n, void *t) __asm__("FUN_08067f60");
void dp_on_sub_picture(struct dp_nav *n, int sp, int total, int on) __asm__("FUN_08068250");
void dp_on_button(struct dp_nav *n, int button, int buttons, int selectable, int start) __asm__("FUN_080683fc");
void dp_on_terminate(struct dp_nav *n) __asm__("FUN_08068584");

void dp_on_time(struct dp_nav *n, void *t)
{
    unsigned long long delta;
    unsigned long long now;
    struct dp_time_event ev;

    delta = nv_time_seconds(t) * 1000;
    now = n->graph->pos = delta + n->graph->info.pos;
    if ((n->graph->cfg->flags & 2) && n->graph->block.limit != 0 && delta >= n->graph->block.limit) {
        n->graph->state |= 0x20;
        dp_stop(n->graph);
    }
    if (n->graph->interval && (unsigned)__builtin_abs((int)(now - n->graph->last_pos)) >= n->graph->interval) {
        ev.track = n->graph->track;
        ev.pos = n->graph->pos;
        ev.length = n->graph->info.length;
        TRACEL(5, msg_on_time, n->graph->track, n->graph->pos, n->graph->info.length);
        n->graph->last_pos = now;
        TRACEL(4, fmt_line, msg_time_event);
        nv_emit(n->graph->owner, 2, &ev, 32);
        TRACEL(4, fmt_line, msg_on_time_end);
    }
}

void dp_on_sub_picture(struct dp_nav *n, int sp, int total, int on)
{
    TRACE(fmt_line, msg_on_sub_picture);
    dp_mutex_lock(n->graph->gr_mutex, msg_gr_mutex, src_file, 1056);
    n->sp = sp;
    n->graph->ev.sp = on ? (signed char)sp : -1;
    n->graph->ev.sp_total = n->sp_total = total;
    n->sp_on = on;
    n->graph->ev.x50 = 32;
    nv_emit(n->graph->owner, 11, &n->graph->ev, 88);
    dp_mutex_unlock(n->graph->gr_mutex, msg_gr_mutex);
    TRACE(msg_on_sub_picture_end, total, sp);
}

void dp_on_button(struct dp_nav *n, int button, int buttons, int selectable, int start)
{
    TRACE(msg_on_button, button, buttons, selectable, start);
    if (n->graph->ev.domain <= 4) {
        TRACE(fmt_line, msg_menu_activate);
        n->graph->ev.x50 = 128;
        nv_emit(n->graph->owner, 11, &n->graph->ev, 88);
    } else {
        TRACE(fmt_line, msg_menu_suppressed);
    }
}

void dp_on_terminate(struct dp_nav *n)
{
    TRACE(fmt_line, msg_on_terminate);
    n->graph->status.mode = 1;
    dp_stop(n->graph);
    TRACE(fmt_line, msg_on_terminate_end);
}
