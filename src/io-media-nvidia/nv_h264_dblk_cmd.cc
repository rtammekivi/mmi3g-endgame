/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
extern int ge_no_tag __asm__("d_082b5314");

struct ge_item {
    int cmd;
    int tag;
    int *result;
    int b;
    int c;
    int a;
    int d[6];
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
void ge_deblock(ge_dblk *d, int a, int b, int c, int d0, int d1, int d2, int d3, int d4, int d5) __asm__("FUN_081e9140");

int ge_process(ge_dblk *d, ge_item *it) __asm__("FUN_081e8ee0");
int ge_process(ge_dblk *d, ge_item *it)
{
    if (it->cmd == 0) {
        ge_sub *s = &d->sub;
        if (!s->stop)
            ge_deblock(d, it->a, it->b, it->c, it->d[0], it->d[1], it->d[2], it->d[3], it->d[4], it->d[5]);
    }
    return 0;
}

void ge_decode(ge_dblk *d, int a, int b, int c, int d0, int d1, int d2, int d3, int d4, int d5) __asm__("FUN_081e8f40");
void ge_decode(ge_dblk *d, int a, int b, int c, int d0, int d1, int d2, int d3, int d4, int d5)
{
    ge_item it;

    it.cmd = 0;
    it.a = a;
    it.b = b;
    it.c = c;
    it.d[0] = d0;
    it.d[1] = d1;
    it.d[2] = d2;
    it.d[3] = d3;
    it.d[4] = d4;
    it.d[5] = d5;
    if (ge_q_put(d->q, &it, -1))
        d->vt->signal(d);
}

int ge_stop(ge_dblk *d) __asm__("FUN_081e8fc0");
int ge_stop(ge_dblk *d)
{
    ge_sub *s = &d->sub;

    s->stop = 1;
    return 0;
}
