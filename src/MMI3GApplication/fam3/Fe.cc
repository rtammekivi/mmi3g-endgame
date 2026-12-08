/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
int sub08661694(char *, int *) __asm__("FUN_08661234");
int f08661694(char *self, int a) __asm__("FUN_08661694");
int f08661694(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    return sub08661694(self + 48, &a) != -1;
}

int sub086616e0(char *, int *) __asm__("FUN_08661234");
int f086616e0(char *self, int a) __asm__("FUN_086616e0");
int f086616e0(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    return sub086616e0(self + 4, &a) != -1;
}
