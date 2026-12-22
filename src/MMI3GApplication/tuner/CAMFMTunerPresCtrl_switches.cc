/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN10SStationHDC1Ev=0x08f6c558 _ZN10SStationHDD1Ev=0x08f6c570 */
#include "CAMFMTunerPresCtrl.h"

extern const CHBTraceInfo traceSwitchAF __asm__("d_09cfac28");
extern const CHBTraceInfo traceSwitchREG __asm__("d_09cfac1c");
extern const CHBTraceInfo traceSwitchLinkingDevice __asm__("d_09cfac10");
extern const CHBTraceInfo traceAbortAnnouncement __asm__("d_09cfabf8");
extern const CHBTraceInfo traceSwitchAnnouncement __asm__("d_09cfabec");
extern const char sOFF[] __asm__("s_0962c730");
extern const char sON[] __asm__("s_0962c734");
extern const char sRequestSwitchAFAF[] __asm__("s_0962c738");
extern const char sRequestSwitchREGREG[] __asm__("s_0962c75c");
extern const char sAUTO[] __asm__("s_0962c754");
extern const char sUNDEFINED[] __asm__("s_0962c5d4");
extern const char sRequestSwitchLinkingDeviceUsage[] __asm__("s_0962c794");
extern const char sAvailable[] __asm__("s_0962c778");
extern const char sUsed[] __asm__("s_0962c784");
extern const char sUnknown[] __asm__("s_0962c78c");
extern const char sRequestAbortAnnouncementAbortTA[] __asm__("s_0962cd5c");
extern const char sRequestAbortAnnouncementAbortPTY31[] __asm__("s_0962cd80");
extern const char sRequestSwitchAnnouncementTPPTY31[] __asm__("s_0962cda8");

static inline const char *onOff(int on)
{
    return !on ? sOFF : sON;
}

void CAMFMTunerPresCtrl::requestSwitchAF(const int &on)
{
    CHBTrace trace(&traceSwitchAF);
    trace.info(sRequestSwitchAFAF, onOff(on));
    m_tuner->requestSwitchAF(on ^ 1);
}

void CAMFMTunerPresCtrl::requestSwitchREG(const int &mode)
{
    CHBTrace trace(&traceSwitchREG);
    trace.info(sRequestSwitchREGREG,
               mode == 1 ? sON : mode == 2 ? sOFF : mode == 3 ? sAUTO : sUNDEFINED);
    switch (mode) {
    case 1:
        m_tuner->requestSwitchREG(2);
        break;
    case 2:
        m_tuner->requestSwitchREG(1);
        break;
    case 3:
        m_tuner->requestSwitchREG(3);
        break;
    }
}

void CAMFMTunerPresCtrl::requestSwitchLinkingDeviceUsage(const int &usage)
{
    CHBTrace trace(&traceSwitchLinkingDevice);
    trace.info(sRequestSwitchLinkingDeviceUsage,
               usage == 1 ? sAvailable : usage == 2 ? sUsed : sUnknown);
    m_linkingDevice = usage != 1;
    m_linkingDeviceUsage = usage;
    m_tuner->requestLinkingDevice(m_linkingDevice);
    setLinkingDevice(m_linkingDevice);
}

void CAMFMTunerPresCtrl::requestAbortAnnouncement(const int &announcement)
{
    CHBTrace trace(&traceAbortAnnouncement);
    if (announcement == 2) {
        trace.info(sRequestAbortAnnouncementAbortTA);
        m_tuner->requestAbortAnnouncement(1);
    } else if (announcement == 3) {
        trace.info(sRequestAbortAnnouncementAbortPTY31);
        m_tuner->requestAbortAnnouncement(2);
    }
}

void CAMFMTunerPresCtrl::requestSwitchAnnouncement(const unsigned char &mask)
{
    CHBTrace trace(&traceSwitchAnnouncement);
    trace.info(sRequestSwitchAnnouncementTPPTY31, (mask & 1) == 0 ? sOFF : sON,
               (mask & 2) == 0 ? sOFF : sON);
    m_tuner->requestSwitchAnnouncement(mask);
}

void CAMFMTunerPresCtrl::requestLoadGeneralData()
{
    responseLoadGeneralData(CHBString(m_persistencyName));
}
