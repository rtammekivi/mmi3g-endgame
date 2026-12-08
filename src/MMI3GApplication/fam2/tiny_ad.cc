/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct T {
    int a, b, c;
};
void init085974b0(T *) __asm__("FUN_08597438");
T f085974b0(int, int a) __asm__("FUN_085974b0");
T f085974b0(int, int a)
{
    T t;
    init085974b0(&t);
    t.b = 4;
    t.c = a;
    return t;
}

void init08597760(T *) __asm__("FUN_08597438");
T f08597760(int, int a) __asm__("FUN_08597760");
T f08597760(int, int a)
{
    T t;
    init08597760(&t);
    t.b = 1;
    t.c = a;
    return t;
}

void init0859778c(T *) __asm__("FUN_08597438");
T f0859778c(int, int a) __asm__("FUN_0859778c");
T f0859778c(int, int a)
{
    T t;
    init0859778c(&t);
    t.b = 2;
    t.c = a;
    return t;
}
