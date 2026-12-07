/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16Snapshot08771290C1EPKv=0x0876f624 _ZN16Snapshot08771290D1Ev=0x0876e40c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace08771290 __asm__("d_09cf77f8");
extern const char msg08771290[] __asm__("s_095e743c");
extern const char strTrue08771290[] __asm__("s_095e6c3c");
extern const char strFalse08771290[] __asm__("s_095e6c44");

struct Snapshot08771290 {
    char m_b[68];
    Snapshot08771290(const void *src);
    ~Snapshot08771290();
};

struct Ctrl08771290 {
    void changed(const int *state) __asm__("FUN_08771290");
    void publish(const Snapshot08771290 &s) __asm__("FUN_08770900");

    char m_pad0[108];
    char m_6c[0x204 - 108];
    int m_204;
};

void Ctrl08771290::changed(const int *state)
{
    CHBTrace trace(&trace08771290);
    trace.info(msg08771290, *state ? strTrue08771290 : strFalse08771290);
    m_204 = *state;
    Snapshot08771290 s(m_6c);
    publish(s);
}
