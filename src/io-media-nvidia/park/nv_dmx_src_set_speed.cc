/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fpscr_values=0x0837a6b4 __fixsfdi=0x08045804 */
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

struct NvDmxVInfo {
    char pad0[0x10];
    int has_blob;
    NvDmxBlob blob;
    char pad414[0x2c];
    int fourcc;
    int pad444;
    int width;
    int height;
    float aspect;
    float ratio;
};

struct NvDmxAInfo {
    int type;
    int pad4;
    int x8;
    int x12;
    int x16;
    int x20;
    int pad24[8];
    int x56;
};

struct NvDmxTime {
    long long pos;
    int valid;
    int x12;
};

int nv_dmx_src_set_speed(NvDmx *s, float sp) __asm__("FUN_080f8ba0");
int nv_dmx_src_set_speed(NvDmx *s, float sp)
{
    s->speed = sp;
    if (s->fourcc) {
        s->trick = sp < 0.0 || sp > 8.0;
        float f = s->speed;
        if (__builtin_expect(f < 0.0, 0))
            s->step = (long long)(-f * 90000.0f);
        else
            s->step = (long long)(f * 90000.0f);
    } else {
        if (!s->fmt)
            return 0x8000000a;
        s->trick = sp < 0.0 || sp > 8.0;
        s->step = 0;
    }
    float f = s->speed;
    if (f < 0.0)
        f = -f;
    s->skip = (unsigned)(f + 0.99);
    return 0;
}
