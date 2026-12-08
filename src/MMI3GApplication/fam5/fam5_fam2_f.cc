/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct S { char b[16]; };
S get08708218(char *) __asm__("FUN_0809313c");
void *alloc08708218(int) __asm__("FUN_0807e738");
void ctor08708218(void *, const S *, int) __asm__("FUN_08708eec");
void dtor08708218(S *) __asm__("FUN_0806b194");
void *f08708218(char *a, int b) __asm__("FUN_08708218");
void *f08708218(char *a, int b)
{
    S t = get08708218(a);
    void *p = alloc08708218(68);
    if (p)
        ctor08708218(p, &t, b);
    dtor08708218(&t);
    return p;
}
