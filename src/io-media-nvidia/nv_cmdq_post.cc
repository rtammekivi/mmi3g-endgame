/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: strlen=0x08045d20 strcpy=0x08044fb8 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern "C" unsigned strlen(const char *s);
extern "C" char *strcpy(char *d, const char *s);

struct fsq_threading {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual int signal(unsigned ev);
};

struct fsq_cb {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void error(int er);
};

struct fsq_msg {
    int type;
    char name[256];
    int a;
    int b;
    int *res;
    unsigned ev;
    fsq_msg();
    fsq_msg(int t);
};

struct fsq_queue {
    char pad[4];
};

struct fsq_ctl {
    int x0;
    fsq_cb *cb;
    int x8;
    int state;
};

struct fsq_obj {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void wake();
    char pad[60];
    fsq_ctl ctl;
    char pad2[0x15c - 80];
    fsq_queue queue;
    int step() __asm__("FUN_081a0b60");
    void fail(int r);
};

struct fsq_event {
    void *threading;
    unsigned handle_;
    fsq_event(bool manual, bool set);
    ~fsq_event();
    unsigned handle();
    bool wait(int ms);
};

__asm__(".set _ZN9fsq_eventC1Ebb, FUN_081658c0");
__asm__(".set _ZN9fsq_eventD1Ev, FUN_081659a0");
__asm__(".set _ZN9fsq_event6handleEv, FUN_08165b40");
__asm__(".set _ZN9fsq_event4waitEi, FUN_08165a00");

extern unsigned fsq_no_event __asm__("d_082b5314");

fsq_threading *fsq_threading_get(void) __asm__("FUN_08162ee0");
int fsq_queue_put(fsq_queue *q, fsq_msg *m, int timeout) __asm__("FUN_081a2700");
int fsq_queue_get(fsq_queue *q, fsq_msg *m, int timeout) __asm__("FUN_081a25a0");
int fsq_stop(fsq_obj *o) __asm__("FUN_081a12e0");
int fsq_run2(fsq_obj *o) __asm__("FUN_081a1880");
int fsq_run4(fsq_obj *o) __asm__("FUN_081a1980");
int fsq_run3(fsq_obj *o) __asm__("FUN_081a1f80");
int fsq_dispatch(fsq_obj *o, fsq_msg *m) __asm__("FUN_081a0ec0");
int fsq_do_start(fsq_obj *o, int x) __asm__("FUN_081a0fe0");
int fsq_do_1(fsq_obj *o) __asm__("FUN_081a11a0");
int fsq_do_open(fsq_obj *o, const char *name, int a, int b) __asm__("FUN_081a1440");
int fsq_do_rename(fsq_obj *o, const char *name) __asm__("FUN_081a1820");
int fsq_do_close(fsq_obj *o) __asm__("FUN_081a1840");

int fsq_post(fsq_obj *o, fsq_msg *m) __asm__("FUN_081a0d40");
int fsq_send(fsq_obj *o, fsq_msg *m) __asm__("FUN_081a0d80");

int fsq_open(fsq_obj *o, const char *name, int a, int b) __asm__("FUN_081a0a00");
int fsq_config(fsq_obj *o, const char *name, int a) __asm__("FUN_081a09e0");
int fsq_config(fsq_obj *o, const char *name, int a)
{
    return fsq_open(o, name, a, -1);
}

int fsq_open(fsq_obj *o, const char *name, int a, int b)
{
    if (__builtin_expect(strlen(name) > 0xfe, 0))
        return 0x8000000a;
    fsq_msg m(3);
    strcpy(m.name, name);
    m.a = a;
    m.b = b;
    return fsq_send(o, &m);
}

int fsq_rename(fsq_obj *o, const char *name) __asm__("FUN_081a0a80");
int fsq_rename(fsq_obj *o, const char *name)
{
    if (__builtin_expect(strlen(name) > 0xfe, 0))
        return 0x8000000a;
    fsq_msg m(4);
    strcpy(m.name, name);
    return fsq_post(o, &m);
}

int fsq_close(fsq_obj *o) __asm__("FUN_081a0b00");
int fsq_close(fsq_obj *o)
{
    fsq_msg m(5);
    return fsq_send(o, &m);
}

int fsq_wake(fsq_obj *o) __asm__("FUN_081a0b40");
int fsq_wake(fsq_obj *o)
{
    o->wake();
    return 0;
}

inline void fsq_obj::fail(int r)
{
    fsq_stop(this);
    ctl.cb->error(r);
}

int fsq_obj::step()
{
    fsq_msg m;
    if (fsq_queue_get(&queue, &m, 0)) {
        int r = fsq_dispatch(this, &m);
        if (m.res)
            *m.res = r;
        if (m.ev)
            fsq_threading_get()->signal(m.ev);
        return 1;
    }
    int r;
    switch (ctl.state) {
    case 2:
        r = fsq_run2(this);
        if (r < 0)
            fail(r);
        return 1;
    case 4:
        r = fsq_run4(this);
        if (r < 0) {
            fail(r);
            return 0;
        }
        if (ctl.state == 4)
            break;
        return 1;
    case 3:
        r = fsq_run3(this);
        if (r < 0) {
            fail(r);
            return 0;
        }
        if (ctl.state == 3)
            break;
        return 1;
    }
    return 0;
}

fsq_msg::fsq_msg()
{
    type = 6;
    ev = fsq_no_event;
}
extern "C" void FUN_081a0ce0(void) __attribute__((alias("_ZN7fsq_msgC1Ev")));

fsq_msg::fsq_msg(int t)
{
    type = t;
    ev = fsq_no_event;
}
extern "C" void FUN_081a0d20(void) __attribute__((alias("_ZN7fsq_msgC1Ei")));

int fsq_post(fsq_obj *o, fsq_msg *m)
{
    m->res = 0;
    m->ev = 0;
    fsq_queue_put(&o->queue, m, -1);
    o->wake();
    return 2;
}

int fsq_send(fsq_obj *o, fsq_msg *m)
{
    int res = 0x8000000b;
    fsq_event ev(false, false);
    m->res = &res;
    m->ev = ev.handle();
    fsq_queue_put(&o->queue, m, -1);
    o->wake();
    ev.wait(-1);
    return res;
}

int fsq_dispatch(fsq_obj *o, fsq_msg *m)
{
    switch (m->type) {
    case 0:
        return fsq_do_start(o, *(int *)m->name);
    case 1:
        return fsq_do_1(o);
    case 2:
        return fsq_stop(o);
    case 3:
        return fsq_do_open(o, m->name, m->a, m->b);
    case 4:
        return fsq_do_rename(o, m->name);
    case 5:
        return fsq_do_close(o);
    }
    return 0x80000045;
}
