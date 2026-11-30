/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fq_lock_t {
    int d[2];
    fq_lock_t(void *m);
    ~fq_lock_t();
};
__asm__(".set _ZN9fq_lock_tC1EPv, FUN_08165640");
__asm__(".set _ZN9fq_lock_tD1Ev, FUN_08165740");

struct fq_info {
    int v[7];
};

struct fq_cur {
    int valid;
    int a;
    int b;
    int c;
    int d;
    int e;
};

struct fq_obj {
    char pad0[0xc8];
    void *pool;
    char padcc[0x4fc - 0xcc];
    fq_cur cur;
    char mutex[8];
    int sel;
    int sel_c;
    int info_set;
    int x528;
    int pending;
    fq_info info;
};

int fq_pool_flush(void *pool, int a, int b, int c) __asm__("FUN_081efaa0");
void fq_pool_info(void *pool, fq_info *i) __asm__("FUN_081ef8e0");
int fq_update(fq_obj *o) __asm__("FUN_08194840");

int fq_poll(fq_obj *o) __asm__("FUN_081940a0");
int fq_poll(fq_obj *o)
{
    int got_sel = 0;
    int r = 0;
    int got_info = 0;
    int c = o->cur.c;
    fq_info info;

    if (o->pending) {
        if (fq_pool_flush(o->pool, 0, 0, 0) != 2)
            o->pending = 0;
        r = 1;
    }
    {
        fq_lock_t l(o->mutex);
        if (o->sel) {
            c = o->sel_c;
            o->sel = 0;
            got_sel = 1;
        }
        if (o->info_set) {
            info = o->info;
            o->info_set = 0;
            got_info = 1;
        }
    }
    if (got_sel) {
        o->cur.c = c;
        if (o->cur.valid)
            fq_update(o);
        r = 1;
    }
    if (got_info) {
        fq_pool_info(o->pool, &info);
        r = 1;
    }
    return r;
}
