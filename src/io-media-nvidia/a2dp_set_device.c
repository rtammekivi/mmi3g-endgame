/* asmtree-cflags: -O0 */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define alloca(n) ((((n) + 3) & ~3) < __stackavail() ? __builtin_alloca(n) : 0)
#define DBG_TIME ((long *)0x083807c4)

#define TRACE(fmt, msg)                                                                    \
    do {                                                                                   \
        if (DBG->verbose > 0)                                                              \
            printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg); \
        else                                                                               \
            DBG->verbose = DBG->verbose;                                                   \
    } while (0)

struct a2dp {
    char pad0[8];
    void *owner;
    void *graph;
    void *filter;
    char pad1[0x44 - 0x14];
    int thread;
    char pad2[0xbc - 0x48];
    struct {
        char pad[0x14];
        const char *a;
        char pad1[0x10];
        const char *b;
    } run;
};

extern const char fmt_trace[] __asm__("s_0829819c");
extern const char msg_bluetooth_set_device[] __asm__("s_08298608");
extern const char msg_wms[] __asm__("s_0829862c");
extern const char msg_a2dp_graph_already_running[] __asm__("s_08298634");
extern const char str_a2dp_player[] __asm__("s_0829ba4c");
extern const char msg_a2dp_mmf_control_graph_create_failed[] __asm__("s_08298650");
extern const char str_wms_control[] __asm__("s_08298678");
extern const char msg_couldn_t_load_the_wms_control_filter[] __asm__("s_08298684");
extern const char msg_finalized[] __asm__("s_082986ac");
extern const char msg_wmspath_set_to_s[] __asm__("s_082986d4");
extern const char str_mm_wms_path[] __asm__("s_082a295c");
extern const char msg_attaching_input[] __asm__("s_0829871c");
extern const char msg_input_attached[] __asm__("s_08298750");
extern const char msg_input_attach_failed[] __asm__("s_08298774");
extern const char msg_couldn_t_create_bluetooth_status_thr[] __asm__("s_082987a8");

typedef unsigned int size_t;
void *memset(void *s, int c, size_t n);
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
int strnicmp(const char *a, const char *b, size_t n);
char *strdup(const char *s);
size_t __stackavail(void);
char *strcpy(char *d, const char *s);
char *strcat(char *d, const char *s);
void free(void *p);
int *__get_errno_ptr(void) __attribute__((__const__));
int pthread_create(int *t, void *attr, void *(*fn)(void *), void *arg);
void *MmCreateGraph(const char *type);
void *MmFindFilter(void *graph, const char *name);
int MmFinalizeGraph(void *graph);
int MmDestroyGraph(void *graph);
int MmSetResourceValue(void *mm, const char *name, void *value);
void graph_set_error(void *c, int err, const char *msg) __asm__("FUN_08056080");
void iom_set_error(void *owner, int *err, const char *msg) __asm__("FUN_0807c5e0");
void *a2dp_status_thread(void *arg) __asm__("FUN_08050cf4");
int attach_input(void *c, const char *name, int a, int b) __asm__("FUN_0805d66c");
int wms_bt_rate(const char *url, int *mode) __asm__("FUN_0805e828");
void nvaudio_emit_status(void *c) __asm__("FUN_08050a24");

int MmEventSubscribe(void *o, int ev, void (*fn)(void *obj, int ev, void *data, unsigned size, void *arg), void *arg);
int sprintf(char *buf, const char *fmt, ...);
void iom_dbg_line(const char *line, int len);
void nv_emit(void *owner, int what, void *data, int len) __asm__("FUN_0807b580");

struct a2dp_trk {
    void *owner;
    char pad4[0x98 - 4];
    long long start;
    char pada0[0xe4 - 0xa0];
    char *path;
    char pade8[0xef0 - 0xe8];
    unsigned ev_flags;
};

struct a2dp_event {
    long long pos;
    char rest[24];
};

static void a2dp_emit_metadata(struct a2dp_trk *t)
{
    struct a2dp_event e;

    memset(&e, 0, sizeof e);
    e.pos = t->start;
    nv_emit(t->owner, 14, &e, sizeof e);
}

static void a2dp_track_event(void *obj, int ev, void *data, unsigned size, void *arg)
{
    struct a2dp_trk *t = arg;
    char line[96];
    int emit = t->path && (t->ev_flags & 2);

    if (emit)
        a2dp_emit_metadata(t);
    iom_dbg_line(line, sprintf(line, "meta trackev emit=%d evflags=%x\n", emit, t->ev_flags));
}

int a2dp_set_device(struct a2dp *c, const char *device) __asm__("FUN_08051294");

int a2dp_set_device(struct a2dp *c, const char *device)
{
    int err[4];
    char *url;
    char *name;

    memset(err, 0, sizeof err);
    TRACE(fmt_trace, msg_bluetooth_set_device);
    if (strnicmp(device, msg_wms, 4) != 0) {
        url = strdup(device);
        name = alloca(__builtin_strlen(device) + 5);
        strcpy(name, msg_wms);
        strcat(name, device);
    } else {
        url = strdup(device + 4);
        name = (char *)device;
    }
    if (c->graph) {
        if ((c->run.b && __builtin_strcmp(c->run.b, url) == 0) || (c->run.a && __builtin_strcmp(c->run.a, url) == 0)) {
            free(url);
            return 0;
        }
        free(url);
        graph_set_error(c, 0x10, msg_a2dp_graph_already_running);
        goto fail;
    }
    if (wms_bt_rate(name, 0) < 0) {
        free(url);
        graph_set_error(c, 5, "No bluetooth device connected");
        goto fail;
    }
    if (!(c->graph = MmCreateGraph(str_a2dp_player))) {
        free(url);
        graph_set_error(c, *__get_errno_ptr(), msg_a2dp_mmf_control_graph_create_failed);
        goto fail;
    }
    if (!(c->filter = MmFindFilter(c->graph, str_wms_control))) {
        free(url);
        err[0] = *__get_errno_ptr();
        iom_set_error(c->owner, err, msg_couldn_t_load_the_wms_control_filter);
        goto destroy;
    }
    {
        char line[64];
        int r = MmEventSubscribe(c->graph, 4, a2dp_track_event, c);
        iom_dbg_line(line, sprintf(line, "meta subscribe r=%d\n", r));
    }
    MmFinalizeGraph(c->graph);
    TRACE(fmt_trace, msg_finalized);
    MmSetResourceValue(c->filter, str_mm_wms_path, url);
    TRACE(msg_wmspath_set_to_s, url);
    free(url);
    TRACE(fmt_trace, msg_attaching_input);
    if (attach_input(c, name, 1, 0) != 0) {
        TRACE(fmt_trace, msg_input_attach_failed);
        goto destroy;
    }
    TRACE(fmt_trace, msg_input_attached);
    if (pthread_create(&c->thread, 0, a2dp_status_thread, c) != 0)
        goto thread;
    nvaudio_emit_status(c);
    return 0;
thread:
    err[0] = *__get_errno_ptr();
    iom_set_error(c->owner, err, msg_couldn_t_create_bluetooth_status_thr);
destroy:
    MmDestroyGraph(c->graph);
    c->graph = 0;
    c->filter = 0;
fail:
    return -1;
}
