/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c atoh=0x080457c8 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

struct nv_sink;
struct nv_sink_vt {
    void *pad[4];
    int (*notify)(struct nv_sink *s, int id, int what);
};
struct nv_sink {
    struct nv_sink_vt *vt;
};

struct nv_notify {
    char pad0[24];
    struct nv_sink *sink;
    int id;
    int x32;
    int pad36;
    int x40;
};

struct nv_cap {
    char pad0[52];
    void *handle;
    int pad56;
    int running;
};

struct nv_cap_args {
    int x0;
    void *handle;
    int cfg[5];
};

struct nv_dev {
    char pad0[64];
    struct nv_cap cap;
    int cfg[5];
    char pad94[0xb4 - 0x94];
    float rate;
    char padb8[0xf0 - 0xb8];
    int xf0;
    char padf4[0xfc - 0xf4];
    struct nv_notify ntf;
};

struct nv_rate_args {
    char pad0[36];
    float rate;
};

struct nv_id {
    char pad0[0xc4];
    unsigned char id[40];
};

unsigned long atoh(const char *s);

extern struct nv_trace nv_trace_obj __asm__("d_083807ac");
#define NV_TRACE (&nv_trace_obj)
extern char nv_trace_guard __asm__("d_0838079c");
#define NV_TRACE_GUARD (&nv_trace_guard)

int atexit(void (*fn)(void));
void *_Znaj(unsigned int n);
void nv_trace_tcf(void) __asm__("FUN_080a0d20");
void nv_trace_print(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
int nv_get_error(void) __asm__("FUN_08150aa0");
const char *nv_error_str(int err) __asm__("FUN_081506a0");
int nv_capture_enable(void *h, int on) __asm__("FUN_08156340");

extern const char s_start_failed[] __asm__("s_082a5a48");
extern const char s_stop_failed[] __asm__("s_082a5a74");

static __inline__ struct nv_trace *nv_trace_get(void)
{
    if (*NV_TRACE_GUARD == 0) {
        struct nv_trace *t = NV_TRACE;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = _Znaj(0x2000);
        *NV_TRACE_GUARD = 1;
        atexit(nv_trace_tcf);
    }
    return NV_TRACE;
}

int nv_capture_start(struct nv_dev *self, struct nv_cap_args *a) __asm__("FUN_080a01c0");
int nv_capture_stop(struct nv_dev *self) __asm__("FUN_080a02e0");
int nv_capture_set_rate(struct nv_dev *self, const struct nv_rate_args *a) __asm__("FUN_080a03c0");
int nv_capture_true(void) __asm__("FUN_080a03e0");
int nv_parse_id(const struct nv_id *self, unsigned int *a, unsigned int *b, unsigned int *c) __asm__("FUN_080a0400");

int nv_capture_start(struct nv_dev *self, struct nv_cap_args *a)
{
    struct nv_notify *n = &self->ntf;
    struct nv_cap *c;
    unsigned int i;
    if (n->sink && n->id != -1)
        n->sink->vt->notify(n->sink, n->id, 4);
    self->ntf.x32 = 0;
    c = &self->cap;
    if (c->running == 0) {
        c->handle = a->handle;
        self->xf0 = 0;
        self->cap.running = 1;
        self->ntf.x40 = 0;
        for (i = 0; i < 5; i++)
            self->cfg[i] = a->cfg[i];
        if (nv_capture_enable(c->handle, 1) == 0)
            nv_trace_print(nv_trace_get(), 1, s_start_failed, nv_error_str(nv_get_error()));
    }
    return 0;
}

int nv_capture_stop(struct nv_dev *self)
{
    struct nv_notify *n = &self->ntf;
    struct nv_cap *c;
    if (n->sink && n->id != -1)
        n->sink->vt->notify(n->sink, n->id, 5);
    c = &self->cap;
    if (c->running) {
        c->running = 0;
        if (nv_capture_enable(c->handle, 0) == 0)
            nv_trace_print(nv_trace_get(), 1, s_stop_failed, nv_error_str(nv_get_error()));
    }
    return 0;
}

int nv_capture_set_rate(struct nv_dev *self, const struct nv_rate_args *a)
{
    self->rate = a->rate;
    return 0;
}

int nv_capture_true(void)
{
    return 1;
}

int nv_parse_id(const struct nv_id *self, unsigned int *a, unsigned int *b, unsigned int *c)
{
    char buf[16];
    unsigned int i;
    *a = 0;
    *b = 0;
    *c = 0;
    for (i = 1; i < 40; i += 2) {
        unsigned char ch = self->id[i];
        if ((unsigned char)(ch - '0') > 22 || (unsigned char)(ch - ':') <= 6)
            return 0x8000000a;
    }
    buf[0] = self->id[15];
    buf[1] = self->id[13];
    buf[2] = self->id[11];
    buf[3] = self->id[9];
    buf[4] = self->id[7];
    buf[5] = self->id[5];
    buf[6] = self->id[3];
    buf[7] = self->id[1];
    buf[8] = 0;
    *a = atoh(buf);
    buf[0] = self->id[31];
    buf[1] = self->id[29];
    buf[2] = self->id[27];
    buf[3] = self->id[25];
    buf[4] = self->id[23];
    buf[5] = self->id[21];
    buf[6] = self->id[19];
    buf[7] = self->id[17];
    buf[8] = 0;
    *b = atoh(buf);
    buf[0] = self->id[33];
    buf[1] = self->id[35];
    buf[2] = self->id[37];
    buf[3] = self->id[39];
    buf[4] = 0;
    *c = atoh(buf);
    return 0;
}
