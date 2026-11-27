/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

struct nedl_msg {
    int cmd;
    union {
        int arg[18];
        struct {
            int a;
            float b;
            float c;
            int d;
            int e;
            float f;
        } c6;
        struct {
            int a;
            float f;
            int b;
        } c5;
    } u;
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

extern const char s_output_get_info[] __asm__("s_082a4f34");
extern const char s_output_get_display_modes[] __asm__("s_082a4f5c");
extern const char s_output_get_tv_modes[] __asm__("s_082a4f8c");
extern const char s_output_get_tv_connectors[] __asm__("s_082a4fb8");
extern const char s_output_set_lut[] __asm__("s_082a4fe8");
extern const char s_output_set_display_blanking[] __asm__("s_082a5010");
extern const char s_output_set_panel_brightness[] __asm__("s_082a5044");
extern const char s_output_get_panel_brightness[] __asm__("s_082a5078");
extern const char s_set_power_save_mode[] __asm__("s_082a50ac");
extern const char s_set_closed_caption_enable[] __asm__("s_082a50d8");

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

int nedl_cmd0(void *self) __asm__("FUN_08098660");
int nedl_cmd1(void *self, int a, int b, int c, int d, int e, int f) __asm__("FUN_080986a0");
int nedl_cmd2(void *self) __asm__("FUN_080986e0");
int nedl_output_get_info(void *self) __asm__("FUN_08098720");
int nedl_output_get_display_modes(void *self) __asm__("FUN_080987c0");
int nedl_output_get_tv_modes(void *self) __asm__("FUN_08098860");
int nedl_output_get_tv_connectors(void *self) __asm__("FUN_08098900");
int nedl_cmd3(void *self, int a, int b) __asm__("FUN_080989a0");
int nedl_cmd4(void *self, int a) __asm__("FUN_080989e0");
int nedl_cmd5(void *self, int a, float f, int b) __asm__("FUN_08098a20");
int nedl_output_set_lut(void *self) __asm__("FUN_08098a60");
int nedl_output_set_display_blanking(void *self) __asm__("FUN_08098b00");
int nedl_output_set_panel_brightness(void *self) __asm__("FUN_08098ba0");
int nedl_output_get_panel_brightness(void *self) __asm__("FUN_08098c40");
int nedl_set_power_save_mode(void *self) __asm__("FUN_08098ce0");
int nedl_set_closed_caption_enable(void *self) __asm__("FUN_08098d80");
int nedl_cmd6(void *self, int a, float b, float c, int d, int e, float f) __asm__("FUN_08098e20");

int nedl_cmd0(void *self)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 0;
    return nedl_send(self, &m);
}

int nedl_cmd1(void *self, int a, int b, int c, int d, int e, int f)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 1;
    m.u.arg[0] = a;
    m.u.arg[1] = b;
    m.u.arg[2] = c;
    m.u.arg[3] = d;
    m.u.arg[4] = e;
    m.u.arg[5] = f;
    return nedl_send(self, &m);
}

int nedl_cmd2(void *self)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 2;
    return nedl_send(self, &m);
}

int nedl_output_get_info(void *self)
{
    nv_trace_print(nv_trace_get(), 1, s_output_get_info);
    return 0x8000000a;
}

int nedl_output_get_display_modes(void *self)
{
    nv_trace_print(nv_trace_get(), 1, s_output_get_display_modes);
    return 0x8000000a;
}

int nedl_output_get_tv_modes(void *self)
{
    nv_trace_print(nv_trace_get(), 1, s_output_get_tv_modes);
    return 0x8000000a;
}

int nedl_output_get_tv_connectors(void *self)
{
    nv_trace_print(nv_trace_get(), 1, s_output_get_tv_connectors);
    return 0x8000000a;
}

int nedl_cmd3(void *self, int a, int b)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 3;
    m.u.arg[0] = a;
    m.u.arg[1] = b;
    return nedl_send(self, &m);
}

int nedl_cmd4(void *self, int a)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 4;
    m.u.arg[0] = a;
    return nedl_send(self, &m);
}

int nedl_cmd5(void *self, int a, float f, int b)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 5;
    m.u.arg[0] = a;
    m.u.c5.f = f;
    m.u.arg[2] = b;
    return nedl_send(self, &m);
}

int nedl_output_set_lut(void *self)
{
    nv_trace_print(nv_trace_get(), 1, s_output_set_lut);
    return 0x8000000a;
}

int nedl_output_set_display_blanking(void *self)
{
    nv_trace_print(nv_trace_get(), 1, s_output_set_display_blanking);
    return 0x8000000a;
}

int nedl_output_set_panel_brightness(void *self)
{
    nv_trace_print(nv_trace_get(), 1, s_output_set_panel_brightness);
    return 0x8000000a;
}

int nedl_output_get_panel_brightness(void *self)
{
    nv_trace_print(nv_trace_get(), 1, s_output_get_panel_brightness);
    return 0x8000000a;
}

int nedl_set_power_save_mode(void *self)
{
    nv_trace_print(nv_trace_get(), 1, s_set_power_save_mode);
    return 0x8000000a;
}

int nedl_set_closed_caption_enable(void *self)
{
    nv_trace_print(nv_trace_get(), 1, s_set_closed_caption_enable);
    return 0x8000000a;
}

int nedl_cmd6(void *self, int a, float b, float c, int d, int e, float f)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 6;
    m.u.arg[0] = a;
    m.u.c6.b = b;
    m.u.c6.c = c;
    m.u.arg[3] = d;
    m.u.arg[4] = e;
    m.u.c6.f = f;
    return nedl_send(self, &m);
}
