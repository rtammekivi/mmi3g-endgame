/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern const char p2_0833a2a8[] __asm__("s_0948b698");
extern const char p3_0833a2a8[] __asm__("s_0948b6ac");
extern const char p4_0833a2a8[] __asm__("s_0948b6c4");
extern const char p5_0833a2a8[] __asm__("s_0948b6d8");
extern const char p6_0833a2a8[] __asm__("s_0948b6e8");
extern const char p7_0833a2a8[] __asm__("s_0948b6f8");
extern const char p8_0833a2a8[] __asm__("d_0948b694");
const char *f0833a2a8(int v) __asm__("FUN_0833a2a8");
const char *f0833a2a8(int v)
{
    switch (v) {
    case 0:
        return p2_0833a2a8;
    case 2:
        return p3_0833a2a8;
    case 3:
        return p4_0833a2a8;
    case 4:
        return p5_0833a2a8;
    case 5:
        return p6_0833a2a8;
    case 6:
        return p7_0833a2a8;
    }
    return p8_0833a2a8;
}
