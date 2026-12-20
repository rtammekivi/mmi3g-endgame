/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceRvcReset __asm__("d_09cfee5c");
extern const char sRvcResetStatus[] __asm__("s_0967a4f0");
extern const char sRvcResetYes[] __asm__("s_0967a520");
extern const char sRvcResetNo[] __asm__("s_0967a56c");

int resolveParking(int handle) __asm__("FUN_091e44b6");
int resolveRvc(int handle) __asm__("FUN_091e44de");
int propByte(const void *element) __asm__("FUN_0809d03c");

class CCarParkingSystemBAPHandler {
public:
    int needsPopupSwitch(const int &v) __asm__("FUN_0886f0b8");
    int rvcNeedsTriggerAfterReset() __asm__("FUN_0886f194");
    void sendClampState(const int &state) __asm__("FUN_088701fc");
    void switchPopupView(const int &v) __asm__("FUN_08870284");

    int pad[5];
    int enabled;
    int handle;
    int lightModel;
    int statusReceived;
    int ready;
    int displayStatus;
    void *cdef;
    int flags;
    int currentPopup;
};

static inline int isSwitchToOps(int v, int g)
{
    return (v == 2 || v == 3) && g == 1;
}

static inline int isSwitchToRvc(int v, int g)
{
    return v == 1 && g != 1;
}

int CCarParkingSystemBAPHandler::needsPopupSwitch(const int &v)
{
    int g = propByte((char *)resolveParking(handle) + 0x3b8);
    if (isSwitchToOps(v, g))
        return 1;
    return isSwitchToRvc(v, g);
}

void CCarParkingSystemBAPHandler::switchPopupView(const int &v)
{
    int g = propByte((char *)resolveParking(handle) + 0x3b8);
    if (isSwitchToOps(v, g))
        sendClampState(2);
    if (isSwitchToRvc(v, g))
        sendClampState(1);
}

int CCarParkingSystemBAPHandler::rvcNeedsTriggerAfterReset()
{
    CHBTrace trace(&traceRvcReset);
    trace.info(sRvcResetStatus, displayStatus);
    if (propByte((char *)resolveRvc(handle) + 0x2b0) == 0xff
        && propByte((char *)resolveRvc(handle) + 0x2c8) == 1
        && (currentPopup == 2 || currentPopup == 3)
        && displayStatus) {
        trace.info(sRvcResetYes, currentPopup);
        return 1;
    }
    trace.info(sRvcResetNo, currentPopup);
    return 0;
}
