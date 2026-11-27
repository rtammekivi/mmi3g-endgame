/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvAsfCtl;
struct NvAsfCtlVt {
    void *v[5];
    void (*done)(NvAsfCtl *c);
};
struct NvAsfCtl {
    NvAsfCtlVt *vt;
};

struct NvAsfStream {
    char pad0[12];
    unsigned char id;
    char pad13[3];
    int key;
};

struct NvAsfPkt {
    NvAsfStream *st;
    char pad4[24];
    int key;
};

struct NvAsfSrc {
    void *vt;
    char pad4[0x44];
    volatile float speed;
    char pad4c[0x40];
    NvAsfCtl *ctl;
    char pad90[0x27c];
    char vq[4];
    char aq[4];
    char vb[4];
    char ab[4];
    char pad31c[0x24];
    unsigned vid;
    unsigned aid;
    int vwait;
    int await;
    int x350;
};

void nv_src_notify(NvAsfSrc *s, int x) __asm__("FUN_080f77a0");
int nv_asf_src_put(NvAsfSrc *s, NvAsfPkt *p, int x, void *q, void *b) __asm__("FUN_08101320");

int nv_asf_src_done(NvAsfSrc *s) __asm__("FUN_081011e0");
int nv_asf_src_done(NvAsfSrc *s)
{
    s->ctl->vt->done(s->ctl);
    nv_src_notify(s, 0);
    return 3;
}

int nv_asf_src_packet(NvAsfSrc *s, NvAsfPkt *p, int x) __asm__("FUN_08101220");
int nv_asf_src_packet(NvAsfSrc *s, NvAsfPkt *p, int x)
{
    NvAsfStream *st = p->st;
    unsigned id = st->id;
    if (id == s->vid) {
        if (s->vwait) {
            if (!p->key || !st->key)
                return 0;
        }
        s->vwait = 0;
        double sp = s->speed;
        if ((sp > 1.0 || sp < 0.0) && !p->st->key)
            return 0;
        return nv_asf_src_put(s, p, x, s->vq, s->vb);
    }
    if (id == s->aid) {
        if (s->await && !p->key)
            return 0;
        s->await = 0;
        return nv_asf_src_put(s, p, x, s->aq, s->ab);
    }
    return 0;
}
