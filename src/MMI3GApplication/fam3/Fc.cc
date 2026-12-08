/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
extern const char info0867ec64[] __asm__("d_09ce3c30");
int sub0867ec64(char *, int, int) __asm__("FUN_0867eb7c");
int f0867ec64(char *self) __asm__("FUN_0867ec64");
int f0867ec64(char *self)
{
    G g(info0867ec64);
    return sub0867ec64(self, -1, -1);
}

extern const char info0867ed90[] __asm__("d_09ce3c30");
int sub0867ed90(char *, int, int) __asm__("FUN_0867eca8");
int f0867ed90(char *self) __asm__("FUN_0867ed90");
int f0867ed90(char *self)
{
    G g(info0867ed90);
    return sub0867ed90(self, -1, -1);
}
