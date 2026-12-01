/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct cc_lock {
    int d[2];
    cc_lock(void *m);
    ~cc_lock();
};
__asm__(".set _ZN7cc_lockC1EPv, FUN_08165640");
__asm__(".set _ZN7cc_lockD1Ev, FUN_08165740");

struct cc_msg;
struct cc_msg {
    int type;
    int x4;
    int x8;
    int x12;
    int a;
    int b;
    char pad24[76 - 24];
    int x76;
    int x80;
};

struct cc_queue {
    char pad[0x3c];
    int active;
    int get(struct cc_msg *m) __asm__("FUN_080a3120");
    int drop() __asm__("FUN_080a2080");
};

typedef void (*cc_cb)(void *ctx, int a, int b);

struct cc_cap {
    char pad0[0x4bc];
    cc_queue queue;
    char pad4fc[0x508 - 0x4fc];
    char mutex[0x514 - 0x508];
    void *cb_ctx;
    char pad518[0x520 - 0x518];
    cc_cb cb;
    int loop();
};
__asm__(".global FUN_0809d280\n.set FUN_0809d280, _ZN6cc_cap4loopEv");

int cc_cap::loop()
{
    cc_msg m;
    m.x76 = 0;
    m.x80 = 0;
    m.type = 0;
    while (queue.get(&m)) {
        cc_lock l(mutex);
        if (cb_ctx && cb)
            cb(cb_ctx, m.a, m.b);
        queue.drop();
    }
    queue.active = 0;
    return 0;
}
