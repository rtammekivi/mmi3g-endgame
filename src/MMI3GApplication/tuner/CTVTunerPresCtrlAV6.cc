/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceTVTuner __asm__("d_09d08538");
extern const char msgMode[] __asm__("s_09715ef0");
extern const char msgA[] __asm__("s_09715f04");
extern const char msgB[] __asm__("s_09715f2c");
extern const char msgDefault[] __asm__("s_09715f58");

struct Sink {
    void call1(const unsigned char *a, const unsigned char *b, int *p) __asm__("FUN_0847e184");
    void call2(const unsigned char *a, const unsigned char *b, int k, int u, int v, int w) __asm__("FUN_0847e218");
};

class CTVTunerPresCtrl {
public:
    void f(const int &mode) __asm__("FUN_089b2324");

private:
    struct Sub {
        char m_0[52];
        Sink *m_sink;
    };
    Sub &sub() { return *(Sub *)((char *)this + 0x33c); }
    unsigned char &b384() { return *((unsigned char *)this + 0x384); }
    unsigned char &b385() { return *((unsigned char *)this + 0x385); }
};

void CTVTunerPresCtrl::f(const int &mode)
{
    CHBTrace trace(&traceTVTuner);
    int x, y;
    trace.info(msgMode, mode);
    switch (mode) {
    case 1:
    case 3:
        trace.info(msgA);
        sub().m_sink->call1(&b384(), &b385(), &(x = 0));
        sub().m_sink->call2(&b384(), &b385(), 7, 0, 0x2b9, 0x233);
        break;
    case 2:
        trace.info(msgB);
        sub().m_sink->call1(&b384(), &b385(), &(y = 1));
        sub().m_sink->call2(&b384(), &b385(), 12, 8, 0x2ba, 0x1d8);
        break;
    default:
        trace.info(msgDefault);
        break;
    }
}
