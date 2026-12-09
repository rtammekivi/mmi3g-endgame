/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fpscr_values=0x0837a6b4 __fixsfdi=0x08045804 */
struct NvBuf;
struct NvBufVt {
    void *v0;
    int (*release)(NvBuf *b);
};
struct NvBuf {
    NvBufVt *vt;
};

struct NvDmxBlob {
    int w[256];
};

struct NvDmxCtl;

struct NvDmx {
    void *vt;
    char pad4[0x44];
    volatile float speed;
    char pad4c[0x34];
    char x80[8];
    NvDmxCtl *ctl;
    char demux[0x994];
    char ev[0x1c];
    char queue[0x68];
    NvBuf *pa;
    NvBuf *pb;
    unsigned long long dur;
    long long step;
    unsigned skip;
    int trick;
    int done;
    int has_audio;
    int fourcc;
    int width;
    int height;
    unsigned num;
    unsigned den;
    float aspect;
    int has_blob;
    NvDmxBlob blob;
    short fmt;
    short padeea;
    int xeec;
    int xef0;
    int xef4;
    int xef8;
    long long t;
    int valid;
};

int nv_dmx_src_set_speed(NvDmx *s, float sp) __asm__("FUN_080f8ba0");
static inline float nv_fabs(float x) { if (x < 0.0) x = -x; return x; }
int nv_dmx_src_set_speed(NvDmx *s, float sp)
{
    s->speed = sp;
    if (*(volatile int *)&s->fourcc) {
        *(volatile int *)&s->trick = sp < 0.0 || sp > 8.0;
        float f = s->speed;
        s->step = (long long)(__builtin_expect(f < 0.0, 0) ? -f * 90000.0f : f * 90000.0f);
    } else {
        if (!s->fmt)
            return 0x8000000a;
        s->trick = sp < 0.0 || sp > 8.0;
        s->step = 0;
    }
    s->skip = (unsigned)(nv_fabs(s->speed) + 0.99);
    return 0;
}
