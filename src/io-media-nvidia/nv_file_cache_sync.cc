/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__(".set _ZN13hc_sync_eventC1Ebb, FUN_081658c0");
__asm__(".set _ZN13hc_sync_eventD1Ev, FUN_081659a0");
__asm__(".set _ZN13hc_sync_event4waitEi, FUN_08165a00");

struct hc_sync_event {
    void *threading;
    unsigned handle_;
    hc_sync_event(bool manual, bool set);
    ~hc_sync_event();
    bool wait(int ms);
};

struct hc_Msg {
    int cmd;
    void *arg;
};

struct hc_Queue {
    int d[12];
};

int hc_queue_put(hc_Queue *q, hc_Msg *v, int timeout) __asm__("FUN_0824b040");

struct hc_Cache {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    char pad[60];
    hc_Queue q;
};

int hc_cache_sync(hc_Cache *c) __asm__("FUN_0824ab20");
int hc_cache_sync(hc_Cache *c)
{
    hc_sync_event ev(false, false);
    hc_Msg m;
    m.cmd = 0;
    m.arg = &ev;
    if (hc_queue_put(&c->q, &m, -1))
        c->v4();
    ev.wait(-1);
    return 0;
}
