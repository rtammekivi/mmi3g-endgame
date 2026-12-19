/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
void notifyChanged(char *, int) __asm__("FUN_08d3a3e4");
void hbAssert(int, const char *) __asm__("FUN_08084cfc");

void setDirty08d34318(char *self, int a) __asm__("FUN_08d34318");
void setDirty08d34318(char *self, int a)
{
    char *p = self + 0xc88;
    p += 0x8650;
    p += 0x4fc;
    bool ch = a != *(int *)(p + 12);
    if (ch) {
        *(int *)(p + 12) = a;
        *(int *)(p + 8) = 1;
    }
}

void setMask08d3a47c(char *self, int mask, int on) __asm__("FUN_08d3a47c");
void setMask08d3a47c(char *self, int mask, int on)
{
    if (on)
        *(int *)(self + 0x9d3c + 32) |= mask;
    else
        *(int *)(self + 0x9d3c + 32) &= ~mask;
    if (mask == 1) {
        *(int *)(*(char **)(self + 0x134) + 24) = on;
        notifyChanged(self, 0);
    }
}

struct NotifyField { int v; };
extern const CHBTraceInfo traceInfo08d3ed94 __asm__("d_09d0ee6c");
extern const char notifyFile08d3ed94[] __asm__("s_098349e0");
void set08d3ed94(char *self, const int *pv) __asm__("FUN_08d3ed94");
void set08d3ed94(char *self, const int *pv)
{
    CHBTrace t(&traceInfo08d3ed94);
    NotifyField *m = (NotifyField *)(self + 120);
    if (!m->v)
        hbAssert(0x527, notifyFile08d3ed94);
    char *p = *(char **)(self + 0x2a0);
    *(int *)(p + 0x9d48) = *pv;
    notifyChanged(p, 0);
}
