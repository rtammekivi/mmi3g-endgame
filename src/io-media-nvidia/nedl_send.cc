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

struct nedl_msg {
    int cmd;
    int arg[18];
    CNvEvent *sync;
    int *result;
};

int nedl_queue_put(void *q, nedl_msg *m, int timeout) __asm__("FUN_080a3020");

struct nedl_obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Wake();
    char pad4[60];
    char queue[52];
};

struct nedl {
    char pad0[88];
    nedl_obj obj;
};

int nedl_send(nedl *self, nedl_msg *m) __asm__("FUN_08098520");
int nedl_send(nedl *self, nedl_msg *m)
{
    int result;
    CNvEvent ev(0, 0);
    result = 0;
    m->sync = &ev;
    m->result = &result;
    nedl_obj *o = &self->obj;
    if (nedl_queue_put(o->queue, m, -1))
        o->Wake();
    ev.Wait(-1);
    return result;
}
