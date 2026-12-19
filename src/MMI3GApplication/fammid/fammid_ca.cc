/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern const char p2_083ef0ac[] __asm__("s_095018b8");
extern const char p3_083ef0ac[] __asm__("s_095018d4");
extern const char p4_083ef0ac[] __asm__("s_095018f0");
extern const char p5_083ef0ac[] __asm__("s_0950190c");
extern const char p6_083ef0ac[] __asm__("s_09501928");
extern const char p7_083ef0ac[] __asm__("s_09501940");
extern const char p8_083ef0ac[] __asm__("s_09501954");
const char *f083ef0ac(void *self, int v) __asm__("FUN_083ef0ac");
const char *f083ef0ac(void *self, int v)
{
    switch (v) {
    case 0:
        return p2_083ef0ac;
    case 1:
        return p3_083ef0ac;
    case 2:
        return p4_083ef0ac;
    case 3:
        return p5_083ef0ac;
    case 4:
        return p6_083ef0ac;
    case 6:
        return p7_083ef0ac;
    }
    return p8_083ef0ac;
}
