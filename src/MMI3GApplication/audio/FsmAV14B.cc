/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti6a00 __asm__("d_09cdb93c");
extern const char fmt6a00[] __asm__("s_09510024");
struct Msg {
    char m_pad[28];
    unsigned m_1c;
};
void h08426984(char *self, Msg *m) __asm__("FUN_08426984");
void f08426a00(char *self, Msg *m) __asm__("FUN_08426a00");
void f08426a00(char *self, Msg *m)
{
    CHBTrace trace(&ti6a00);
    if (m->m_1c == 0xc0000005)
        h08426984(self, m);
    else
        trace.error(fmt6a00);
}
