/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t085db234 __asm__("d_09ce19d8");
extern const char m085db234_200[] __asm__("s_0958f53c");
extern const char m085db234_412[] __asm__("s_0958f574");
extern const char m085db234_413[] __asm__("s_0958f5d8");
extern const char m085db234_430[] __asm__("s_0958f610");
extern const char m085db234_431[] __asm__("s_0958f648");
extern const char m085db234_420[] __asm__("s_0958f680");
extern const char m085db234_452[] __asm__("s_0958f6bc");
extern const char m085db234_450[] __asm__("s_0958f6f0");
extern const char m085db234_451[] __asm__("s_0958f724");
extern const char m085db234_201[] __asm__("s_0958f758");
extern const char m085db234_202[] __asm__("s_0958f794");
extern const char m085db234_d21[] __asm__("s_0958f7d0");
extern const char m085db234_104[] __asm__("s_0958f808");
extern const char m085db234_c00[] __asm__("s_0958f840");
extern const char m085db234_c04[] __asm__("s_0958f880");
extern const char m085db234_c02[] __asm__("s_0958f8c0");
extern const char m085db234_c06[] __asm__("s_0958f8f8");
extern const char x085db234[] __asm__("s_0958f5ac");
void h085db234_085d39d8(char *self) __asm__("FUN_085d39d8");
void h085db234_085d3a98(char *self) __asm__("FUN_085d3a98");
void h085db234_085d3b70(char *self) __asm__("FUN_085d3b70");
void h085db234_085d3cd8(char *self) __asm__("FUN_085d3cd8");
void h085db234_085d3e0c(char *self) __asm__("FUN_085d3e0c");
void h085db234_085d420c(char *self) __asm__("FUN_085d420c");
void h085db234_085d4c80(char *self) __asm__("FUN_085d4c80");
void h085db234_085d4d6c(char *self) __asm__("FUN_085d4d6c");
void h085db234_085d52d8(char *self) __asm__("FUN_085d52d8");
void h085db234_085d54d8(char *self) __asm__("FUN_085d54d8");
void h085db234_085d67e0(char *self) __asm__("FUN_085d67e0");
void h085db234_085d7e40(char *self) __asm__("FUN_085d7e40");
void h085db234_085d9a80(char *self) __asm__("FUN_085d9a80");
void h085db234_085d9f44(char *self) __asm__("FUN_085d9f44");
void h085db234_085da7e8(char *self) __asm__("FUN_085da7e8");
void h085db234_085dad1c(char *self) __asm__("FUN_085dad1c");

void f085db234(char *self, const char *ev) __asm__("FUN_085db234");

void f085db234(char *self, const char *ev)
{
    CHBTrace trace(&t085db234);
    switch (*(unsigned short *)(ev + 26)) {
    case 0x200:
        trace.error(m085db234_200);
        h085db234_085dad1c(self);
        break;
    case 0x412:
        trace.error(m085db234_412);
        h085db234_085d39d8(self);
        trace.info(x085db234, (unsigned char)self[88] - 1);
        __asm__ volatile("" : : "r"(self));
        break;
    case 0x413:
        trace.error(m085db234_413);
        h085db234_085d67e0(self);
        break;
    case 0x430:
        trace.error(m085db234_430);
        h085db234_085d3a98(self);
        break;
    case 0x431:
        trace.error(m085db234_431);
        h085db234_085d4c80(self);
        break;
    case 0x420:
        trace.error(m085db234_420);
        h085db234_085d9f44(self);
        break;
    case 0x452:
        trace.error(m085db234_452);
        h085db234_085d3b70(self);
        break;
    case 0x450:
        trace.error(m085db234_450);
        h085db234_085d3cd8(self);
        break;
    case 0x451:
        trace.error(m085db234_451);
        h085db234_085d3e0c(self);
        break;
    case 0x201:
        trace.error(m085db234_201);
        h085db234_085d54d8(self);
        break;
    case 0x202:
        trace.error(m085db234_202);
        h085db234_085d54d8(self);
        break;
    case 0xd21:
        trace.error(m085db234_d21);
        h085db234_085d4d6c(self);
        break;
    case 0x104:
        trace.error(m085db234_104);
        h085db234_085d420c(self);
        break;
    case 0xc00:
        trace.error(m085db234_c00);
        h085db234_085d52d8(self);
        break;
    case 0xc04:
        trace.error(m085db234_c04);
        h085db234_085d9a80(self);
        break;
    case 0xc02:
        trace.error(m085db234_c02);
        h085db234_085da7e8(self);
        break;
    case 0xc06:
        trace.error(m085db234_c06);
        h085db234_085d7e40(self);
        break;
    }
}
