/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct au_cmd {
    int type;
    int u[5];
    unsigned ev;
    int *res;
};

struct au_queue {
    char pad[4];
};

struct au_event {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void wake();
};

struct au_base0 {
    virtual void b0();
    int x4;
    int x8;
};

struct au_clock : au_base0, au_event {
    char pad[84];
    au_queue queue;
    int send(au_cmd *c);
};

struct au_sync_event {
    void *threading;
    unsigned handle_;
    au_sync_event(bool manual, bool set);
    ~au_sync_event();
    unsigned handle();
    bool wait(int ms);
};

__asm__(".set _ZN13au_sync_eventC1Ebb, FUN_081658c0");
__asm__(".set _ZN13au_sync_eventD1Ev, FUN_081659a0");
__asm__(".set _ZN13au_sync_event6handleEv, FUN_08165b40");
__asm__(".set _ZN13au_sync_event4waitEi, FUN_08165a00");

int au_queue_put(au_queue *q, au_cmd *c, int timeout) __asm__("FUN_080b5060");

int au_clock::send(au_cmd *c)
{
    int res = 0x8000000b;
    c->res = &res;
    au_sync_event ev(false, false);
    c->ev = ev.handle();
    au_queue_put(&queue, c, -1);
    wake();
    ev.wait(-1);
    return res;
}

extern "C" void FUN_080b3220(void) __attribute__((alias("_ZN8au_clock4sendEP6au_cmd")));
