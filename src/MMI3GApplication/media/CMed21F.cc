/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11Arg087b2118C1Ev=0x08c7aa10 _ZN11Arg087b2118D1Ev=0x08c7aa60 */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo t087b2118 __asm__("d_09cf9bf0");
extern const char ma087b2118[] __asm__("s_0960bf10");
extern const char mb087b2118[] __asm__("s_0960c010");
extern const char mc087b2118[] __asm__("s_0960c04c");
extern const char md087b2118[] __asm__("s_0960c08c");

struct Arg087b2118 {
    Arg087b2118();
    ~Arg087b2118();
    int m_0;
};

struct Port087b2118 {
    void send(int type, void *data, Arg087b2118 *arg) __asm__("FUN_08589080");
};

struct List087b2118 {
    int m_count;
    int *at(int i) __asm__("FUN_080d3950");
};

struct Cls087b2118 {
    void f(List087b2118 *list, int *state) __asm__("FUN_087b2118");
    char m_pad[36];
    Port087b2118 m_24;
    char m_pad28[0xc8 - 0x28];
    int m_c8;
    char m_cc[4];
    int m_d0;
    char m_d4[4];
};

void Cls087b2118::f(List087b2118 *list, int *state)
{
    CHBTrace trace(&t087b2118);
    if (*state == 3) {
        int count = list->m_count;
        for (int i = 0; i < count; i++) {
            switch (*list->at(i)) {
            case 53:
                if (m_c8) {
                    trace.info(ma087b2118);
                    Arg087b2118 a;
                    m_24.send(53, m_cc, &a);
                } else
                    trace.warning(mb087b2118);
                break;
            case 54:
                if (m_d0) {
                    trace.info(ma087b2118);
                    Arg087b2118 a;
                    m_24.send(54, m_d4, &a);
                } else
                    trace.warning(mc087b2118);
                break;
            }
        }
    } else
        trace.warning(md087b2118);
}
