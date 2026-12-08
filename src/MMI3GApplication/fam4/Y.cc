/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
int f08689f24(char *self) __asm__("FUN_08689f24");
int f08689f24(char *self)
{
    int v;
    {
        G g(*(const void **)(self + 24));
        v = *(int *)(self + 4);
    }
    return v;
}

int f08689f58(char *self) __asm__("FUN_08689f58");
int f08689f58(char *self)
{
    int v;
    {
        G g(*(const void **)(self + 24));
        v = *(int *)(self + 8);
    }
    return v;
}

int f0868a084(char *self) __asm__("FUN_0868a084");
int f0868a084(char *self)
{
    int v;
    {
        G g(*(const void **)(self + 24));
        v = *(int *)(self + 20);
    }
    return v;
}

int f0868a0fc(char *self) __asm__("FUN_0868a0fc");
int f0868a0fc(char *self)
{
    int v;
    {
        G g(*(const void **)(self + 24));
        v = *(int *)(self + 28);
    }
    return v;
}
