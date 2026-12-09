/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-if-conversion -fno-strict-aliasing */
/* asmtree-syms: fprintf=0x0804557c __divdi3=0x08045630 __divdi3_i4=0x08045630 */
extern "C" {
int fprintf(void *f, const char *fmt, ...);
}
extern const char s_assert[] __asm__("s_082aeb24");
extern const char s_not_m_pt[] __asm__("s_082aeb68");
extern const char s_nvptr_h[] __asm__("s_082aeb70");
extern const char s_m_pt[] __asm__("s_082aeb88");
#define NV_STDERR ((void *)0x08380678)

static inline bool NV_FAILED(int r) { return r < 0; }

struct NvBuf;
struct NvBufVt {
    void *v0;
    int (*release)(NvBuf *b);
};
struct NvBuf {
    NvBufVt *vt;
    int x4;
    int x8;
    unsigned char *data;
    int len;
    long long pts;
};

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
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
    void *v[2];
    int (*video)(NvPsCtl *c, NvBuf *b);
    int (*audio)(NvPsCtl *c, NvBuf *b);
};
struct NvPsCtl {
    NvPsCtlVt *vt;
};

struct NvPsOwner {
    char pad0[12];
    NvPsCtl *ctl;
};

struct NvPsPkt {
    int valid;
    int kind;
    int x8;
    int xc;
    unsigned char *data;
    int len;
    int x18;
    int x1c;
    int x20;
    long long pts;
    long long scr;
};

struct NvPs {
    void *vt;
    char pad4[0x44];
    float speed;
    char pad4c[0x30];
    NvPsOwner o;
    char demux[0xc04];
    char ev[0x1c];
    char queue[0x68];
    NvPtr<NvBuf> ptr;
    char pad18[0xd68 - 0xd18];
    int tracking;
    int pad6c[2];
    long long off;
    long long last;
    int pic;
    int skip;
    int gop;
    long long gop_pts;
    char pad98[0xda8 - 0xd98];
    int state;
};

int nv_ps_src_put(NvPs *s, NvPsPkt *p) __asm__("FUN_080ec280");
int nv_ps_src_put(NvPs *s, NvPsPkt *p)
{
    __asm__ ("" : "+r" (p));
    if (!p->valid) {
        s->ptr.release();
        return 0;
    }
    if (s->tracking) {
        if (p->scr + 100000 < s->last)
            s->off += (s->last - p->scr) * 9 / 100;
    }
    s->last = p->scr;
    s->ptr->data = p->data;
    s->ptr->len = p->len;
    if (s->speed < 0.0) {
        s->off = 0;
        s->tracking = 0;
    } else
        s->tracking = 1;
    if (p->pts != (long long)0x8000000000000000ULL)
        s->ptr->pts = p->pts * 9 / 100 + s->off;
    if (s->speed > 4.0 || s->speed < 0.0) {
        if (p->kind == 0 && s->skip) {
            int key;
            unsigned char *d = p->data;
            if (s->gop && s->state == 2)
                goto drop;
            key = s->pic;
            __asm__ ("" : "+r" (key));
            __asm__ ("" : "+r" (key));
            if (p->pts != (long long)0x8000000000000000ULL)
                s->gop_pts = p->pts;
            for (int i = 0; i < p->len - 6; i++, d++) {
                if (d[0] == 0 && d[1] == 0 && d[2] == 1) {
                    if (d[3] == 0xb3) {
                        s->pic = 1;
                        key = 1;
                    } else if (d[3] == 0) {
                        int t = (d[5] >> 3) & 7;
                        { __typeof__(s->pic) *pbv0_ = &(s->pic); *pbv0_ = t; }
                        if (t == 1) {
                            key = 1;
                            __asm__ ("" : "+r" (key));
                            if (s->state == 0)
                                s->state = 1;
                        } else if (s->state == 1)
                            s->state = 2;
                    }
                }
            }
            if (!key) {
            drop:
                s->skip = 1;
                s->ptr.release();
                return 0;
            }
        }
    }
    int r = 0;
    __asm__ ("" : "+m" (r));
    if (p->kind == 0) {
        r = s->o.ctl->vt->video(s->o.ctl, s->ptr.m_pT);
        s->skip = r != (int)0x80000012;
    } else if (p->kind == 1)
        r = s->o.ctl->vt->audio(s->o.ctl, s->ptr.m_pT);
    if (r == (int)0x80000012)
        return r;
    if (NV_FAILED(r)) {
        s->ptr.release();
        return r;
    }
    s->ptr.release();
    return 0;
}
