/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceFondSitze __asm__("d_09cfdd74");

int propInt(const void *element) __asm__("FUN_0809e6ec");

class CCarComfortModel {
public:
    char *fondSitze() __asm__("FUN_091f3a02");
};

class DSICarComfortListener {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void updateSeatMemoryRearLeftStopButton(int pressed);
    virtual void updateSeatMemoryRearRightStopButton(int pressed);
    virtual void updateSeatMemoryCoDriverDisplacement(int active);
    virtual void updateSeatMemoryEasyEntryRearLeft(int active);
    virtual void updateSeatMemoryEasyEntryRearRight(int active);
};

class CCarComfortCDEFHandler {
public:
    void processStatusFondSitze(int error) __asm__("FUN_08850da0");

    char m_pad0[32];
    DSICarComfortListener *m_listener;
    char m_pad36[24];
    CCarComfortModel *m_model;
    char m_pad64[44];
    int m_fondSitzeReceived;
};

void CCarComfortCDEFHandler::processStatusFondSitze(int error)
{
    CHBTrace trace(&traceFondSitze);
    if (error == 0) {
        m_fondSitzeReceived = 1;
        if (m_listener != 0) {
            char *rec = m_model->fondSitze();
            int rearLeft = propInt(rec + 0x1a8);
            m_listener->updateSeatMemoryRearLeftStopButton(rearLeft);
            int rearRight = propInt(rec + 0x1bc);
            m_listener->updateSeatMemoryRearRightStopButton(rearRight);
            int coDriver = propInt(rec + 0x1f8);
            m_listener->updateSeatMemoryCoDriverDisplacement(coDriver);
            int easyLeft = propInt(rec + 0x1d0);
            m_listener->updateSeatMemoryEasyEntryRearLeft(easyLeft);
            int easyRight = propInt(rec + 0x1e4);
            m_listener->updateSeatMemoryEasyEntryRearRight(easyRight);
        }
    }
}
