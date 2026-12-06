/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileSWDLBthsClient[] __asm__("s_096602b0");
extern const CHBTraceInfo traceSWDLBthsClientA __asm__("d_09cfd028");
extern const CHBTraceInfo traceSWDLBthsClientB __asm__("d_09cfd0ac");

class CSWDLBthsProxy {
public:
    void req() __asm__("FUN_09139b08");
};

class CSWDLBthsClient {
public:
    void forward() __asm__("FUN_08830b2c");
    void notifyA() __asm__("FUN_08830d74");
    void notifyB() __asm__("FUN_08830f84");

private:
    void helperA() __asm__("FUN_086b1bd4");
    void helperB() __asm__("FUN_086b2e78");

    char m_0[20];
    CSWDLBthsProxy *m_proxy;
    char m_24[0x1d4 - 24];
    int m_1d4;
    char m_1d8[8];
    int m_1e0;
};

void CSWDLBthsClient::forward()
{
    if (m_proxy == 0)
        hbAssertFailed(0x228, sourceFileSWDLBthsClient);
    else
        m_proxy->req();
}

void CSWDLBthsClient::notifyA()
{
    CHBTrace trace(&traceSWDLBthsClientA);
    helperA();
    if (m_1d4)
        m_1e0 = 1;
}

void CSWDLBthsClient::notifyB()
{
    CHBTrace trace(&traceSWDLBthsClientB);
    helperB();
}
