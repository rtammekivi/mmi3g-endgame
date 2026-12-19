/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct MSG088fafb4 { char pad[20]; int type; };
extern const CHBTraceInfo info088fafb4 __asm__("d_09d030c8");
extern const char x0_088fafb4[] __asm__("s_096b5758");
extern const char x1_088fafb4[] __asm__("s_096b576c");
extern const char x2_088fafb4[] __asm__("s_096b5784");
extern const char x3_088fafb4[] __asm__("s_096b5794");
void c088fada0(char *) __asm__("FUN_088fada0");
void c088fadfc(char *) __asm__("FUN_088fadfc");
void c088fae54(char *, MSG088fafb4 *) __asm__("FUN_088fae54");
void c088faf70(char *, MSG088fafb4 *) __asm__("FUN_088faf70");
void h088fafb4(char *self, MSG088fafb4 *m) __asm__("FUN_088fafb4");
void h088fafb4(char *self, MSG088fafb4 *m)
{
    CHBTrace trace(&info088fafb4);
    switch (m->type) {
    case 11:
        trace.info(x0_088fafb4);
        c088fada0(self);
        break;
    case 12:
        trace.info(x1_088fafb4);
        c088fadfc(self);
        break;
    case 1:
        trace.info(x2_088fafb4);
        c088fae54(self, m);
        break;
    default:
        trace.warning(x3_088fafb4, m->type);
        c088faf70(self, m);
        break;
    }
}

struct MSG0894bba8 { char pad[20]; int type; };
extern const CHBTraceInfo info0894bba8 __asm__("d_09d04c9c");
extern const char x0_0894bba8[] __asm__("s_096e408c");
extern const char x1_0894bba8[] __asm__("s_096e40a0");
extern const char x2_0894bba8[] __asm__("s_096e40b8");
extern const char x3_0894bba8[] __asm__("s_096e40c8");
void c08949f80(char *) __asm__("FUN_08949f80");
void c08949dcc(char *) __asm__("FUN_08949dcc");
void c0894bb50(char *, MSG0894bba8 *) __asm__("FUN_0894bb50");
void c0894bad8(char *, MSG0894bba8 *) __asm__("FUN_0894bad8");
void h0894bba8(char *self, MSG0894bba8 *m) __asm__("FUN_0894bba8");
void h0894bba8(char *self, MSG0894bba8 *m)
{
    CHBTrace trace(&info0894bba8);
    switch (m->type) {
    case 11:
        trace.info(x0_0894bba8);
        c08949f80(self);
        break;
    case 12:
        trace.info(x1_0894bba8);
        c08949dcc(self);
        break;
    case 1:
        trace.info(x2_0894bba8);
        c0894bb50(self, m);
        break;
    default:
        trace.warning(x3_0894bba8, m->type);
        c0894bad8(self, m);
        break;
    }
}
