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

int fq_r0a(void);
int fq_r0b(void);
void fq_seek(fq_obj *o, unsigned idx, unsigned end) __asm__("FUN_08194320");
void fq_seek2(fq_obj *o, unsigned idx, unsigned end) __asm__("FUN_081944e0");
int fq_play(fq_obj *o, unsigned ms) __asm__("FUN_08194620");
int fq_stop(fq_obj *o) __asm__("FUN_08194780");
int fq_seek_time(fq_obj *o, long long t) __asm__("FUN_081947c0");

int fq_cb_r0a(fq_obj *o) __asm__("FUN_081941e0");
int fq_cb_r0a(fq_obj *o)
{
    return fq_r0a();
}

int fq_cb_r0b(fq_obj *o) __asm__("FUN_08194200");
int fq_cb_r0b(fq_obj *o)
{
    return fq_r0b();
}

void fq_cb_seek(fq_obj *o, unsigned idx, unsigned end) __asm__("FUN_08194220");
void fq_cb_seek(fq_obj *o, unsigned idx, unsigned end)
{
    fq_seek(o, idx, end);
}

void fq_cb_seek2(fq_obj *o, unsigned idx, unsigned end) __asm__("FUN_08194240");
void fq_cb_seek2(fq_obj *o, unsigned idx, unsigned end)
{
    fq_seek2(o, idx, end);
}

int fq_cb_play(fq_obj *o, unsigned ms) __asm__("FUN_08194260");
int fq_cb_play(fq_obj *o, unsigned ms)
{
    return fq_play(o, ms);
}

int fq_cb_stop(fq_obj *o) __asm__("FUN_08194280");
int fq_cb_stop(fq_obj *o)
{
    return fq_stop(o);
}

int fq_cb_seek_time(fq_obj *o, long long t) __asm__("FUN_081942a0");
int fq_cb_seek_time(fq_obj *o, long long t)
{
    return fq_seek_time(o, t);
}
