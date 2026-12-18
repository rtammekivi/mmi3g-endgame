/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct S { char b[16]; };
S get08465b80(char *) __asm__("FUN_0809313c");
void *alloc08465b80(int) __asm__("FUN_0807e738");
void ctor08465b80(void *, const S *, int) __asm__("FUN_08467418");
void dtor08465b80(S *) __asm__("FUN_0806b194");
void *f08465b80(char *a, int b) __asm__("FUN_08465b80");
void *f08465b80(char *a, int b)
{
    S t = get08465b80(a);
    void *p = alloc08465b80(164);
    if (p)
        ctor08465b80(p, &t, b);
    dtor08465b80(&t);
    return p;
}

S get08478014(char *) __asm__("FUN_0809313c");
void *alloc08478014(int) __asm__("FUN_0807e738");
void ctor08478014(void *, const S *, int) __asm__("FUN_0847a4d8");
void dtor08478014(S *) __asm__("FUN_0806b194");
void *f08478014(char *a, int b) __asm__("FUN_08478014");
void *f08478014(char *a, int b)
{
    S t = get08478014(a);
    void *p = alloc08478014(152);
    if (p)
        ctor08478014(p, &t, b);
    dtor08478014(&t);
    return p;
}

S get084c8880(char *) __asm__("FUN_0809313c");
void *alloc084c8880(int) __asm__("FUN_0807e738");
void ctor084c8880(void *, const S *, int) __asm__("FUN_084ca90c");
void dtor084c8880(S *) __asm__("FUN_0806b194");
void *f084c8880(char *a, int b) __asm__("FUN_084c8880");
void *f084c8880(char *a, int b)
{
    S t = get084c8880(a);
    void *p = alloc084c8880(156);
    if (p)
        ctor084c8880(p, &t, b);
    dtor084c8880(&t);
    return p;
}

S get084d79dc(char *) __asm__("FUN_0809313c");
void *alloc084d79dc(int) __asm__("FUN_0807e738");
void ctor084d79dc(void *, const S *, int) __asm__("FUN_084daad0");
void dtor084d79dc(S *) __asm__("FUN_0806b194");
void *f084d79dc(char *a, int b) __asm__("FUN_084d79dc");
void *f084d79dc(char *a, int b)
{
    S t = get084d79dc(a);
    void *p = alloc084d79dc(164);
    if (p)
        ctor084d79dc(p, &t, b);
    dtor084d79dc(&t);
    return p;
}

S get085f54d0(char *) __asm__("FUN_0809313c");
void *alloc085f54d0(int) __asm__("FUN_0807e738");
void ctor085f54d0(void *, const S *, int) __asm__("FUN_085f6a0c");
void dtor085f54d0(S *) __asm__("FUN_0806b194");
void *f085f54d0(char *a, int b) __asm__("FUN_085f54d0");
void *f085f54d0(char *a, int b)
{
    S t = get085f54d0(a);
    void *p = alloc085f54d0(132);
    if (p)
        ctor085f54d0(p, &t, b);
    dtor085f54d0(&t);
    return p;
}
