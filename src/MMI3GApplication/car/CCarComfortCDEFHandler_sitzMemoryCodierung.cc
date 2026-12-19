/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN22SeatmemoryCapabilitiesC1Ev=0x0914b02c _ZN22SeatmemoryCapabilitiesD1Ev=0x0914b080 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceSitzMemoryCodierung __asm__("d_09cfdd5c");
extern const char s_0966c760[];

int propInt(const void *element) __asm__("FUN_0809e6ec");
int propByte(const void *element) __asm__("FUN_0809d03c");

class SeatmemoryCapabilities {
public:
    SeatmemoryCapabilities();
    ~SeatmemoryCapabilities();

    int seatmemoryFront;
    int seatmemoryRear;
    int comfortSideView;
    int couchPosition;
    int seatSymmetry;
    int coDriverSeatSwitcher;
    int seatmemoryRearLeft;
    int seatmemoryRearRight;
};

class CCarComfortModel {
public:
    char *sitzMemoryCodierung() __asm__("FUN_091f3a2a");
};

class DSICarComfortListener {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void updateSeatmemoryCapabilities(const SeatmemoryCapabilities &caps);
};

class CCarComfortCDEFHandler {
public:
    void processStatusSitzMemoryCodierung(int error) __asm__("FUN_08851f08");

    char m_pad0[32];
    DSICarComfortListener *m_listener;
    char m_pad36[24];
    CCarComfortModel *m_model;
    char m_pad64[52];
    int m_sitzMemoryCodierungReceived;
};

void CCarComfortCDEFHandler::processStatusSitzMemoryCodierung(int error)
{
    CHBTrace trace(&traceSitzMemoryCodierung);
    if (error == 0) {
        m_sitzMemoryCodierungReceived = 1;
        if (m_listener != 0) {
            SeatmemoryCapabilities caps;
            char *rec = m_model->sitzMemoryCodierung();
            caps.coDriverSeatSwitcher = propInt(rec + 0x1e4) ? 2 : 0;
            caps.comfortSideView = propInt(rec + 0x1d0) ? 2 : 0;
            caps.couchPosition = propInt(rec + 0x1bc) ? 2 : 0;
            caps.seatSymmetry = propInt(rec + 0x1a8) ? 2 : 0;
            caps.seatmemoryFront = (unsigned char)propByte(rec + 0x1f8) ? 2 : 0;
            caps.seatmemoryRear = (unsigned char)propByte(rec + 0x210) ? 2 : 0;
            if ((unsigned char)propByte(rec + 0x228)) {
                caps.seatmemoryRearLeft = 2;
                caps.seatmemoryRearRight = 0;
            } else {
                caps.seatmemoryRearLeft = 0;
                caps.seatmemoryRearRight = 2;
            }
            trace.info(s_0966c760, caps.coDriverSeatSwitcher, caps.comfortSideView, caps.couchPosition,
                       caps.seatSymmetry, caps.seatmemoryFront, caps.seatmemoryRear, caps.seatmemoryRearLeft,
                       caps.seatmemoryRearRight);
            m_listener->updateSeatmemoryCapabilities(caps);
        }
    }
}
