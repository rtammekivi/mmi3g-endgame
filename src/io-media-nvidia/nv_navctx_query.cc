/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvHmsf {
    unsigned char h;
    unsigned char m;
    unsigned char s;
    unsigned char f;
    NvHmsf();
};

struct gi_obj {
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
    virtual void v10();
    virtual int f44();
};

struct gi_trk {
    unsigned char flags;
    char pad1[7];
    unsigned short count;
    char pad10[2];
};

struct gi_sub {
    int x0;
};

struct gi_ctx {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual gi_obj *obj();

    char pad4[20];
    int x24;
    char pad28[8];
    int x36;
    char pad40[40];
    gi_trk trk[99];
    char pad4f4[0x500 - 0x4f4];
    gi_sub s500;
    char pad504[0xb98 - 0x504];
    int xb98;
    char padb9c[0x2048 - 0xb9c];
    gi_sub s2048;
    char pad204c[0x8ccc - 0x204c];
    int x8ccc;
    char pad8cd0[0x8cf0 - 0x8cd0];
    gi_sub s8cf0;
    char pad8cf4[0x9968 - 0x8cf4];
    gi_sub s9968;
    char pad996c[0x1531c - 0x996c];
    int x1531c;

    int caps() { return gi_mode(obj()->f44()) == 1 ? 0 : x1531c; }

    static int gi_mode(int v) __asm__("FUN_08205d20");

    int base_caps() __asm__("FUN_082010c0");
    int trk_caps(int n) __asm__("FUN_08201100");
    bool active() __asm__("FUN_082011a0");
    bool s500_ok() __asm__("FUN_082011c0");
    bool s9968_ok() __asm__("FUN_08201200");
    bool s2048_ok() __asm__("FUN_08201240");
    bool trk_has(unsigned int n, unsigned int m) __asm__("FUN_08201280");
    bool s8cf0_ok(int a, int b) __asm__("FUN_082012e0");
    bool time_ok(int a) __asm__("FUN_08201320");
    int sel(int a) __asm__("FUN_08201360");

    unsigned int trk_len(unsigned int n) __asm__("FUN_082032c0");
    int time_get(int a, int *p, NvHmsf *t) __asm__("FUN_08201e60");
    char *cur() __asm__("FUN_08202be0");
};

int gi_s500_test(gi_sub *s) __asm__("FUN_08268b60");
int gi_s9968_test(gi_sub *s) __asm__("FUN_08270340");
int gi_s2048_test(gi_sub *s) __asm__("FUN_08267480");
int gi_s8cf0_test(gi_sub *s, int a, int b, int *p, int *q) __asm__("FUN_0826e660");
int gi_sel(char *p, int a) __asm__("FUN_08269980");

int gi_ctx::base_caps()
{
    return caps();
}

int gi_ctx::trk_caps(int n)
{
    if (n == 0)
        return caps();
    return caps() | (trk[n].flags & 3);
}

bool gi_ctx::active()
{
    return x24 != 0;
}

bool gi_ctx::s500_ok()
{
    if (x36 == 0)
        return false;
    if (gi_s500_test(&s500) == 0)
        return false;
    return true;
}

bool gi_ctx::s9968_ok()
{
    if (x8ccc == 0)
        return false;
    if (gi_s9968_test(&s9968) == 0)
        return false;
    return true;
}

bool gi_ctx::s2048_ok()
{
    if (xb98 == 0)
        return false;
    if (gi_s2048_test(&s2048) == 0)
        return false;
    return true;
}

bool gi_ctx::trk_has(unsigned int n, unsigned int m)
{
    if (n == 0 || n > trk[0].count)
        return false;
    unsigned int len = trk_len(n);
    if (m == 0 || m > len)
        return false;
    return true;
}

bool gi_ctx::s8cf0_ok(int a, int b)
{
    int q;
    int p;
    return gi_s8cf0_test(&s8cf0, a, b, &p, &q) >= 0;
}

bool gi_ctx::time_ok(int a)
{
    NvHmsf t;
    int p;
    return time_get(a, &p, &t) == 0;
}

int gi_ctx::sel(int a)
{
    return gi_sel(cur() + 72, a);
}

__asm__(".set _ZN6NvHmsfC1Ev, FUN_08112da0");
