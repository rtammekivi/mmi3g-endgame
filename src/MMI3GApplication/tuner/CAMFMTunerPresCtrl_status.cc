/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN10SStationHDC1Ev=0x08f6c558 _ZN10SStationHDD1Ev=0x08f6c570 */
#include "CAMFMTunerPresCtrl.h"

extern const CHBTraceInfo traceRadioText __asm__("d_09cfaafc");
extern const CHBTraceInfo traceEngineeringActive __asm__("d_09cfaab4");
extern const CHBTraceInfo traceAnnouncementStatus __asm__("d_09cfab44");
extern const CHBTraceInfo traceAnnouncementSwitch __asm__("d_09cfab08");
extern const CHBTraceInfo traceTPStatus __asm__("d_09cfaae4");
extern const CHBTraceInfo traceOccupationState __asm__("d_09cfaacc");
extern const CHBTraceInfo traceSwitchAnnouncementStatus __asm__("d_09cfab38");
extern const char sProcessRadioTextPIAB[] __asm__("s_0962d0f8");
extern const char sProcessEngineeringActiveIsActive[] __asm__("s_0962d124");
extern const char sIN[] __asm__("s_0962d11c");
extern const char sEmpty[] __asm__("s_0962d120");
extern const char sProcessAnnouncementStatusStatus[] __asm__("s_0962d14c");
extern const char sProcessTPStatusTPIsAvailable[] __asm__("s_0962d1b0");
extern const char sNOT[] __asm__("s_0962d1a8");
extern const char sProcessOccupationState[] __asm__("s_0962c534");
extern const char sProcessSwicthAnnouncementStatusTPPTY31[] __asm__("s_0962d174");
extern const char sOFF[] __asm__("s_0962c730");
extern const char sON[] __asm__("s_0962c734");

void CAMFMTunerPresCtrl::processAFStatus()
{
    CSGAMFMTunerProxy *tuner = m_tuner;
    int status = tuner->afStatus;
    int afOff = tuner->afOff;
    if (status == 2)
        setAF(afOff ^ 1);
}

void CAMFMTunerPresCtrl::processREGStatus()
{
    CSGAMFMTunerProxy *tuner = m_tuner;
    const int &mode = tuner->regMode;
    if (tuner->regStatus == 2) {
        switch (mode) {
        case 2:
            setREG(1);
            break;
        case 1:
            setREG(2);
            break;
        case 3:
            setREG(3);
            break;
        }
    }
}

void CAMFMTunerPresCtrl::processRadioText()
{
    CHBTrace trace(&traceRadioText);
    CSGAMFMTunerProxy *tuner = m_tuner;
    const SRadioTextParts &parts = tuner->radioText;
    if (tuner->radioTextStatus == 2) {
        CHBString text = parts.a + parts.b;
        CSPHAMFMTunerStub *stub = this;
        SRadioText &radioText = stub->radioText;
        if (trace.isEnabled(64))
            trace.debug(sProcessRadioTextPIAB, m_currentPi, text.c_str());
        radioText.pi = m_currentPi;
        radioText.text = text;
        stub->notifyChanged(0xc0000007);
    }
}

void CAMFMTunerPresCtrl::processEngineeringActive()
{
    CHBTrace trace(&traceEngineeringActive);
    CSGAMFMTunerEngineeringProxy *engineering = m_engineering;
    int status = engineering->activeStatus;
    const int &active = engineering->active;
    if (status == 2) {
        m_engineeringActive = active;
        trace.info(sProcessEngineeringActiveIsActive, m_engineeringActive == 0 ? sIN : sEmpty);
        CSPHAMFMTunerEngineeringStub *stub = this;
        if (stub->backgroundTuner != 1) {
            stub->diagData.clear();
            stub->notifyEngineeringChanged(0xc000000d);
        }
    }
}

void CAMFMTunerPresCtrl::processAnnouncementStatus()
{
    CHBTrace trace(&traceAnnouncementStatus);
    int status = m_tuner->announcementStatus;
    trace.info(sProcessAnnouncementStatusStatus, status);
    if ((status & 2) > 0)
        setAnnouncementStatus(3);
    else if ((status & 1) > 0)
        setAnnouncementStatus(2);
    else
        setAnnouncementStatus(1);
}

void CAMFMTunerPresCtrl::processAnnouncementSwitch()
{
    CHBTrace trace(&traceAnnouncementSwitch);
    CSGAMFMTunerProxy *tuner = m_tuner;
    const int &mask = tuner->announcementSwitch;
    if (tuner->announcementSwitchStatus == 2)
        setAnnouncementSwitch(mask);
}

void CAMFMTunerPresCtrl::processTPStatus()
{
    CHBTrace trace(&traceTPStatus);
    CSGAMFMTunerProxy *tuner = m_tuner;
    int status = tuner->tpStatus;
    int available = tuner->tpAvailable;
    if (status == 2) {
        trace.info(sProcessTPStatusTPIsAvailable, available == 2 ? sEmpty : sNOT);
        setTPAvailable(available == 2);
    }
}

void CAMFMTunerPresCtrl::processOccupationState()
{
    CHBTrace trace(&traceOccupationState);
    int state = 0;
    CSGAMFMTunerProxy *tuner = m_tuner;
    int status = tuner->occupationStatus;
    unsigned short occupation = tuner->occupation;
    if (status == 2) {
        if ((occupation & 1) > 0)
            state |= 2;
        if ((occupation & 2) > 0)
            state |= 8;
        if ((occupation & 4) > 0)
            state |= 4;
        if ((occupation & 8) > 0)
            state |= 32;
        if (m_followingMasterActive == 1)
            state |= 1;
        trace.info(sProcessOccupationState, occupation, state);
        setOccupation(state);
    }
}

void CAMFMTunerPresCtrl::processSwitchAnnouncementStatus()
{
    CHBTrace trace(&traceSwitchAnnouncementStatus);
    int mask = m_tuner->announcementMask;
    trace.info(sProcessSwicthAnnouncementStatusTPPTY31, (mask & 1) == 0 ? sOFF : sON,
               (mask & 2) == 0 ? sOFF : sON);
    setAnnouncementMask(mask);
}
