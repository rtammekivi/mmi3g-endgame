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

struct gi_ctx {
    virtual void v0();
    virtual void v1();
    virtual gi_obj *obj();

    char pad4[0x1574c - 4];
    int attr;

    int set_attr(int a) __asm__("FUN_08200ba0");
    int set_attr2(int a) __asm__("FUN_08200c40");
    int stream() __asm__("FUN_08202de0");
    int check(int *p) __asm__("FUN_08200d00");
    int apply(int *p) __asm__("FUN_08200f80");
};

int gi_map(int v) __asm__("FUN_08205e00");
int gi_attr_set(int a, int b, int c, int d, int *e) __asm__("FUN_08207440");

int gi_ctx::set_attr(int a)
{
    int r = gi_attr_set(obj()->f32(), gi_map(obj()->f40()), stream(), a, &attr);
    if (r)
        return r;
    return 0;
}

int gi_ctx::set_attr2(int a)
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
