/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c _Znaj=0x08044fdc atexit=0x08045b1c */
extern "C" void *memcpy(void *d, const void *s, unsigned n);
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

int nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void nv_trace_nop(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");
void nv_spy_trace_tcf(void) __asm__("FUN_0816cb40");

static inline nv_trace *nv_trace_get(void)
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(nv_spy_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_bad_request[] __asm__("s_082b5db0");
extern const char s_bad_command[] __asm__("s_082b5de0");

struct INvUnknown {
    virtual int v0();
    virtual int Release();
    virtual int v2();
};

struct INvSocket : virtual INvUnknown {
    virtual int v3();
    virtual int v4();
    virtual int Close();
};

struct INvMsgBuf {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual unsigned Size();
    virtual char *Data();
    virtual int v9();
    virtual int v10();
    virtual void SetSize(unsigned n);
};

struct NvSpyMsg {
    void *d[3];
};

struct NvSpyQueue {
    char x[1];
};

int nv_spy_queue_put(NvSpyQueue *q, const NvSpyMsg *v, int timeout) __asm__("FUN_0816d3c0");

struct INvSpyTarget {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int Wake();
    char x4[60];
    NvSpyQueue queue;
};

struct NvSpyHdr {
    int cmd;
    int len;
};

struct NvSpyThread;
typedef bool (NvSpyThread::*NvSpyCmd)(NvSpyHdr *h);

struct NvSpyThread {
    char x0[112];
    NvSpyCmd cmds[8];
    INvSpyTarget *target;
    INvSocket *sock;
    INvMsgBuf *msg;
    int xbc;
    int order;
    char reply[0x1084];
};

int nv_spy_recv(NvSpyThread *s) __asm__("FUN_0816c4e0");
void nv_spy_send(NvSpyThread *s) __asm__("FUN_0816c460");

static inline void nv_get(void *d, INvMsgBuf *m, unsigned n)
{
    void *(*cp)(void *, const void *, unsigned) = memcpy;
    cp(d, m->Data(), n);
}

static inline void nv_put(INvMsgBuf *m, const void *s, unsigned n)
{
    memcpy(m->Data() + 4, s, n);
}

int nv_spy_run(NvSpyThread *s) __asm__("FUN_0816c220");
int nv_spy_run(NvSpyThread *const s)
{
    bool cont;
    NvSpyHdr h;
    do {
        int hr = nv_spy_recv(s);
        if (~hr < 0) {
            nv_get(&h, s->msg, 8);
            if (h.cmd <= 7) {
                cont = (s->*s->cmds[h.cmd])(&h);
                INvMsgBuf *m = s->msg;
                nv_put(m, s->reply, 0x1084);
                m->SetSize(0x1088);
                nv_spy_send(s);
            } else {
                nv_trace_print(nv_trace_get(), 1, s_bad_command);
                break;
            }
        } else {
            nv_trace_nop(nv_trace_get(), 3, s_bad_request);
            cont = false;
            s->sock->Close();
            s->sock->Release();
        }
    } while (cont);
    NvSpyMsg e;
    e.d[2] = s;
    e.d[1] = 0;
    e.d[0] = 0;
    INvSpyTarget *t = s->target;
    if (nv_spy_queue_put(&t->queue, &e, -1))
        t->Wake();
    return 0;
}
