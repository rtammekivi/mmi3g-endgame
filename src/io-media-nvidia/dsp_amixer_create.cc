/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: puts=0x080452ac malloc=0x08045300 free=0x08045e64 memcpy=0x0804524c */
extern "C" int puts(const char *s);
extern "C" void *malloc(unsigned int n);
extern "C" void free(void *p);
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct Dsp {
    int x0;
    int h;
    int ch;
};

struct DspMemMap {
    int x0;
    int x4;
    int x8;
    int x12;
    void *buf;
};

struct DspMsg {
    int x0;
    int x4;
    unsigned short cmd;
    short pad;
    int ctx;
    int a;
    union {
        int b;
        unsigned short size;
    };
    int mem;
};

struct AMixer {
    int id;
    int ctx;
    int x8;
    int addr;
    unsigned short size;
    short pad;
    int mem;
    DspMsg msg;
    DspMemMap *map;
};

struct Route {
    int id;
    int on;
    int val;
};

extern Route amixer_routes[5] __asm__("d_082c52e8");

extern const char s_no_ctx[] __asm__("s_082b4234");
extern const char s_init_failed[] __asm__("s_082b4254");
extern const char s_no_memmap[] __asm__("s_082b426c");
extern const char s_load_failed[] __asm__("s_082b4288");
extern const char s_route_failed[] __asm__("s_082b42a0");
extern const char s_gain_failed[] __asm__("s_082b42b8");
extern const char s_maxdelay_failed[] __asm__("s_082b42d0");
extern const char s_delay_failed[] __asm__("s_082b42ec");
extern const char s_dtcp_failed[] __asm__("s_082b4308");
extern const char s_chconf_failed[] __asm__("s_082b4320");
extern const char s_sad_failed[] __asm__("s_082b4348");
extern const char s_unload_failed[] __asm__("s_082b4368");

int dsp_mem_alloc(int h, int ch) __asm__("FUN_08159000");
int dsp_mem_attach(Dsp *d, int mem, int *id) __asm__("FUN_081598a0");
void dsp_mem_map(int h, int ch, int ctx, int addr, unsigned size, DspMemMap *m) __asm__("FUN_08159300");
void dsp_mem_free(int h, int ch, int mem) __asm__("FUN_08159600");
int dsp_ctx_free(Dsp *d, int id) __asm__("FUN_08159920");
void dsp_mem_unmap(int h, int ch, int ctx) __asm__("FUN_08159560");
int dsp_send(Dsp *d, int id, DspMsg *m, int x) __asm__("FUN_081596e0");

int amixer_msg(Dsp *d, AMixer *m, unsigned short a, unsigned short cmd, int x, int y) __asm__("FUN_08147080");

int amixer_create(Dsp *d, AMixer **out) __asm__("FUN_08146e00");
int amixer_create(Dsp *d, AMixer **out)
{
    AMixer *m;
    *out = (AMixer *)malloc(56);
    if (!*out) {
        puts(s_no_ctx);
        return -1;
    }
    (*out)->mem = dsp_mem_alloc(d->h, d->ch);
    dsp_mem_attach(d, (*out)->mem, &(*out)->id);
    if (__builtin_expect(amixer_msg(d, *out, 0x4000, 0, 0, 0) < 0, 0)) {
        dsp_mem_free(d->h, d->ch, (*out)->mem);
        dsp_ctx_free(d, (*out)->id);
        free(*out);
        puts(s_load_failed);
        return -1;
    }
    m = *out;
    DspMsg *r = &m->msg;
    m->ctx = r->ctx;
    if (amixer_msg(d, m, 0x4000, 2, 0, 0) < 0) {
        puts(s_init_failed);
        return -1;
    }
    AMixer *n = *out;
    n->addr = r->a;
    n->size = r->size;
    n->map = (DspMemMap *)malloc(32);
    n = *out;
    if (!n->map) {
        puts(s_no_memmap);
        return -1;
    }
    dsp_mem_map(d->h, d->ch, n->ctx, n->addr, n->size, n->map);
    return 0;
}
