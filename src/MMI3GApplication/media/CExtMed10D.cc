/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace085d2fb0 __asm__("d_09ce1bd0");
extern const char msgA085d2fb0[] __asm__("s_0958cb5c");
extern const char msgB085d2fb0[] __asm__("s_0958c3c4");

class ExtMed10Target {
public:
    int test085d2fb0(int v) __asm__("FUN_085d1ffc");
};

struct ExtMed10Dev {
    char m_0[8];
};

class ExtMed10Sink {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const int &v, int z);
};

ExtMed10Target *get0874fe26(ExtMed10Dev *p) __asm__("FUN_0874fe26");
int check8c6d43a(ExtMed10Target *p) __asm__("FUN_08c6d43a");

class ExtMed10Player {
public:
    int request085d2fb0(const int &v) __asm__("FUN_085d2fb0");

private:
    char m_0[8];
    ExtMed10Sink *m_8;
    char m_12[32];
    ExtMed10Dev *m_44;
    char m_48[40];
    unsigned char m_88;
};

int ExtMed10Player::request085d2fb0(const int &v)
{
    CHBTrace trace(&trace085d2fb0);
    unsigned char n = v + 1;
    trace.info(msgA085d2fb0, n);
    if (m_44) {
        if (m_88 != n) {
            if (!get0874fe26(m_44)->test085d2fb0(n) || !check8c6d43a(get0874fe26(m_44))) {
                trace.error(msgB085d2fb0);
                return 70;
            }
        }
        m_8->v5(v, 0);
        return 0;
    }
    return 70;
}
