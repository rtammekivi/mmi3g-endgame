/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceFrontSitze __asm__("d_09cfdd80");

int propInt(const void *element) __asm__("FUN_0809e6ec");

class CCarComfortModel {
public:
    char *frontSitze() __asm__("FUN_091f39ee");
};

class DSICarComfortListener {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void updateSeatMemoryFrontLeftStopButton(int pressed);
    virtual void updateSeatMemoryFrontRightStopButton(int pressed);
};

class CCarComfortCDEFHandler {
public:
    void processStatusFrontSitze(int error) __asm__("FUN_08850d14");

    char m_pad0[32];
    DSICarComfortListener *m_listener;
    char m_pad36[24];
    CCarComfortModel *m_model;
    char m_pad64[40];
    int m_frontSitzeReceived;
};

void CCarComfortCDEFHandler::processStatusFrontSitze(int error)
{
    CHBTrace trace(&traceFrontSitze);
    if (error == 0) {
        m_frontSitzeReceived = 1;
        if (m_listener != 0) {
            int left = propInt(m_model->frontSitze() + 0x1a8);
            m_listener->updateSeatMemoryFrontLeftStopButton(left);
            int right = propInt(m_model->frontSitze() + 0x1bc);
            m_listener->updateSeatMemoryFrontRightStopButton(right);
        }
    }
}
