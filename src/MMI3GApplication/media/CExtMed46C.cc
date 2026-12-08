/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t085db51c __asm__("d_09ce1a74");
extern const char m085db51c_200[] __asm__("s_0958f934");
extern const char m085db51c_412[] __asm__("s_0958f968");
extern const char m085db51c_413[] __asm__("s_0958f99c");
extern const char m085db51c_430[] __asm__("s_0958f9d0");
extern const char m085db51c_431[] __asm__("s_0958fa04");
extern const char m085db51c_420[] __asm__("s_0958fa38");
extern const char m085db51c_452[] __asm__("s_0958fa70");
extern const char m085db51c_450[] __asm__("s_0958faa0");
extern const char m085db51c_451[] __asm__("s_0958fad0");
extern const char m085db51c_201[] __asm__("s_0958fafc");
extern const char m085db51c_202[] __asm__("s_0958fb30");
extern const char m085db51c_d21[] __asm__("s_0958fb68");
extern const char m085db51c_104[] __asm__("s_0958fb98");
extern const char m085db51c_c00[] __asm__("s_0958fbcc");
extern const char m085db51c_c04[] __asm__("s_0958fc08");
extern const char m085db51c_c02[] __asm__("s_0958fc40");
extern const char m085db51c_c06[] __asm__("s_0958fc74");
void h085db51c_085d39d8(char *self) __asm__("FUN_085d39d8");
void h085db51c_085d3a98(char *self) __asm__("FUN_085d3a98");
void h085db51c_085d3b70(char *self) __asm__("FUN_085d3b70");
void h085db51c_085d3cd8(char *self) __asm__("FUN_085d3cd8");
void h085db51c_085d3e0c(char *self) __asm__("FUN_085d3e0c");
void h085db51c_085d420c(char *self) __asm__("FUN_085d420c");
void h085db51c_085d4c80(char *self) __asm__("FUN_085d4c80");
void h085db51c_085d4d6c(char *self) __asm__("FUN_085d4d6c");
void h085db51c_085d52d8(char *self) __asm__("FUN_085d52d8");
void h085db51c_085d54d8(char *self) __asm__("FUN_085d54d8");
void h085db51c_085d67e0(char *self) __asm__("FUN_085d67e0");
void h085db51c_085d7e40(char *self) __asm__("FUN_085d7e40");
void h085db51c_085d9a80(char *self) __asm__("FUN_085d9a80");
void h085db51c_085d9f44(char *self) __asm__("FUN_085d9f44");
void h085db51c_085da7e8(char *self) __asm__("FUN_085da7e8");
void h085db51c_085dad1c(char *self) __asm__("FUN_085dad1c");

void f085db51c(char *self, const char *ev) __asm__("FUN_085db51c");

void f085db51c(char *self, const char *ev)
{
    CHBTrace trace(&t085db51c);
    switch (*(unsigned short *)(ev + 26)) {
    case 0x200:
        trace.info(m085db51c_200);
        h085db51c_085dad1c(self);
        break;
    case 0x412:
        trace.info(m085db51c_412);
        h085db51c_085d39d8(self);
        break;
    case 0x413:
        trace.info(m085db51c_413);
        h085db51c_085d67e0(self);
        break;
    case 0x430:
        trace.info(m085db51c_430);
        h085db51c_085d3a98(self);
        break;
    case 0x431:
        trace.info(m085db51c_431);
        h085db51c_085d4c80(self);
        break;
    case 0x420:
        trace.info(m085db51c_420);
        h085db51c_085d9f44(self);
        break;
    case 0x452:
        trace.info(m085db51c_452);
        h085db51c_085d3b70(self);
        break;
    case 0x450:
        trace.info(m085db51c_450);
        h085db51c_085d3cd8(self);
        break;
    case 0x451:
        trace.info(m085db51c_451);
        h085db51c_085d3e0c(self);
        break;
    case 0x201:
        trace.info(m085db51c_201);
        h085db51c_085d54d8(self);
        break;
    case 0x202:
        trace.info(m085db51c_202);
        h085db51c_085d54d8(self);
        break;
    case 0xd21:
        trace.info(m085db51c_d21);
        h085db51c_085d4d6c(self);
        break;
    case 0x104:
        trace.info(m085db51c_104);
        h085db51c_085d420c(self);
        break;
    case 0xc00:
        trace.info(m085db51c_c00);
        h085db51c_085d52d8(self);
        break;
    case 0xc04:
        trace.info(m085db51c_c04);
        h085db51c_085d9a80(self);
        break;
    case 0xc02:
        trace.info(m085db51c_c02);
        h085db51c_085da7e8(self);
        break;
    case 0xc06:
        trace.info(m085db51c_c06);
        h085db51c_085d7e40(self);
        break;
    }
}
