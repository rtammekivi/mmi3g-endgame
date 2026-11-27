/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

struct nedl_arg9 {
    int a[9];
};

struct nedl_msg {
    int cmd;
    int arg[18];
    void *sync;
    int *result;
};

extern struct nv_trace nv_trace_obj __asm__("d_083807ac");
#define NV_TRACE (&nv_trace_obj)
extern char nv_trace_guard __asm__("d_0838079c");
#define NV_TRACE_GUARD (&nv_trace_guard)

int atexit(void (*fn)(void));
void *_Znaj(unsigned int n);
void nv_trace_tcf(void) __asm__("FUN_080a0d20");
void nv_trace_print(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
int nedl_send(void *self, struct nedl_msg *m) __asm__("FUN_08098520");

extern const char s_video_frame[] __asm__("s_082a54b4");
extern const char s_video_render[] __asm__("s_082a54d8");
extern const char s_video_capture[] __asm__("s_082a54fc");
extern const char s_video_display[] __asm__("s_082a5524");
extern const char s_video_pan[] __asm__("s_082a554c");
extern const char s_video_line21_data[] __asm__("s_082a5570");
extern const char s_video_step_forward[] __asm__("s_082a5598");
extern const char s_video_transition[] __asm__("s_082a55c4");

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

int nedl_cmd12(void *self, int a, const struct nedl_arg9 *p) __asm__("FUN_08099f40");
int nedl_video_frame(void *self) __asm__("FUN_08099fa0");
int nedl_video_render(void *self) __asm__("FUN_0809a040");
int nedl_video_capture(void *self) __asm__("FUN_0809a0e0");
int nedl_video_display(void *self) __asm__("FUN_0809a180");
int nedl_cmd16(void *self, int a) __asm__("FUN_0809a220");
int nedl_cmd17(void *self, int a) __asm__("FUN_0809a260");
int nedl_cmd18(void *self, int a) __asm__("FUN_0809a2a0");
int nedl_cmd19(void *self, int a, int b) __asm__("FUN_0809a2e0");
int nedl_video_nop0(void *self);
int nedl_video_nop1(void *self);
int nedl_video_nop2(void *self);
int nedl_video_pan(void *self) __asm__("FUN_0809a380");
int nedl_video_line21_data(void *self) __asm__("FUN_0809a420");
int nedl_video_step_forward(void *self) __asm__("FUN_0809a4c0");
int nedl_video_transition(void *self) __asm__("FUN_0809a560");

int nedl_cmd12(void *self, int a, const struct nedl_arg9 *p)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 12;
    m.arg[0] = a;
    *(struct nedl_arg9 *)&m.arg[1] = *p;
    return nedl_send(self, &m);
}

int nedl_video_frame(void *self)
{
    nv_trace_print(nv_trace_get(), 1, s_video_frame);
    return 0x8000000a;
}

int nedl_video_render(void *self)
{
    nv_trace_print(nv_trace_get(), 1, s_video_render);
    return 0x8000000a;
}

int nedl_video_capture(void *self)
{
    nv_trace_print(nv_trace_get(), 1, s_video_capture);
    return 0x8000000a;
}

int nedl_video_display(void *self)
{
    nv_trace_print(nv_trace_get(), 1, s_video_display);
    return 0x8000000a;
}

int nedl_cmd16(void *self, int a)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 16;
    m.arg[0] = a;
    return nedl_send(self, &m);
}

int nedl_cmd17(void *self, int a)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 17;
    m.arg[0] = a;
    return nedl_send(self, &m);
}

int nedl_cmd18(void *self, int a)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 18;
    m.arg[0] = a;
    return nedl_send(self, &m);
}

int nedl_cmd19(void *self, int a, int b)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 19;
    m.arg[0] = a;
    m.arg[1] = b;
    return nedl_send(self, &m);
}

int nedl_video_nop0(void *self)
{
    return 0;
}

int nedl_video_nop1(void *self)
{
    return 0;
}

int nedl_video_nop2(void *self)
{
    return 0;
}

int nedl_video_pan(void *self)
{
    nv_trace_print(nv_trace_get(), 1, s_video_pan);
    return 0x8000000a;
}

int nedl_video_line21_data(void *self)
{
    nv_trace_print(nv_trace_get(), 1, s_video_line21_data);
    return 0x8000000a;
}

int nedl_video_step_forward(void *self)
{
    nv_trace_print(nv_trace_get(), 1, s_video_step_forward);
    return 0x8000000a;
}

int nedl_video_transition(void *self)
{
    nv_trace_print(nv_trace_get(), 1, s_video_transition);
    return 0x8000000a;
}
