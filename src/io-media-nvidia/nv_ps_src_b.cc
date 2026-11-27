/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fpscr_values=0x0837a6b4 __fixdfdi=0x08045b10 __divdi3_i4=0x08045630 */
static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

struct NvBuf;
struct NvBufVt {
    void *v0;
    int (*release)(NvBuf *b);
};
struct NvBuf {
    NvBufVt *vt;
};

template <class T> struct NvPtr {
    T *m_pT;
    void release()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->vt->release(p);
        }
    }
};

struct NvPsCtl;
struct NvPsCtlVt {
    void *v[5];
    int (*done)(NvPsCtl *c);
    int (*fail)(NvPsCtl *c, int err);
};
struct NvPsCtl {
    NvPsCtlVt *vt;
};

struct NvPs;
struct NvPsVt {
    void *v[17];
    int (*f17)(NvPs *s);
};

struct NvPs {
    NvPsVt *vt;
    char pad4[0x44];
    volatile float speed;
    char pad4c[0x34];
    char x80[8];
    NvPsCtl *ctl;
    char demux[0xc04];
    char ev[0x1c];
    char queue[0x68];
    NvPtr<NvBuf> ptr;
    unsigned long long dur;
    int has_dur;
    int pad24;
    unsigned rate;
    int pad2c;
    int d30;
    int pad34;
    int d38;
    int d3c;
    float d40;
    float d44;
    int pad48;
    int d4c;
    unsigned d50;
    int d54;
    int d58;
    int pad5c;
    int d60;
    int pad64;
    int d68;
    long long d6c;
    long long d74;
    int pad7c;
    int pad80;
    int d84;
    int d88;
    int active;
    long long limit;
    long long cur;
    long long step;
    int mode;
};

struct NvPsVInfo {
    char pad0[0x440];
    int fourcc;
    int pad444;
    int x448;
    int x44c;
    float x450;
    float x454;
};

struct NvPsAInfo {
    int type;
    int pad4[2];
    int x12;
    int x16;
    int x20;
    int pad24[8];
    int x56;
    int x60;
};

struct NvPsTime {
    long long pos;
    int valid;
    int x12;
};

int nv_ev_init(void *e, int x) __asm__("FUN_0819b8e0");
int nv_ev_destroy(void *e) __asm__("FUN_0819bba0");
int nv_ev_start(void *e, int x, int a, int b) __asm__("FUN_0819bc60");
int nv_ev_dur(void *e, int x, unsigned long long *d) __asm__("FUN_0819be60");
int nv_ev_seek(void *e, unsigned long long pos) __asm__("FUN_0819bca0");
int nv_ev_tell(void *e, unsigned long long *pos) __asm__("FUN_0819be40");
int nv_ev_read(void *e, unsigned long long n, unsigned char *buf, unsigned long long *got) __asm__("FUN_0819cb20");
int nv_ps_open(void *d, void *x) __asm__("FUN_08122540");
int nv_ps_close(void *d) __asm__("FUN_08122580");
int nv_ps_start(void *d) __asm__("FUN_08122760");
int nv_ps_process(void *d, void *s) __asm__("FUN_081229c0");
int nv_ps_seek(void *d, void *s, long long t, long long *out) __asm__("FUN_081235e0");
int nv_ps_get_pos(void *d, long long *out) __asm__("FUN_08124460");
int nv_queue_init(void *q, int size) __asm__("FUN_08106ec0");
int nv_queue_destroy(void *q) __asm__("FUN_08106ee0");
int nv_src_notify(NvPs *s, int x) __asm__("FUN_080f77a0");

int nv_ps_src_reset(NvPs *s) __asm__("FUN_080ebd80");
int nv_ps_src_reset(NvPs *s)
{
    s->d68 = 0;
    s->d74 = 0;
    return 0;
}

int nv_ps_src_release(NvPs *s) __asm__("FUN_080ebda0");
int nv_ps_src_release(NvPs *s)
{
    s->ptr.release();
    return 0;
}

int nv_ps_src_call17(NvPs *s) __asm__("FUN_080ebde0");
int nv_ps_src_call17(NvPs *s)
{
    return s->vt->f17(s);
}

int nv_ps_src_get_dur(NvPs *s, int x, unsigned long long *d) __asm__("FUN_080ebe00");
int nv_ps_src_get_dur(NvPs *s, int x, unsigned long long *d)
{
    *d = s->dur;
    return 0;
}

int nv_ps_src_seek_file(NvPs *s, int x, unsigned long long pos) __asm__("FUN_080ebe20");
int nv_ps_src_seek_file(NvPs *s, int x, unsigned long long pos)
{
    return nv_ev_seek(s->ev, pos);
}
