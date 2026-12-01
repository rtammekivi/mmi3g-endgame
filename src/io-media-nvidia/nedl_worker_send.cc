/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct CNvEvent {
    CNvEvent(int manual, int state);
    ~CNvEvent();
    int Wait(int timeout);
    int d[2];
};
__asm__(".set _ZN8CNvEventC1Eii, FUN_081658c0");
__asm__(".set _ZN8CNvEventD1Ev, FUN_081659a0");
__asm__(".set _ZN8CNvEvent4WaitEi, FUN_08165a00");

struct nedl_wcmd {
    int type;
    int arg;
    int v[5];
    CNvEvent *done;
    int *result;
    float f;
};

struct nv_cqueue {
    int d[13];
};

int nv_cqueue_put(nv_cqueue *q, const nedl_wcmd *c, int timeout) __asm__("FUN_080a2460");

struct nedl_worker {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Wake();
    char pad4[60];
    nv_cqueue queue;
};

int nedl_worker_post(nedl_worker *self, nedl_wcmd *c) __asm__("FUN_0809f7c0");
int nedl_worker_post(nedl_worker *self, nedl_wcmd *c)
{
    int result;
    CNvEvent ev(0, 0);
    result = 0;
    c->done = &ev;
    c->result = &result;
    if (nv_cqueue_put(&self->queue, c, -1))
        self->Wake();
    ev.Wait(-1);
    return result;
}
