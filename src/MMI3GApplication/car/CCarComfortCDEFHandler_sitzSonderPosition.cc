/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceSitzSonderPosition __asm__("d_09cfdd68");

int propInt(const void *element) __asm__("FUN_0809e6ec");

class CCarComfortModel {
public:
    char *sitzSonderPosition() __asm__("FUN_091f3a16");
};

class DSICarComfortListener {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void updateSeatMemorySpecialPosition(const int &position);
};

class CCarComfortCDEFHandler {
public:
    void processStatusSitzSonderPosition(int error) __asm__("FUN_08850e64");

    char m_pad0[32];
    DSICarComfortListener *m_listener;
    char m_pad36[24];
    CCarComfortModel *m_model;
    char m_pad64[48];
    int m_sitzSonderPositionReceived;
};

void CCarComfortCDEFHandler::processStatusSitzSonderPosition(int error)
{
    CHBTrace trace(&traceSitzSonderPosition);
    if (error == 0) {
        m_sitzSonderPositionReceived = 1;
        if (m_listener != 0) {
            char *rec = m_model->sitzSonderPosition();
            if (propInt(rec + 0x200) == 1)
                m_listener->updateSeatMemorySpecialPosition(1);
            else if (propInt(rec + 0x1ec) == 1)
                m_listener->updateSeatMemorySpecialPosition(2);
            else if (propInt(rec + 0x1d8) == 1)
                m_listener->updateSeatMemorySpecialPosition(3);
            else
                m_listener->updateSeatMemorySpecialPosition(0);
        }
    }
}
