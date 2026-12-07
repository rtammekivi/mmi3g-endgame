/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct L0842a274 {
    int m_count;
};
struct S0842a274 {
    char m_pad[28];
    L0842a274 m_list;
};

extern const CHBTraceInfo ti0842a274 __asm__("d_09cdbecc");
char *at0842a274(L0842a274 *l, int i) __asm__("FUN_0842a23c");
void each0842a274(char *p) __asm__("FUN_08436758");
void f0842a274(S0842a274 *self) __asm__("FUN_0842a274");

void f0842a274(S0842a274 *self)
{
    CHBTrace trace(&ti0842a274);
    L0842a274 *l = &self->m_list;
    int i = 0;
    while (i < self->m_list.m_count)
        each0842a274(at0842a274(l, i++));
}
