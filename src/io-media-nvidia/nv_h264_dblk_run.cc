/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
extern const int ge_no_tag __asm__("d_082b5314");

struct ge_item {
    int cmd;
    int tag;
    int *result;
    int a[9];
    ge_item() : tag(ge_no_tag) {}
};

struct ge_queue;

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

struct ge_notify;
struct ge_notify_vt {
    void *v[7];
    int (*done)(ge_notify *, int);
};
struct ge_notify {
    ge_notify_vt *vt;
};

int ge_q_get(void *q, ge_item *it, int timeout) __asm__("FUN_081e9a80");
int ge_q_put(void *q, ge_item *it, int timeout) __asm__("FUN_081e9ba0");
int ge_process(ge_dblk *d, ge_item *it) __asm__("FUN_081e8ee0");
ge_notify *ge_notifier() __asm__("FUN_08162ee0");

int ge_run(ge_dblk *d) __asm__("FUN_081e8ce0");
int ge_run(ge_dblk *d)
{
    ge_item it;
    int none = it.tag;

    if (!ge_q_get(d->q, &it, 0))
        return 0;
    int r = ge_process(d, &it);
    if (it.tag != none) {
        *it.result = r;
        ge_notify *n = ge_notifier();
        n->vt->done(n, it.tag);
    }
    return 1;
}

int ge_post(ge_dblk *d, ge_item *it) __asm__("FUN_081e8d60");
int ge_post(ge_dblk *d, ge_item *it)
{
    if (!ge_q_put(d->q, it, -1))
        return 0x8000000a;
    d->vt->signal(d);
    return 2;
}
