/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc */
extern "C" void *_Znaj(unsigned int n);

struct Frame16 {
    void *d[4];
};

struct QListener;
struct QListenerVt {
    void *r0;
    void *r1;
    void (*not_empty)(QListener *l, void *q);
    void (*not_full)(QListener *l, void *q);
};
struct QListener {
    QListenerVt *vt;
};

struct FrameQueue {
    Frame16 *buf;
    int mutex[2];
    int free_sem[2];
    int used_sem[2];
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    QListener *listener;
};

struct PtrQueue;

struct HdOwner;
struct HdOwnerVt {
    void *v[5];
    int (*set_lo)(HdOwner *o, int v);
    void *v6;
    int (*set_hi)(HdOwner *o, int v);
    void *v8[4];
    int (*set_mode)(HdOwner *o, int v);
};
struct HdOwner {
    HdOwnerVt *vt;
};

struct HdDec;
struct HdDecVt {
    void (*start)(HdDec *d);
    int (*set_param)(HdDec *d, int i, int v);
    int (*set_prop)(HdDec *d, int id, int v);
    int (*f3)(HdDec *d);
    int (*f4)(HdDec *d);
    int (*decode)(HdDec *d, int len, void *buf);
    int (*f6)(HdDec *d);
    int (*f7)(HdDec *d);
    int (*f8)(HdDec *d);
    int (*f9)(HdDec *d);
    int (*f10)(HdDec *d);
    int (*f11)(HdDec *d);
    int (*attach)(HdDec *d, HdOwner *o);
    void *v13[2];
    int (*release)(HdDec *d);
};
struct HdDec {
    HdDecVt *vt;
};

struct HdThread;
struct HdThreadVt {
    void *v[2];
    void (*start)(HdThread *t, int x);
    void *v3;
    int (*wake)(HdThread *t);
};
struct HdThread {
    HdThreadVt *vt;
    int pad[15];
};

struct H264Dec;
struct H264DecVt {
    void *v[12];
    int (*stop)(H264Dec *h);
};

struct H264Dec {
    H264DecVt *vt;
    HdThread thread;
    void *iface;
    HdOwner *owner;
    HdDec *dec;
    int event[2];
    PtrQueue *freeq;
    FrameQueue msgq;
    int params[11];
    int flushing;
    int Init(HdOwner *o) __asm__("FUN_0812a960");
    int Stop() __asm__("FUN_0812aa40");
    int SetProp(int id, int v) __asm__("FUN_0812aaa0");
    int F7() __asm__("FUN_0812ab40");
};

HdDec *h264_create(void) __asm__("FUN_081cd3c0");
int pq_put(PtrQueue *q, void *const *v, int timeout) __asm__("FUN_0812ba40");
void ev_reset(void *e) __asm__("FUN_08165ae0");

int H264Dec::Init(HdOwner *o)
{
    owner = o;
    __builtin_memset(params, 0, sizeof params);
    dec = h264_create();
    if (dec)
        dec->vt->attach(dec, o);
    for (unsigned i = 0; i < 4; i++) {
        void *p = _Znaj(0x10000);
        pq_put(freeq, &p, -1);
    }
    ev_reset(event);
    thread.vt->start(&thread, 0);
    return 0;
}

int H264Dec::Stop()
{
    flushing = 1;
    if (dec)
        dec->vt->start(dec);
    vt->stop(this);
    return 0;
}

int H264Dec::SetProp(int id, int v)
{
    if (id == 0) {
        int lo = v & 0xffff;
        unsigned hi = (unsigned)v >> 16;
        owner->vt->set_lo(owner, lo);
        owner->vt->set_hi(owner, hi);
    } else if (id == 2)
        owner->vt->set_mode(owner, v);
    if (__builtin_expect(dec != 0, 1))
        return dec->vt->set_prop(dec, id, v);
    return 0x8000000a;
}

int H264Dec::F7()
{
    if (dec)
        return dec->vt->f7(dec);
    return 0;
}
