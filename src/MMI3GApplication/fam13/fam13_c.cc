/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct S { char b[16]; };
S get08711134(char *) __asm__("FUN_0809313c");
void *alloc08711134(int) __asm__("FUN_0807e738");
void ctor08711134(void *, const S *, int) __asm__("FUN_08717d88");
void dtor08711134(S *) __asm__("FUN_0806b194");
void *f08711134(char *a, int b) __asm__("FUN_08711134");
void *f08711134(char *a, int b)
{
    S t = get08711134(a);
    void *p = alloc08711134(1440);
    if (p)
        ctor08711134(p, &t, b);
    dtor08711134(&t);
    return p;
}

S get08719630(char *) __asm__("FUN_0809313c");
void *alloc08719630(int) __asm__("FUN_0807e738");
void ctor08719630(void *, const S *, int) __asm__("FUN_0871adc4");
void dtor08719630(S *) __asm__("FUN_0806b194");
void *f08719630(char *a, int b) __asm__("FUN_08719630");
void *f08719630(char *a, int b)
{
    S t = get08719630(a);
    void *p = alloc08719630(152);
    if (p)
        ctor08719630(p, &t, b);
    dtor08719630(&t);
    return p;
}

S get0872bb9c(char *) __asm__("FUN_0809313c");
void *alloc0872bb9c(int) __asm__("FUN_0807e738");
void ctor0872bb9c(void *, const S *, int) __asm__("FUN_0872e1a0");
void dtor0872bb9c(S *) __asm__("FUN_0806b194");
void *f0872bb9c(char *a, int b) __asm__("FUN_0872bb9c");
void *f0872bb9c(char *a, int b)
{
    S t = get0872bb9c(a);
    void *p = alloc0872bb9c(156);
    if (p)
        ctor0872bb9c(p, &t, b);
    dtor0872bb9c(&t);
    return p;
}

S get087319a4(char *) __asm__("FUN_0809313c");
void *alloc087319a4(int) __asm__("FUN_0807e738");
void ctor087319a4(void *, const S *, int) __asm__("FUN_08735b94");
void dtor087319a4(S *) __asm__("FUN_0806b194");
void *f087319a4(char *a, int b) __asm__("FUN_087319a4");
void *f087319a4(char *a, int b)
{
    S t = get087319a4(a);
    void *p = alloc087319a4(192);
    if (p)
        ctor087319a4(p, &t, b);
    dtor087319a4(&t);
    return p;
}
