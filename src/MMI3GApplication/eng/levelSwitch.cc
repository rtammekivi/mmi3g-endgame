/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace089073c4 __asm__("d_09d0370c");
extern const char m1_089073c4[] __asm__("s_096bf758");
extern const char m2_089073c4[] __asm__("s_096bf768");
void handle08905dfc(void *self, char *p, int level) __asm__("FUN_08905dfc");
void done08907260(void *self) __asm__("FUN_08907260");

void f089073c4(void *self, char *p) __asm__("FUN_089073c4");
void f089073c4(void *self, char *p)
{
    CHBTrace trace(&trace089073c4);
    int level;
    switch (*(int *)(p + 20)) {
    case 4:
    case 14:
        level = 4;
        break;
    case 8:
    case 9:
    case 10:
        level = 8;
        break;
    default:
        level = 5;
        break;
    }
    unsigned short *code = (unsigned short *)(p + 26);
    if (*code == 0xd0d) {
        trace.info(m1_089073c4);
        handle08905dfc(self, p, level);
        done08907260(self);
    } else if (trace.isEnabled(64)) {
        trace.debug(m2_089073c4, *code);
    }
}

extern const CHBTraceInfo trace089054f0 __asm__("d_09d03610");
struct O089054f0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void refresh();
};
O089054f0 *obj08754df0(void *p) __asm__("FUN_08754df0");
void handle08905348(char *self, char *p, int level) __asm__("FUN_08905348");

void f089054f0(char *self, char *p) __asm__("FUN_089054f0");
void f089054f0(char *self, char *p)
{
    CHBTrace trace(&trace089054f0);
    int level;
    switch (*(int *)(p + 20)) {
    case 14:
        obj08754df0(*(void **)(self + 40))->refresh();
    case 4:
        level = 4;
        break;
    case 8:
    case 9:
    case 10:
        level = 8;
        break;
    default:
        level = 5;
        break;
    }
    handle08905348(self, p, level);
}

extern const CHBTraceInfo trace08919270 __asm__("d_09d03d9c");
extern const char m1_08919270[] __asm__("s_096c9d74");
extern const char m2_08919270[] __asm__("s_096c9d8c");
extern int g_09a50338 __asm__("d_09a50338");
extern int g_09a50334 __asm__("d_09a50334");
void handle08918568(void *self, char *p, int level) __asm__("FUN_08918568");
void done089190e4(void *self) __asm__("FUN_089190e4");

void f08919270(void *self, char *p) __asm__("FUN_08919270");
void f08919270(void *self, char *p)
{
    CHBTrace trace(&trace08919270);
    int level;
    switch (*(int *)(p + 20)) {
    case 4:
    case 14:
        level = 4;
        break;
    case 8:
    case 9:
    case 10:
        level = 8;
        break;
    default:
        level = 5;
        break;
    }
    unsigned short code = *(unsigned short *)(p + 26);
    if (code == 0xd04) {
        trace.warning(m1_08919270, g_09a50338);
        handle08918568(self, p, level);
        done089190e4(self);
    } else {
        trace.warning(m2_08919270, g_09a50338, g_09a50334, code);
    }
}

extern const CHBTraceInfo trace0890913c __asm__("d_09d03814");
extern const char m1_0890913c[] __asm__("s_096c07c8");
extern const char m2_0890913c[] __asm__("s_096c07d8");
void handle08908304(void *self, char *p, int level) __asm__("FUN_08908304");
void done08908fe0(void *self) __asm__("FUN_08908fe0");

void f0890913c(void *self, char *p) __asm__("FUN_0890913c");
void f0890913c(void *self, char *p)
{
    CHBTrace trace(&trace0890913c);
    int level;
    switch (*(int *)(p + 20)) {
    case 4:
    case 14:
        level = 4;
        break;
    case 8:
    case 9:
    case 10:
        level = 8;
        break;
    default:
        level = 5;
        break;
    }
    unsigned short *code = (unsigned short *)(p + 26);
    if (*code == 0xd0f) {
        trace.info(m1_0890913c);
        handle08908304(self, p, level);
        done08908fe0(self);
    } else if (trace.isEnabled(64)) {
        trace.debug(m2_0890913c, *code);
    }
}

extern const CHBTraceInfo trace0890b7f8 __asm__("d_09d0391c");
extern const char m1_0890b7f8[] __asm__("s_096c26e4");
extern const char m2_0890b7f8[] __asm__("s_096c2704");
void handle0890a024(void *self, char *p, int level) __asm__("FUN_0890a024");
void done0890b37c(void *self) __asm__("FUN_0890b37c");

void f0890b7f8(void *self, char *p) __asm__("FUN_0890b7f8");
void f0890b7f8(void *self, char *p)
{
    CHBTrace trace(&trace0890b7f8);
    int level;
    switch (*(int *)(p + 20)) {
    case 4:
    case 14:
        level = 4;
        break;
    case 8:
    case 9:
    case 10:
        level = 8;
        break;
    default:
        level = 5;
        break;
    }
    unsigned short *code = (unsigned short *)(p + 26);
    if (*code == 0xd0e) {
        trace.info(m1_0890b7f8);
        handle0890a024(self, p, level);
        done0890b37c(self);
    } else if (trace.isEnabled(64)) {
        trace.debug(m2_0890b7f8, *code);
    }
}

extern const CHBTraceInfo trace0891d8c8 __asm__("d_09d04090");
extern const char m1_0891d8c8[] __asm__("s_096ccb94");
extern const char m2_0891d8c8[] __asm__("s_096ccbb4");
extern const char m3_0891d8c8[] __asm__("s_096ccbd0");
void handle0891d554(void *self, char *p, int level) __asm__("FUN_0891d554");

void f0891d8c8(void *self, char *p) __asm__("FUN_0891d8c8");
void f0891d8c8(void *self, char *p)
{
    CHBTrace trace(&trace0891d8c8);
    int level;
    switch (*(int *)(p + 20)) {
    case 4:
    case 14:
        if (trace.isEnabled(64))
            trace.debug(m1_0891d8c8, *(int *)(p + 20));
        level = 4;
        break;
    case 8:
    case 9:
    case 10:
        if (trace.isEnabled(64))
            trace.debug(m2_0891d8c8, *(int *)(p + 20));
        level = 8;
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(m3_0891d8c8, *(int *)(p + 20));
        level = 5;
        break;
    }
    handle0891d554(self, p, level);
}
