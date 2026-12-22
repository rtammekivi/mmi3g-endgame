/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN19CDeviceConnectedJobC1EP23CProfileManagerPresCtrlRK9CHBStringS3_S3_=0x08890af4 _ZN19CDeviceConnectedJobC1EP23CProfileManagerPresCtrlRK9CHBStringS4_S4_=0x08890af4 _ZN22CDeviceDisconnectedJobC1EP23CProfileManagerPresCtrl=0x08890ba4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 */
#include "CProfileManagerPresCtrl.h"

extern const CHBTraceInfo traceFinalizeDeviceConnectedResult __asm__("d_09cffaa8");
extern const CHBTraceInfo traceFinalizeDeviceReconnect __asm__("d_09cffb5c");
extern const CHBTraceInfo traceFinalizeNewDeviceConnected __asm__("d_09cffacc");
extern const CHBTraceInfo traceSwitchToProfileAfterCreate __asm__("d_09cffd0c");
extern const CHBTraceInfo traceSwitchToExistingProfile __asm__("d_09cffa3c");
extern const CHBTraceInfo traceRequestDeviceConnected __asm__("d_09cffdb4");
extern const CHBTraceInfo traceRequestDeviceDisconnected __asm__("d_09cffd9c");
extern const CHBTraceInfo traceProcessDeviceDisconnected __asm__("d_09cffab4");
extern const CHBTraceInfo traceDeviceConnectedViewChanged __asm__("d_09cffad8");
extern const char s_0968a778[];
extern const char s_0968a6c0[];
extern const char s_0968a6c4[];
extern const char s_0968a7d4[];
extern const char s_0968a804[];
extern const char s_0968a824[];
extern const char s_0968a854[];
extern const char s_0968a480[];
extern const char s_0968ad78[];
extern const char s_0968ad38[];
extern const char s_0968af30[];
extern const char s_0968b2ec[];
extern const char s_0968b2f4[];
extern const char s_0968b308[];
extern const char s_0968b31c[];
extern const char s_0968b330[];

extern const CProfileManagerPresCtrl::Callback createProfileCallback __asm__("d_0968a880");
extern const CProfileManagerPresCtrl::Callback switchToExistingProfileCallback __asm__("d_0968b350");

class CDeviceConnectedJob : public CProfileManagerJob {
public:
    CDeviceConnectedJob(CProfileManagerPresCtrl *presCtrl, const CHBString &address, const CHBString &imsi, const CHBString &name);

private:
    int m_4[5];
};

class CDeviceDisconnectedJob : public CProfileManagerJob {
public:
    CDeviceDisconnectedJob(CProfileManagerPresCtrl *presCtrl);

private:
    int m_4[2];
};

void CProfileManagerPresCtrl::finalizeDeviceConnectedResult(const int &result, const unsigned &simIdNew,
                                                            const unsigned &meIdNew, const unsigned &simIdOld,
                                                            const unsigned &meIdOld)
{
    CHBTrace trace(&traceFinalizeDeviceConnectedResult);
    trace.info(s_0968a778,
               result == 0 ? s_0968a6c0 : s_0968a6c4, simIdNew, meIdNew, simIdOld, meIdOld);
    deviceConnectedResult(0, simIdNew, meIdNew, simIdOld, meIdOld);
}

void CProfileManagerPresCtrl::finalizeDeviceReconnect(const unsigned &profile, const CHBString &name,
                                                      const int &error)
{
    CHBTrace trace(&traceFinalizeDeviceReconnect);
    trace.info(s_0968a7d4, profile);
    deviceReconnect(profile, s_0968a804, -1);
    m_jobs.finish();
}

void CProfileManagerPresCtrl::reconnectDevice()
{
    finalizeDeviceReconnect(toProfileNumber(m_profileId), s_0968a804, -1);
}

