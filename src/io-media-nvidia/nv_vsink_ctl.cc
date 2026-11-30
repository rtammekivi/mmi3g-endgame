/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct NvVsMsg {
    union {
        int arg;
        float farg;
    };
    int type;
    int x8;
    int x12;
};

struct NvVsink {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void kick() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    char pad[176];
    float rate;
};

struct NvVsMsgQueue;

extern int nv_vs_tick __asm__("d_082b5314");

void nv_vs_msg_init(NvVsMsg *m, int type) __asm__("FUN_080e1780");
int nv_vs_post_ctl(NvVsink *s, NvVsMsg *m) __asm__("FUN_080e17a0");
int nv_vs_msgq_put(NvVsMsgQueue *q, NvVsMsg *m, int timeout) __asm__("FUN_080e26c0");

struct CNvEvent {
    CNvEvent(int a, int b);
    ~CNvEvent();
    int Wait(int timeout);
    int Handle();
    int d[2];
};
__asm__(".set _ZN8CNvEventC1Eii, FUN_081658c0");
__asm__(".set _ZN8CNvEventD1Ev, FUN_081659a0");
__asm__(".set _ZN8CNvEvent4WaitEi, FUN_08165a00");
__asm__(".set _ZN8CNvEvent6HandleEv, FUN_08165b40");

int nv_vs_post(NvVsink *s, NvVsMsg *m) __asm__("FUN_080e17e0");

int nv_vs_set_rate(NvVsink *s, float f) __asm__("FUN_080e16a0");
int nv_vs_set_rate(NvVsink *s, float f)
{
    s->rate = f;
    NvVsMsg m;
    nv_vs_msg_init(&m, 4);
    m.farg = f;
    return nv_vs_post_ctl(s, &m);
}

void nv_vs_nop(NvVsink *s) __asm__("FUN_080e16e0");
void nv_vs_nop(NvVsink *s)
{
}

void nv_vs_call23(NvVsink *s) __asm__("FUN_080e1700");
void nv_vs_call23(NvVsink *s)
{
    s->v23();
}

void nv_vs_msg_init5b(NvVsMsg *m) __asm__("FUN_080e1720");
void nv_vs_msg_init5b(NvVsMsg *m)
{
    m->type = 5;
}

void nv_vs_msg_init5(NvVsMsg *m) __asm__("FUN_080e1740");
void nv_vs_msg_init5(NvVsMsg *m)
{
    m->type = 5;
}

void nv_vs_msg_init2(NvVsMsg *m, int type) __asm__("FUN_080e1760");
void nv_vs_msg_init2(NvVsMsg *m, int type)
{
    m->type = type;
}

void nv_vs_msg_init(NvVsMsg *m, int type)
{
    m->type = type;
}

int nv_vs_post_ctl(NvVsink *s, NvVsMsg *m)
{
    m->x8 = 0;
    m->x12 = nv_vs_tick;
    if (__builtin_expect(nv_vs_msgq_put((NvVsMsgQueue *)((char *)s + 72), m, 0), 1)) {
        s->kick();
        return 0;
    }
    return 0x80000012;
}

int nv_vs_post(NvVsink *s, NvVsMsg *m)
{
    int r = 0x8000000b;
    CNvEvent ev(0, 0);
    m->x8 = (int)&r;
    m->x12 = ev.Handle();
    nv_vs_msgq_put((NvVsMsgQueue *)((char *)s + 72), m, -1);
    s->kick();
    ev.Wait(-1);
    return r;
}
