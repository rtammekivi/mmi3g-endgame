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

extern "C" {
extern int aa_vstock;
extern int aa_vsrc1;
extern unsigned aa_cap_late;
void aa_switches(void);
void aa_lat_cap(void *worker);
int clock_gettime(int id, void *ts);
}

struct nedl_ts {
    long sec;
    long nsec;
};

static inline int nedl_ms(const nedl_ts *a, const nedl_ts *b)
{
    return (b->sec - a->sec) * 1000 + (b->nsec - a->nsec) / 1000000;
}

static inline unsigned nedl_handed(struct nedl_worker *self)
{
    return *(unsigned *)((char *)self + 0x124) + *(unsigned *)((char *)self + 0xf0);
}

int nedl_worker_loop(struct nedl_worker *self)
{
    struct nedl_wcmd c;
    int r = 0;
    c.type = 2;
    c.done = 0;
    c.x32 = 0;
    c.arg = 0;
    int miss = 4;
    unsigned turns = 0;
    do {
        unsigned int t0 = 1000.0 / ((double)self->rate * 1.5);
        char *cap = *(char **)((char *)self + 0x70);
        int src1 = cap && *(char **)(cap + 0x494) == cap + 0x444;
        int aa = !aa_vstock && src1;
        aa_vsrc1 = src1;
        if (src1 && !(turns++ & 63))
            aa_switches();
        if (aa && miss <= 3)
            t0 = 1;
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
        if (self->queue.poll && aa) {
            nedl_ts a, b;
            unsigned n = nedl_handed(self);
            clock_gettime(2, &a);
            nedl_worker_idle(self);
            clock_gettime(2, &b);
            if (nedl_handed(self) != n) {
                aa_cap_late += nedl_ms(&a, &b) < 2;
                aa_lat_cap(self);
                miss = 0;
            } else if (miss <= 3) {
                miss++;
            }
        } else if (self->queue.poll) {
            unsigned n = nedl_handed(self);
            nedl_worker_idle(self);
            if (src1 && nedl_handed(self) != n)
                aa_lat_cap(self);
        }
    } while (!r);
    return 0;
}
