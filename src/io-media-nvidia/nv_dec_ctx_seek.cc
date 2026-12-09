/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gi_obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual int f32();
    virtual void v9();
    virtual int f40();
};

struct gi_cells {
    bool empty() __asm__("FUN_0826dac0");
    int at(int n) __asm__("FUN_0826db80");
    bool has(int n) __asm__("FUN_0826dc60");
    int off(int n) __asm__("FUN_0826dc80");
};

struct gi_ctx {
    virtual void v0();
    virtual void v1();
    virtual gi_obj *obj();

    char pad4[0x8760 - 4];
    gi_cells cells;
    char pad8761[0x1574c - 0x8761];
    int attr;

    int stream() __asm__("FUN_08202de0");
    int check(int *p) __asm__("FUN_08200d00");
    int apply(int *p) __asm__("FUN_08200f80");
    int cell(int *a, int *out) __asm__("FUN_08203600");

    int set_attr2(int a);
    int seek_7c0(int a, int c) __asm__("FUN_082037c0");
};

int gi_map(int v) __asm__("FUN_08205e00");
int gi_attr_set(int a, int b, int c, int d, int *e) __asm__("FUN_08207440");

inline int gi_ctx::set_attr2(int a)
{
    int r = gi_attr_set(obj()->f32(), gi_map(obj()->f40()), stream(), a, &attr);
    if (r)
        return r;
    r = check(&attr);
    if (r)
        return r;
    r = apply(&attr);
    if (r)
        return r;
    return 0;
}

int gi_ctx::seek_7c0(int a, int c)
{
    int n;
    int r = set_attr2(a);
    if (r)
        return r;
    if (__builtin_expect(cell(&c, &n) != 0, 0)) {
        register int k __asm__("r1") = 0x8760;
        gi_cells *cp = (gi_cells *)((char *)this + k);
        if (cp->has(n))
            return a - cp->off(n);
    }
    register int k __asm__("r1") = 0x8760;
    gi_cells *cp = (gi_cells *)((char *)this + k);
    if (cp->empty())
        return a;
    int t = cp->at(41);
    if (!t)
        return a;
    return a + t;
}