void CProfileManagerPresCtrl::finalizeNewDeviceConnected(const CHBString &name)
{
    CHBTrace trace(&traceFinalizeNewDeviceConnected);
    if (listening() != 0) {
        if (trace.isEnabled(64))
            trace.debug(s_0968a824, name.c_str());
        newDeviceConnected(m_name);
        m_newDevicePending = 0;
    } else {
        m_newDevicePending = 1;
    }
    m_jobs.finish();
}

void CProfileManagerPresCtrl::switchToProfileAfterCreate()
{
    CHBTrace trace(&traceSwitchToProfileAfterCreate);
    unsigned number = toProfileNumber(m_profileId);
    trace.info(s_0968a854, number);
    setHomeProfile(number);
    m_handler->cmdSetView(m_profileId, 0);
}

void CProfileManagerPresCtrl::tidyOutStorages(Callback next)
{
    if (m_afterTidyOutStorages)
        assertionFailed(2819, s_0968a480);
    m_afterTidyOutStorages = next;
    m_handler->cmdTidyOutStorages();
}

void CProfileManagerPresCtrl::afterStorageCreated()
{
    if (m_profileId == 2)
        tidyOutStorages(createProfileCallback);
    else
        createProfile();
}

void CProfileManagerPresCtrl::switchToExistingProfile()
{
    CHBTrace trace(&traceSwitchToExistingProfile);
    trace.info(s_0968ad78, toProfileNumber(m_profileId));
    setHomeProfile(toProfileNumber(m_profileId));
    m_handler->cmdSetView(m_profileId, 1);
}

void CProfileManagerPresCtrl::requestDeviceConnected(const CHBString &address, const CHBString &imsi,
                                                     const CHBString &name)
{
    CHBTrace trace(&traceRequestDeviceConnected);
    if (trace.isEnabled(64))
        trace.debug(s_0968ad38, address.c_str(), imsi.c_str(),
                    name.c_str());
    m_jobs.add(new CDeviceConnectedJob(this, address, imsi, name));
}

void CProfileManagerPresCtrl::requestDeviceDisconnected()
{
    CHBTrace trace(&traceRequestDeviceDisconnected);
    trace.info(s_0968af30);
    setConnected(0);
    setDownloadActive(0);
    m_newDevicePending = 0;
    if (m_connectPending == 1) {
        m_connectPending = 0;
        finalizeDeviceConnectedResult(2, 0, 0, 0, 0);
    }
    m_jobs.add(new CDeviceDisconnectedJob(this));
}

void CProfileManagerPresCtrl::processDeviceDisconnected()
{
    CHBTrace trace(&traceProcessDeviceDisconnected);
    m_previousProfileId = m_profileId;
    m_profileId = 1;
    unsigned number = toProfileNumber(m_profileId);
    trace.info(s_0968a854, number);
    setHomeProfile(number);
    m_handler->cmdSetView(m_profileId, 2);
}

void CProfileManagerPresCtrl::deviceConnectedViewChanged()
{
    CHBTrace trace(&traceDeviceConnectedViewChanged);
    m_oldSimStorageId = 0;
    m_oldMeStorageId = 0;
    m_simStorageId = 0;
    m_meStorageId = 0;
    if (m_deviceView->status() != 0) {
        m_previousProfileId = m_profileId;
        m_profileId = columnNumber(m_deviceView, s_0968b2ec);
        m_locStorageId = columnNumber(m_deviceView, s_0968b2f4);
        m_oldSimStorageId = columnNumber(m_deviceView, s_0968b308);
        m_oldMeStorageId = columnNumber(m_deviceView, s_0968b31c);
        m_deviceView->release();
        m_deviceView = 0;
        trace.info(s_0968b330, m_profileId);
        if (m_profileId == 2 && m_name != m_profileInfos[0].m_name) {
            m_afterSetName = switchToExistingProfileCallback;
            m_handler->cmdSetName(m_profileId, m_name);
        } else {
            switchToExistingProfile();
        }
    } else {
        m_deviceView->release();
        m_deviceView = 0;
        finalizeNewDeviceConnected(m_name);
    }
}
