/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct S { char b[16]; };
S get08524938(char *) __asm__("FUN_0809313c");
void *alloc08524938(int) __asm__("FUN_0807e738");
void ctor08524938(void *, const S *, int) __asm__("FUN_08525440");
void dtor08524938(S *) __asm__("FUN_0806b194");
void *f08524938(char *a, int b) __asm__("FUN_08524938");
void *f08524938(char *a, int b)
{
    S t = get08524938(a);
    void *p = alloc08524938(60);
    if (p)
        ctor08524938(p, &t, b);
    dtor08524938(&t);
    return p;
}

S get08527868(char *) __asm__("FUN_0809313c");
void *alloc08527868(int) __asm__("FUN_0807e738");
void ctor08527868(void *, const S *, int) __asm__("FUN_08528618");
void dtor08527868(S *) __asm__("FUN_0806b194");
void *f08527868(char *a, int b) __asm__("FUN_08527868");
void *f08527868(char *a, int b)
{
    S t = get08527868(a);
    void *p = alloc08527868(88);
    if (p)
        ctor08527868(p, &t, b);
    dtor08527868(&t);
    return p;
}

S get08529638(char *) __asm__("FUN_0809313c");
void *alloc08529638(int) __asm__("FUN_0807e738");
void ctor08529638(void *, const S *, int) __asm__("FUN_0852a5c0");
void dtor08529638(S *) __asm__("FUN_0806b194");
void *f08529638(char *a, int b) __asm__("FUN_08529638");
void *f08529638(char *a, int b)
{
    S t = get08529638(a);
    void *p = alloc08529638(100);
    if (p)
        ctor08529638(p, &t, b);
    dtor08529638(&t);
    return p;
}

S get0852ac7c(char *) __asm__("FUN_0809313c");
void *alloc0852ac7c(int) __asm__("FUN_0807e738");
void ctor0852ac7c(void *, const S *, int) __asm__("FUN_0852b9b4");
void dtor0852ac7c(S *) __asm__("FUN_0806b194");
void *f0852ac7c(char *a, int b) __asm__("FUN_0852ac7c");
void *f0852ac7c(char *a, int b)
{
    S t = get0852ac7c(a);
    void *p = alloc0852ac7c(60);
    if (p)
        ctor0852ac7c(p, &t, b);
    dtor0852ac7c(&t);
    return p;
}

S get085420f4(char *) __asm__("FUN_0809313c");
void *alloc085420f4(int) __asm__("FUN_0807e738");
void ctor085420f4(void *, const S *, int) __asm__("FUN_0853f670");
void dtor085420f4(S *) __asm__("FUN_0806b194");
void *f085420f4(char *a, int b) __asm__("FUN_085420f4");
void *f085420f4(char *a, int b)
{
    S t = get085420f4(a);
    void *p = alloc085420f4(88);
    if (p)
        ctor085420f4(p, &t, b);
    dtor085420f4(&t);
    return p;
}

S get085f3628(char *) __asm__("FUN_0809313c");
void *alloc085f3628(int) __asm__("FUN_0807e738");
void ctor085f3628(void *, const S *, int) __asm__("FUN_085f42a8");
void dtor085f3628(S *) __asm__("FUN_0806b194");
void *f085f3628(char *a, int b) __asm__("FUN_085f3628");
void *f085f3628(char *a, int b)
{
    S t = get085f3628(a);
    void *p = alloc085f3628(60);
    if (p)
        ctor085f3628(p, &t, b);
    dtor085f3628(&t);
    return p;
}
