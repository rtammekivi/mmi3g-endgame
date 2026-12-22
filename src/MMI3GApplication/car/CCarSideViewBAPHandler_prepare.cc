/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo tracePrepare __asm__("d_09cfece8");

struct SSideViewStatus {
    int m_0[6];
    int m_state;
};

class DSICarSideViewListener {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void updateStatus(const SSideViewStatus &status);

    char m_4[104];
    SSideViewStatus m_status;
};

class CCarSideViewBAPHandler {
public:
    void prepare() __asm__("FUN_0886be7c");

    char m_0[16];
    DSICarSideViewListener *m_listener;
    char m_20[8];
    int m_received;
};

void CCarSideViewBAPHandler::prepare()
{
    CHBTrace trace(&tracePrepare);
    SSideViewStatus &status = m_listener->m_status;
    if (m_received) {
        status.m_state = 2;
        m_listener->updateStatus(status);
        return;
    }
}
