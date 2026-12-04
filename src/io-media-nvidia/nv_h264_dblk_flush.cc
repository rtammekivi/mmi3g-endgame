/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__(".set _ZN13ge_sync_eventC1Ebb, FUN_081658c0");
__asm__(".set _ZN13ge_sync_eventD1Ev, FUN_081659a0");
__asm__(".set _ZN13ge_sync_event6handleEv, FUN_08165b40");
__asm__(".set _ZN13ge_sync_event4waitEi, FUN_08165a00");

struct ge_sync_event {
    void *threading;
    unsigned handle_;
    ge_sync_event(bool manual, bool set);
    ~ge_sync_event();
    unsigned handle();
    bool wait(int ms);
};

extern int ge_no_tag __asm__("d_082b5314");

struct ge_item {
    long cmd;
    unsigned long tag;
    int *result;
    int d[9];
    ge_item() : tag(ge_no_tag) {}
};

struct ge_sub {
    int x0;
    int x4;
    int x8;
    int stop;
};

struct ge_dblk;

struct ge_vt {
    void *v[4];
    void (*signal)(ge_dblk *);
};

struct ge_dblk {
    ge_vt *vt;
    char pad4[64 - 4];
    ge_sub sub;
    char pad80[116 - 80];
    char q[48];
};

int ge_q_put(void *q, ge_item *it, int timeout) __asm__("FUN_081e9ba0");

inline int ge_send(ge_dblk *d, ge_item *it)
{
    int ret = 0x8000000a;
    ge_sync_event ev(false, false);
    it->tag = ev.handle();
    it->result = &ret;
    ge_q_put(d->q, it, -1);
    d->vt->signal(d);
    ev.wait(-1);
    return ret;
}

int ge_flush(ge_dblk *d) __asm__("FUN_081e8fe0");
int ge_flush(ge_dblk *const d)
{
    ge_item it;
    it.cmd = 1;
    int r = ge_send(d, &it);
    d->sub.stop = 0;
    return r;
}
