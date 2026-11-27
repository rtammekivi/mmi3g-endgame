/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807f8)

#define TRACE(fmt, ...) \
    if (DBG->verbose > 0) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose

struct dp_event {
    int code;
    int x4;
    unsigned long long x8;
};

struct dp_block {
    int x0;
    int x4;
    int x8;
    int error;
    int err;
};

struct iom_graph {
    char pad[0x23c];
    struct dp_block block;
};

struct dp_nav {
    char pad[0xb0a8];
    struct iom_graph *graph;
};

struct dp_cmd_cb;

extern const char src_file[] __asm__("s_0829c444");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char fmt_where[] __asm__("s_0829cd64");
extern const char msg_on_cmd_start[] __asm__("s_0829cd58");
extern const char msg_on_cmd_end_name[] __asm__("s_0829cd84");
extern const char msg_on_cmd_end_in[] __asm__("s_0829cd90");
extern const char msg_error_emitted[] __asm__("s_0829cd9c");
extern const char msg_error_blocked[] __asm__("s_0829cdc4");
extern const char fmt_where_err[] __asm__("s_0829cdd4");
extern const char msg_on_cmd_end_out[] __asm__("s_0829cdf8");
extern const char *cmd_names[] __asm__("d_082c45b0");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
void *memset(void *d, int c, unsigned n);
}
int nv_failed(unsigned hr) __asm__("FUN_0804f7ec");
int dp_map_error(unsigned hr) __asm__("FUN_08063e20");
void dp_send_error(struct iom_graph *p, struct dp_event *ev, int fatal) __asm__("FUN_08064470");
const char *nv_error_string(unsigned hr) __asm__("FUN_080bbbc0");
void dp_cmd_done(struct dp_cmd_cb *c, unsigned hr) __asm__("FUN_08077904");

void dp_on_cmd_start(struct dp_nav *n, struct dp_cmd_cb *cb, int cmd) __asm__("FUN_080668bc");
void dp_on_cmd_end(struct dp_nav *n, struct dp_cmd_cb *cb, unsigned cmd, unsigned hr) __asm__("FUN_08066964");
void dp_on_ignored(struct dp_nav *n, int x) __asm__("FUN_08066c88");

void dp_on_cmd_start(struct dp_nav *n, struct dp_cmd_cb *cb, int cmd)
{
    TRACE(fmt_where, src_file, 821, msg_on_cmd_start, cmd_names[cmd]);
}

void dp_on_cmd_end(struct dp_nav *n, struct dp_cmd_cb *cb, unsigned cmd, unsigned hr)
{
    struct dp_event ev;

    memset(&ev, 0, 16);
    TRACE(fmt_line, msg_on_cmd_end_in);
    if (nv_failed(hr)) {
        ev.code = dp_map_error(hr);
        ev.x4 = 0;
        ev.x8 = cmd;
        if ((cmd == 0 || cmd == 3 || ev.code == 0x40002) && n->graph->block.error == 0) {
        } else {
            if (n->graph->block.error == 0) {
                dp_send_error(n->graph, &ev, 0);
                TRACE(msg_error_emitted, ev.code);
            } else {
                TRACE(fmt_line, msg_error_blocked);
            }
        }
    }
    TRACE(fmt_where_err, src_file, 850, msg_on_cmd_end_name, cmd_names[cmd], nv_error_string(hr));
    if (cb) {
        struct dp_cmd_cb *c = cb;
        dp_cmd_done(c, hr);
    }
    if (n->graph->block.error == 0 && (cmd == 0 || cmd == 3))
        nv_failed(hr);
    TRACE(fmt_line, msg_on_cmd_end_out);
}

void dp_on_ignored(struct dp_nav *n, int x)
{
}
