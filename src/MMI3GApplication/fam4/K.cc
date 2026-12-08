/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct S { int a, b; };
int g0869c3bc(void *, const S &) __asm__("FUN_080834e8");
void h0869c3bc() __asm__("FUN_0869c9dc");
void f0869c3bc(int a, int b) __asm__("FUN_0869c3bc");
void f0869c3bc(int a, int b)
{
    S s;
    s.a = a;
    s.b = b;
    g0869c3bc((void *)h0869c3bc, s);
}

int g086a67f4(void *, const S &) __asm__("FUN_080834e8");
void h086a67f4() __asm__("FUN_086a681c");
void f086a67f4(int a, int b) __asm__("FUN_086a67f4");
void f086a67f4(int a, int b)
{
    S s;
    s.a = a;
    s.b = b;
    g086a67f4((void *)h086a67f4, s);
}

int g086aa648(void *, const S &) __asm__("FUN_080834e8");
void h086aa648() __asm__("FUN_086aac34");
void f086aa648(int a, int b) __asm__("FUN_086aa648");
void f086aa648(int a, int b)
{
    S s;
    s.a = a;
    s.b = b;
    g086aa648((void *)h086aa648, s);
}
