/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-if-conversion -fno-gcse */
struct Frame16 {
    void *d[4];
};

struct HdMsg {
    int type;
    int done;
    void *buf;
    int len;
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
    HdMsg *buf;
    int mutex[2];
    int free_sem[2];
    int used_sem[2];
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    QListener *listener;
};

struct PtrQueue {
    void **buf;
    int mutex[2];
    int free_sem[2];
    int used_sem[2];
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    QListener *listener;
};

struct HdOwner;

struct HdDec;
struct HdDecVt {
    void (*start)(HdDec *d);
    int (*set_param)(HdDec *d, int i, int v);
    int (*set_prop)(HdDec *d, int id, int v);
    int (*f3)(HdDec *d, int a, int b);
    int (*f4)(HdDec *d, int a, int b);
    int (*decode)(HdDec *d, int len, void *buf);
    int (*f6)(HdDec *d);
    int (*f7)(HdDec *d);
    int (*f8)(HdDec *d);
    int (*f9)(HdDec *d, int a, int b);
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
    void *v[4];
    int (*wake)(HdThread *t);
};
struct HdThread {
    HdThreadVt *vt;
    int pad[15];
};

struct NvSignal;
struct NvSignalVt {
    void *v[7];
    int (*post)(NvSignal *s, int done);
};
struct NvSignal {
    NvSignalVt *vt;
};

struct H264Dec {
    void *vt;
    HdThread thread;
    void *iface;
    HdOwner *owner;
    HdDec *dec;
    int event[2];
    PtrQueue *freeq;
    FrameQueue msgq;
    int params[11];
    int flushing;
    int F3(int a, int b) __asm__("FUN_0812acc0");
    int F4(int a, int b) __asm__("FUN_0812ace0");
    int F9(int a, int b) __asm__("FUN_0812ad00");
    int SetParam(int i, int v) __asm__("FUN_0812ad20");
    int GetBuf(void **out, int *size) __asm__("FUN_0812ae80");
    int Push(int len, void *buf) __asm__("FUN_0812af20");
    int PushEos() __asm__("FUN_0812af60");
    int Process() __asm__("FUN_0812afa0");
    int Signal() __asm__("FUN_0812b0c0");
    void Nop() __asm__("FUN_0812b0e0");
    int F10() __asm__("FUN_0812b100");
    int F11() __asm__("FUN_0812b120");
};

HdDec *h264_create(void) __asm__("FUN_081cd3c0");
HdDec *h264_create2(void) __asm__("FUN_081db3c0");
int sem_wait_to(void *s, int timeout) __asm__("FUN_08165dc0");
void sem_post(void *s) __asm__("FUN_08165d60");
void mutex_lock(void *m) __asm__("FUN_08165460");
void mutex_unlock(void *m) __asm__("FUN_08165540");
int ev_wait(void *e, int timeout) __asm__("FUN_08165a00");
int ev_signal(void *e) __asm__("FUN_08165a80");
void ev_reset(void *e) __asm__("FUN_08165ae0");
int pq_put(PtrQueue *q, void *const *v, int timeout) __asm__("FUN_0812ba40");
int pq_get(PtrQueue *q, void **v, int timeout) __asm__("FUN_0812b1c0");
int fq_put(FrameQueue *q, const HdMsg *v, int timeout) __asm__("FUN_0812b2a0");
int fq_get(FrameQueue *q, HdMsg *v, int timeout) __asm__("FUN_0812b380");
NvSignal *nv_signal_get(void) __asm__("FUN_08162ee0");
extern int nv_no_done __asm__("d_082b5314");
void h264dec_dtor(char *p) __asm__("FUN_0812a460");
void h264dec_ddtor(char *p) __asm__("FUN_0812a6e0");

int H264Dec::SetParam(int i, int v)
{
    int created = 0;

    if (i > 10)
        return 0x8000000a;
    if (i == 0) {
        if (__builtin_expect(v == 2, 0) && params[0] != 2) {
            if (dec)
                dec->vt->release(dec);
            dec = h264_create2();
            if (dec)
                dec->vt->attach(dec, owner);
            created = 1;
        } else if (params[0] == 2) {
            if (dec)
                dec->vt->release(dec);
            dec = h264_create();
            if (dec)
                dec->vt->attach(dec, owner);
            created = 1;
        }
    }
    params[i] = v;
    if (__builtin_expect(!dec, 0))
        return 0x8000000a;
    if (created) {
        for (int j = 0; j <= 10; j++)
            dec->vt->set_param(dec, j, params[j]);
    } else
        dec->vt->set_param(dec, i, v);
    return 0;
}
