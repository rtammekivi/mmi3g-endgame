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

int MmFindMetadataReader(void *o, void **filter, void **iface);
int MmEventSubscribe(void *o, int ev, void (*fn)(void *obj, int ev, void *data, unsigned size, void *arg), void *arg);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
char *strncpy(char *d, const char *s, size_t n);
void *memcpy(void *d, const void *s, size_t n);
int strcmp(const char *a, const char *b);
int sprintf(char *buf, const char *fmt, ...);
void iom_dbg_line(const char *line, int len);
void nv_emit(void *owner, int what, void *data, int len) __asm__("FUN_0807b580");
int wms_dcmd(void *fd, int dcmd, void *data, int size) __asm__("FUN_08088b60");

struct meta_tags;

struct meta_reader {
    int (*read)(void *filter, struct meta_tags **out);
    void (*free)(struct meta_tags *t);
    int (*find)(struct meta_tags *t, const char *key, int n, void **value, unsigned *fcc, int *len);
};

struct trk_frame {
    unsigned id;
    char text[256];
};

struct a2dp_trk {
    void *owner;
    char pad4[0x10 - 4];
    void *filter;
    char pad14[0x1c - 0x14];
    char file_mutex[8];
    char pad24[0x98 - 0x24];
    long long start;
    char pada0[0xe4 - 0xa0];
    char *path;
    unsigned a_flags;
    char padec[0x128 - 0xec];
    unsigned b_flags;
    char *tags[16];
    short year;
    short pad16e;
    short track;
    char pad172[0x184 - 0x172];
    struct trk_frame frames[6];
    char pad79c[0xef0 - 0x79c];
    unsigned ev_flags;
};

struct a2dp_event {
    long long pos;
    char rest[24];
};

static int a2dp_tag(struct a2dp_trk *t, struct meta_reader *r, struct meta_tags *tags, int i, const char *key)
{
    void *value;
    unsigned fcc;
    int len;

    t->frames[i].id = 0;
    t->frames[i].text[0] = 0;
    t->tags[i] = 0;
    if (!key || !r->find(tags, key, 0, &value, &fcc, &len) || len <= 0)
        return 0;
    t->frames[i].id = 0x55544638;
    strncpy(t->frames[i].text, value, 255);
    t->frames[i].text[255] = 0;
    return 1;
}

static int a2dp_load_tags(struct a2dp_trk *t, int next, int quiet)
{
    struct meta_reader *r = 0;
    struct meta_tags *tags = 0;
    char line[200];
    void *value;
    unsigned fcc;
    int len;
    int n;

    if (!t->filter || MmFindMetadataReader(t->filter, 0, (void **)&r) != 0 || !r) {
        iom_dbg_line(line, sprintf(line, "meta noreader\n"));
        return -1;
    }
    if (r->read(t->filter, &tags) != 0 || !tags) {
        iom_dbg_line(line, sprintf(line, "meta readfail\n"));
        return -1;
    }
    pthread_mutex_lock(t->file_mutex);
    n = a2dp_tag(t, r, tags, 0, "Title");
    n += a2dp_tag(t, r, tags, 1, "Artist");
    a2dp_tag(t, r, tags, 2, 0);
    n += a2dp_tag(t, r, tags, 3, "Album");
    n += a2dp_tag(t, r, tags, 4, "Genre");
    a2dp_tag(t, r, tags, 5, 0);
    t->track = 0;
    if (r->find(tags, "Track", 0, &value, &fcc, &len) && len == 4)
        t->track = *(int *)value;
    if (n) {
        t->a_flags &= ~0x100000;
        t->b_flags &= ~0x100000;
        if (next || !t->path)
            t->b_flags |= 0x4000;
        else
            t->a_flags |= 0x4000;
    }
    if (!quiet)
        iom_dbg_line(line, sprintf(line, "meta load next=%d n=%d track=%d title=%.40s artist=%.40s\n", next, n,
                                   t->track, t->frames[0].text, t->frames[1].text));
    pthread_mutex_unlock(t->file_mutex);
    r->free(tags);
    return n ? 0 : -1;
}

int a2dp_load_metadata(struct a2dp_trk *t, int next)
{
    return a2dp_load_tags(t, next, 0);
}

static void a2dp_emit_metadata(struct a2dp_trk *t)
{
    struct a2dp_event e;

    memset(&e, 0, sizeof e);
    e.pos = t->start;
    nv_emit(t->owner, 14, &e, sizeof e);
}

void a2dp_poll_metadata(struct a2dp_trk *t, int *sent)
{
    char old[2][256];
    char line[160];
    int r;

    pthread_mutex_lock(t->file_mutex);
    memcpy(old[0], t->frames[0].text, 256);
    memcpy(old[1], t->frames[1].text, 256);
    pthread_mutex_unlock(t->file_mutex);
    r = a2dp_load_tags(t, 0, 1);
    if (r != 0)
        return;
    if (*sent && strcmp(old[0], t->frames[0].text) == 0 && strcmp(old[1], t->frames[1].text) == 0)
        return;
    if (!t->path || !(t->ev_flags & 2))
        return;
    *sent = 1;
    a2dp_emit_metadata(t);
    iom_dbg_line(line, sprintf(line, "meta poll evflags=%x path=%d title=%.40s artist=%.40s\n", t->ev_flags,
                               t->path != 0, t->frames[0].text, t->frames[1].text));
}

struct wms_filter {
    int type;
    char pad[12];
    void *dev;
};

static struct {
    void *filter;
    int pos;
    int dur;
    int polls;
} a2dp_time;

int a2dp_poll_position(struct a2dp_trk *t)
{
    struct wms_filter *f = t->filter;
    int tp[2];
    char line[64];
    int r;

    r = !f || !f->dev ? -2 : wms_dcmd(f->dev, 0x4008056e, tp, 8);
    if (r != 0) {
        if (a2dp_time.polls >= 0)
            iom_dbg_line(line, sprintf(line, "pos down r=%d\n", r));
        a2dp_time.polls = -1;
        a2dp_time.filter = 0;
        return -1;
    }
    a2dp_time.pos = tp[0];
    a2dp_time.dur = tp[1];
    a2dp_time.filter = f;
    if (a2dp_time.polls < 0)
        a2dp_time.polls = 0;
    if (a2dp_time.polls++ % 20 == 0)
        iom_dbg_line(line, sprintf(line, "pos poll %d %d\n", tp[0], tp[1]));
    return 0;
}

int a2dp_phone_time(void *filter, long long *pos, long long *dur)
{
    int p = a2dp_time.pos;
    int d = a2dp_time.dur;

    if (!filter || a2dp_time.filter != filter || d <= 0 || p < 0)
        return -1;
    *pos = p < d ? p : d;
    *dur = d;
    return 0;
}

static void a2dp_track_event(void *obj, int ev, void *data, unsigned size, void *arg)
{
    struct a2dp_trk *t = arg;
    char line[96];
    int r;
    int emit;

    r = a2dp_load_metadata(t, 0);
    emit = r == 0 && t->path && (t->ev_flags & 2);
    if (emit)
        a2dp_emit_metadata(t);
    iom_dbg_line(line, sprintf(line, "meta trackev r=%d emit=%d evflags=%x\n", r, emit, t->ev_flags));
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
