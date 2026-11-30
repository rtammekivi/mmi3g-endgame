/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -lsda=_ZN5CGprmC2EP8sr_title=d_0837f3cc,_ZN5CGprmC1EP8sr_title=d_0837f3d6 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct sr_lock {
    int d[2];
    sr_lock(void *m);
    ~sr_lock();
};
__asm__(".set _ZN7sr_lockC1EPv, FUN_08165640");
__asm__(".set _ZN7sr_lockD1Ev, FUN_08165740");
__asm__(".set _ZTV8sr_owner, 0x082bb72c - 8");
__asm__(".set _ZTV5CGprm, 0x082bb674 - 8");

struct sr_mutex {
    int d[2];
    sr_mutex();
    ~sr_mutex();
};
__asm__(".set _ZN8sr_mutexC1Ev, FUN_08165320");
__asm__(".set _ZN8sr_mutexD1Ev, FUN_08165400");

struct sr_timer {
    char d[48];
    sr_timer(void (*cb)(void *), void *ctx);
    ~sr_timer();
    void start(int ms);
    void pause(bool b);
    void stop();
};
__asm__(".set _ZN8sr_timerC1EPFvPvES0_, FUN_08165f20");
__asm__(".set _ZN8sr_timerD1Ev, FUN_081661c0");
__asm__(".set _ZN8sr_timer5startEi, FUN_08166680");
__asm__(".set _ZN8sr_timer5pauseEb, FUN_081667c0");
__asm__(".set _ZN8sr_timer4stopEv, FUN_08166900");

struct sr_title {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int *get();
};

struct sr_owner {
    sr_title *const owner;
    sr_owner(sr_title *o) : owner(o) {}
    virtual ~sr_owner() {}
    virtual sr_title *title();
    virtual void o3();
};

struct gp_reg {
    unsigned short val;
    int mode;
};

struct CGprm : sr_owner {
    gp_reg reg[16];
    sr_timer timer;
    sr_mutex mtx;

    CGprm(sr_title *o);
    int reset() __asm__("FUN_08266f80");
    unsigned short get(int i) __asm__("FUN_08266fe0");
    void set(int i, unsigned short v) __asm__("FUN_08267000");
    int mode(int i) __asm__("FUN_08267060");
    void set(int i, int m, unsigned short v) __asm__("FUN_08267080");
    void timer_stop() __asm__("FUN_082670e0");
    void timer_start() __asm__("FUN_08267100");
    void timer_pause(bool b) __asm__("FUN_08267120");
    int tick() __asm__("FUN_08267180");
};

CGprm *gp_of(int *t) __asm__("FUN_08205b20");

static void gp_timer_cb(void *p);

CGprm::CGprm(sr_title *o) : sr_owner(o), timer(gp_timer_cb, o)
{
    reset();
}

int CGprm::reset()
{
    sr_lock l(&mtx);
    for (unsigned i = 0; i < 16; i++) {
        reg[i].val = 0;
        reg[i].mode = 0;
    }
    return 0;
}

unsigned short CGprm::get(int i)
{
    return reg[i].val;
}

void CGprm::set(int i, unsigned short v)
{
    sr_lock l(&mtx);
    reg[i].val = v;
}

int CGprm::mode(int i)
{
    return reg[i].mode;
}

void CGprm::set(int i, int m, unsigned short v)
{
    sr_lock l(&mtx);
    reg[i].mode = m;
    reg[i].val = v;
}

void CGprm::timer_stop()
{
    timer.stop();
}

void CGprm::timer_start()
{
    timer.start(1000);
}

void CGprm::timer_pause(bool b)
{
    timer.pause(b);
}

static void gp_timer_cb(void *p)
{
    gp_of(((sr_title *)p)->get())->tick();
}

int CGprm::tick()
{
    sr_lock l(&mtx);
    for (unsigned i = 0; i < 16; i++) {
        if (reg[i].mode == 1)
            reg[i].val++;
    }
    return 1;
}
