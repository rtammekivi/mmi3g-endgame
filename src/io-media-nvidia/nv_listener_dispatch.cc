/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove */
struct ev_sink {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual int post(int x);
};

struct ev_target {
    virtual void f0();
    virtual void f1();
    virtual void on_event(ev_sink *v, long long t, int x, int y);
};

struct ev_a {
    long long t;
    int type;
    int arg;
    ev_sink **out;
    ev_target *target;
    int x;
    int y;
};

struct ev_b {
    long long t;
    int pad;
    int type;
    int arg;
    ev_sink **out;
    ev_target *target;
    int x;
    int y;
};

struct sink_ref {
    int pad[3];
    ev_sink *sink;
    void post(int x) { sink->post(x); }
};

struct dispatcher {
    char pad[64];
    sink_ref ref;
};

void dispatch_a(dispatcher *d, ev_a *e, ev_sink *v) __asm__("FUN_080b42a0");
void dispatch_b(dispatcher *d, ev_b *e, ev_sink *v) __asm__("FUN_080b4300");

void dispatch_a(dispatcher *d, ev_a *e, ev_sink *v)
{
    switch (e->type) {
    case 0:
        *e->out = v;
        d->ref.post(e->arg);
        break;
    case 1:
        e->target->on_event(v, e->t, e->x, e->y);
        break;
    }
}

void dispatch_b(dispatcher *d, ev_b *e, ev_sink *v)
{
    switch (e->type) {
    case 0:
        *e->out = v;
        d->ref.post(e->arg);
        break;
    case 1:
        e->target->on_event(v, e->t, e->x, e->y);
        break;
    }
}
