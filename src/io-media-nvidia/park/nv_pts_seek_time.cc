/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __divdi3_i4=0x08045630 */
__asm__(".set __divdi3, FUN_08045630");

struct fq_sink {
    virtual int m0();
    virtual int m1();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int m5();
    virtual int m6();
    virtual int m7();
    virtual int m8();
    virtual int m9();
    virtual int m10();
    virtual int m11();
    virtual int m12();
    virtual int m13();
    virtual int m14();
    virtual int m15();
    virtual int m16();
    virtual int m17();
    virtual int m18();
    virtual int m19();
    virtual int event(int id, int type, int arg, long long t0, long long t1, int z);
    virtual int m21();
    virtual int m22();
    virtual int enable(int id, int on);
};

struct fq_ipc {
    virtual int m0();
    virtual int m1();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int m5();
    virtual int select(int a, int b);
};

struct fq_ent {
    short x0;
    unsigned char a;
    unsigned char b;
    unsigned long flags;
    char pad8[44 - 8];
    int arg;
};

struct fq_cur {
    int valid;
    int a;
    int b;
    int c;
    int d;
    int e;
    char pad18[44 - 24];
    int x2c;
};

struct fq_bc {
    int x0;
    int x4;
    fq_sink *sink;
    void *pool;
};

struct fq_obj {
    char pad0[0xbc];
    fq_bc bc;
    char padcc[0x4f8 - 0xcc];
    int x4f8;
    fq_cur cur;
    char pad52c[0x54c - 0x52c];
    int id;
    int seek_time(long long t);
};

fq_ent *fq_lock(void *pool, unsigned idx, int w) __asm__("FUN_081efc80");
void fq_unlock(void *pool) __asm__("FUN_081f0020");
fq_ipc *fq_ipc_get(void) __asm__("FUN_08096760");
int fq_done(fq_obj *o) __asm__("FUN_080e1b80");

int fq_get(fq_obj *o, unsigned ms, int x, unsigned *pa, unsigned *pb) __asm__("FUN_081945a0");
int fq_update(fq_obj *o) __asm__("FUN_08194840");

int fq_obj::seek_time(long long t)
{
    fq_ent *p = fq_lock(bc.pool, t / 90, 1);
    cur.x2c = 0;
    if (p)
        fq_unlock(bc.pool);
    return fq_done(this);
}
extern "C" int FUN_081947c0(void)
    __attribute__((alias("_ZN6fq_obj9seek_timeEx")));
