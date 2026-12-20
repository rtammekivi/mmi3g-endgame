/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceRvcReset __asm__("d_09cfee5c");
extern const char sRvcResetStatus[] __asm__("s_0967a4f0");
extern const char sRvcResetYes[] __asm__("s_0967a520");
extern const char sRvcResetNo[] __asm__("s_0967a56c");
extern const CHBTraceInfo traceCancelPopup __asm__("d_09cfeeec");
extern const char sCancelPopupName[] __asm__("s_0967a900");
extern const char sCancelPopupInfo[] __asm__("s_0967a918");
extern const CHBTraceInfo traceShowPopup __asm__("d_09cfeef8");
extern const char sShowPopupName[] __asm__("s_0967a93c");
extern const char sShowPopupInfo[] __asm__("s_0967a954");
extern int popupFlag __asm__("d_09a3bb64");

int resolveParking(int handle) __asm__("FUN_091e44b6");
int resolveRvc(int handle) __asm__("FUN_091e44de");
int propByte(const void *element) __asm__("FUN_0809d03c");
int isParkAidOn(void *cdef) __asm__("FUN_0886cc10");

class CCarParkingSystemBAPHandler {
public:
    int isChimeReady() __asm__("FUN_0886ead4") __attribute__((pure));
    int isChimeAvailable() __asm__("FUN_0886eae8");
    int needsPopupSwitch(const int &v) __asm__("FUN_0886f0b8");
    void sendChime(const unsigned char &v) __asm__("FUN_0886f10c");
    int rvcNeedsTriggerAfterReset() __asm__("FUN_0886f194");
    void showRvcPopup(const unsigned char &v) __asm__("FUN_0886f24c");
    void triggerDisplay(const unsigned char &v) __asm__("FUN_0886f2d4");
    int checkA_(const int &v) __asm__("FUN_0886f368");
    int checkC_(const int &v) __asm__("FUN_0886f3fc");
    int checkD_(const int &v) __asm__("FUN_0886f460");
    void cancelChime(const unsigned char &v) __asm__("FUN_0886f4c4");
    void hideChime(const unsigned char &v) __asm__("FUN_0886f54c");
    int checkE() __asm__("FUN_0886f5d4");
    void sendClampState(const int &state) __asm__("FUN_088701fc");
    void switchPopupView(const int &v) __asm__("FUN_08870284");
    int askChime_(const int &v) __asm__("FUN_0887038c");
    void logPopup(int set, const char *where, int status) __asm__("FUN_08872378");
    void sendCancelPopup(int a, const int &v) __asm__("FUN_08870524");
    void sendShowPopup(const int &v) __asm__("FUN_088706b0");

    inline int checkA(int v) { return checkA_(v); }
    inline int askChime(int v) { return askChime_(v); }
    inline int checkC(int v) { return checkC_(v); }
    inline int checkD(int v) { return checkD_(v); }
    inline int needRvc() { return askChime(2) || rvcNeedsTriggerAfterReset(); }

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

void CCarParkingSystemBAPHandler::sendCancelPopup(int a, const int &v)
{
    CHBTrace trace(&traceCancelPopup);
    logPopup(0, sCancelPopupName, statusReceived);
    trace.info(sCancelPopupInfo, v);
    if (enabled != 1)
        goto end;
    currentPopup = 0;
    if (isChimeReady() && (checkA(1) || askChime(1) || checkC(1) || checkD(1))) {
        cancelChime(1);
        displayStatus = 0;
        popupFlag = 0;
        if (isChimeAvailable()) {
            hideChime(1);
            return;
        }
    }
    if (isChimeAvailable() && (checkA(2) || askChime(2) || checkC(2) || checkD(2) || checkE())) {
        hideChime(2);
        displayStatus = 0;
        popupFlag = 0;
    }
end:;
}

void CCarParkingSystemBAPHandler::sendShowPopup(const int &v)
{
    CHBTrace trace(&traceShowPopup);
    logPopup(0, sShowPopupName, statusReceived);
    currentPopup = v;
    if (enabled == 1 && (isChimeReady() || isChimeAvailable())) {
        trace.info(sShowPopupInfo, v, displayStatus);
        if (!displayStatus) {
            triggerDisplay(1);
        } else {
            if (v == 4 || v == 5)
                return;
            if (needsPopupSwitch(v))
                switchPopupView(v);
            if (isChimeReady()) {
                if (v == 1) {
                    if (askChime(1))
                        sendChime(2);
                    displayStatus = 1;
                }
            }
            if (isChimeAvailable()) {
                if (v == 2) {
                    if (askChime(2) || rvcNeedsTriggerAfterReset())
                        showRvcPopup(1);
                }
                if (v == 3) {
                    if (askChime(1))
                        sendChime(3);
                    if (needRvc() && !isParkAidOn(cdef))
                        showRvcPopup(2);
                }
                displayStatus = 1;
            }
        }
    }
}
