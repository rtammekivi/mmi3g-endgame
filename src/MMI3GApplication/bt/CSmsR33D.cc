/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace897e200 __asm__("d_09d06074");
extern const char mI[] __asm__("s_096f5abc");
extern const char mA[] __asm__("s_096f5ae0");
extern const char mC[] __asm__("s_096f5b20");
extern const char mB[] __asm__("s_096f5b6c");
extern const char mE[] __asm__("s_096f5bcc");

int stop897c020(int o) __asm__("FUN_0897c020");
void stop921d068(int o) __asm__("FUN_0921d068");

class CSmsR33D {
public:
    void f0897e200(int *a, int *b) __asm__("FUN_0897e200");

private:
    char m_0[0x4e4];
    int m_4e4;
    char m_4e8[0x5d0 - 0x4e8];
    int m_5d0;
    char m_5d4[0xf6c - 0x5d4];
    int m_f6c;
};

void CSmsR33D::f0897e200(int *a, int *b)
{
    CHBTrace trace(&trace897e200);
    if (*b == 2) {
        trace.info(mI, *a);
        switch (*a) {
        case 0:
        case 1:
        case 5:
            m_f6c = 1;
            trace.error(mA, *a);
            break;
        case 4:
            m_f6c = 0;
            trace.error(mC, *a);
            stop897c020(m_4e4);
            stop921d068(m_5d0);
            break;
        case 2:
        case 3:
        case 6:
        case 7:
            m_f6c = 0;
            trace.error(mB, *a);
            stop897c020(m_4e4);
            stop921d068(m_5d0);
            break;
        }
    } else {
        trace.info(mE);
        m_f6c = 1;
    }
}
