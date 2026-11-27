/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvGCtl;

struct NvG {
    void *vt;
    char pad4[0x7c];
    char x80[0xc];
    NvGCtl *ctl;
    char demux[0x1d4];
    char ev[0x1c];
    char pad280[0x24];
    char queue[0x68];
};

int nv_ev_init(void *e, int x) __asm__("FUN_0819b8e0");
int nv_ev_destroy(void *e) __asm__("FUN_0819bba0");
int nv_queue_init(void *q, int size) __asm__("FUN_08106ec0");
int nv_queue_destroy(void *q) __asm__("FUN_08106ee0");
int nv_g_open(void *d, void *x) __asm__("FUN_08117480");
int nv_g_close(void *d) __asm__("FUN_08117500");

int nv_src_g_open(NvG *s, NvGCtl *ctl) __asm__("FUN_080fad00");
int nv_src_g_open(NvG *s, NvGCtl *ctl)
{
    s->ctl = ctl;
    int r = nv_ev_init(s->ev, 0);
    if (__builtin_expect(NV_FAILED(r), 1))
        return r;
    r = nv_g_open(s->demux, s->x80);
    if (NV_FAILED(r)) {
        nv_ev_destroy(s->ev);
        return r;
    }
    r = nv_queue_init(s->queue, 0x1800000);
    if (NV_FAILED(r)) {
        nv_g_close(s->demux);
        nv_ev_destroy(s->ev);
        return r;
    }
    return 0;
}

int nv_src_g_close(NvG *s) __asm__("FUN_080fadc0");
int nv_src_g_close(NvG *s)
{
    nv_queue_destroy(s->queue);
    nv_g_close(s->demux);
    nv_ev_destroy(s->ev);
    return 0;
}
