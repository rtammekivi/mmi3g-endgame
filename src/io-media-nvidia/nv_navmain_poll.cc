/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */

struct dp_item {
    dp_item();
    ~dp_item();
    int type;
    char pad4[136 - 4];
    char *name;
    int val;
};
__asm__(".set _ZN7dp_itemC1Ev, FUN_081f1e40");
__asm__(".set _ZN7dp_itemD1Ev, FUN_081f1fa0");

struct dp_e40 {
    dp_e40();
    int d[10];
};
__asm__(".set _ZN6dp_e40C1Ev, FUN_08206a40");

struct dp_e16 {
    dp_e16();
    int d[4];
};
__asm__(".set _ZN6dp_e16C1Ev, FUN_08261860");

struct dp_e8 {
    dp_e8();
    int d[2];
};
__asm__(".set _ZN5dp_e8C1Ev, FUN_0820c560");

struct dp_q {
    char d[44];
};

int dp_get90(dp_q *q, dp_item *v, int timeout) __asm__("FUN_081fc960");
int dp_get40(dp_q *q, dp_e40 *v, int timeout) __asm__("FUN_081fca40");
int dp_get16(dp_q *q, dp_e16 *v, int timeout) __asm__("FUN_081fcb40");
int dp_get8(dp_q *q, dp_e8 *v, int timeout) __asm__("FUN_081fcc40");

struct dp_tracer {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int mark(int id, int n);
};

struct dp_trace {
    int f0;
    int f4;
    dp_tracer *p;
    int id;
};

struct dp_scope {
    dp_tracer *p;
    int n;
    int id;
    dp_scope(dp_tracer *tp, int tid, int k)
    {
        n = 4;
        id = tid;
        p = tp;
        if (p && id != -1)
            p->mark(id, k);
    }
    ~dp_scope()
    {
        if (p && id != -1)
            p->mark(id, n);
    }
};

struct dp_sink {
    virtual void set(int val, int type);
    virtual void done(int val, int type, int r);
    virtual void v2();
    virtual void fail(int r);
};

struct dp_dec;
struct dp_vdec;
struct dp_sdec;
struct dp_adec;

int dp_state(dp_dec *d, dp_item *it) __asm__("FUN_0825ba80");
int dp_vput(dp_vdec *d, dp_e40 *e) __asm__("FUN_08207860");
int dp_sput16(dp_sdec *d, dp_e16 *e) __asm__("FUN_0820ca20");
int dp_sput8(dp_sdec *d, dp_e8 *e) __asm__("FUN_0820ca40");

struct dp_vb {
    int v;
};

struct dp_ctx : virtual dp_vb {
    virtual void v0();
    virtual void v1();
    virtual dp_sink *sink();
    virtual void v3();
    virtual dp_sdec *sdec();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual dp_vdec *vdec();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual dp_dec *dec();
    char pad4[0x48 - 4];
    dp_q q16;
    char pad74[0x78 - 0x74];
    dp_q q8;
    char pada4[0xa8 - 0xa4];
    dp_q q40;
    char padd4[0xd8 - 0xd4];
    dp_q q90;
    char pad104[0x167fc - 0x104];
    dp_trace trace;
    int poll() __asm__("FUN_081fad00");
};

int dp_ctx::poll()
{
    dp_item it;
    int r;
    if (dp_get90(&q90, &it, 0)) {
        dp_scope s(trace.p, trace.id, 3);
        sink()->set(it.val, it.type);
        r = dp_state(dec(), &it);
        if (r == 2)
            r = 0;
        sink()->done(it.val, it.type, r);
        return 1;
    }
    dp_e40 e40;
    if (dp_get40(&q40, &e40, 0)) {
        dp_scope s(trace.p, trace.id, 0);
        r = dp_vput(vdec(), &e40);
        if (r < 0)
            sink()->fail(r);
        return 1;
    }
    dp_e16 e16;
    if (dp_get16(&q16, &e16, 0)) {
        dp_scope s(trace.p, trace.id, 1);
        r = dp_sput16(sdec(), &e16);
        if (r < 0)
            sink()->fail(r);
        return 1;
    }
    dp_e8 e8;
    if (dp_get8(&q8, &e8, 0)) {
        dp_scope s(trace.p, trace.id, 2);
        r = dp_sput8(sdec(), &e8);
        if (r < 0)
            sink()->fail(r);
        return 1;
    }
    return 0;
}
