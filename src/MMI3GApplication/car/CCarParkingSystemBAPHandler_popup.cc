/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

int resolveParking(int handle) __asm__("FUN_091e44b6");
int propByte(const void *element) __asm__("FUN_0809d03c");

class CCarParkingSystemBAPHandler {
public:
    int needsPopupSwitch(const int &v) __asm__("FUN_0886f0b8");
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
