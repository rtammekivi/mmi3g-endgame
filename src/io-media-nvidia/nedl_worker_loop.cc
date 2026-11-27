/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nedl_wcmd {
    int type;
    int arg;
    int v[5];
    void *done;
    int x32;
    float f;
};

struct nedl_clock;
struct nedl_clock_vt {
    void *x[4];
    int (*set)(struct nedl_clock *c, int id, int z);
};
struct nedl_clock {
    struct nedl_clock_vt *vt;
};

struct nedl_sched {
    char pad[0x18];
    struct nedl_clock *clk;
    int clk_id;
};

struct nedl_wq {
    char pad[0x3c];
    int poll;
};

struct nedl_worker;
typedef int (nedl_worker::*nedl_wh)(nedl_wcmd *c);

struct nedl_worker {
    char pad0[0x40];
    nedl_wq queue;
    char pad80[0x14];
    nedl_wh handlers[4];
    float rate;
    char padb8[0x44];
    struct nedl_sched sched;
};

int nedl_queue_wait(void *q, struct nedl_wcmd *c, unsigned int timeout) __asm__("FUN_080a2360");
void nedl_done_post(void *d) __asm__("FUN_08165a80");
int nedl_worker_idle(struct nedl_worker *self) __asm__("FUN_0809fba0");

int nedl_worker_loop(struct nedl_worker *self) __asm__("FUN_0809f660");

int nedl_worker_loop(struct nedl_worker *self)
{
    struct nedl_wcmd c;
    int r = 0;
    c.type = 2;
    c.done = 0;
    c.x32 = 0;
    c.arg = 0;
    do {
        unsigned int t0 = 1000.0 / ((double)self->rate * 1.5);
        unsigned int t = t0;
        if (self->queue.poll == 0)
            t = -1;
        nedl_sched *s = &self->sched;
        if (s->clk && s->clk_id != -1)
            s->clk->vt->set(s->clk, s->clk_id, 0);
        if (nedl_queue_wait(&self->queue, &c, t)) {
            r = (self->*self->handlers[c.type])(&c);
            if (c.done)
                nedl_done_post(c.done);
        }
        if (self->queue.poll)
            nedl_worker_idle(self);
    } while (!r);
    return 0;
}
