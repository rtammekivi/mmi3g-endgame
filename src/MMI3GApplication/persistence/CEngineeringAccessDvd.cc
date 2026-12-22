/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CHBDebugClientC2Ev=0x08075388 _ZN14CHBDebugClientD2Ev=0x080753b4 _ZN18CEngineeringAccessC2EP19CSPHPersistenceStub=0x08953b10 _ZN18CEngineeringAccessD2Ev=0x08953a78 _ZN20CMediaPlayerListenerC2Ev=0x09186924 _ZN20CMediaPlayerListenerD2Ev=0x09186948 _ZN17CKeyPanelListenerC2Ev=0x087087dc _ZN17CKeyPanelListenerD2Ev=0x08708800 _ZN20CMmePlaybackListenerC2Ev=0x08463170 _ZN20CMmePlaybackListenerD2Ev=0x08463194 _ZN18CMmeDeviceListenerC2Ev=0x084666e0 _ZN18CMmeDeviceListenerD2Ev=0x08466704 _ZN17CDvdDriveListenerC2Ev=0x0844d5b4 _ZN17CDvdDriveListenerD2Ev=0x0844d5d8 _ZN16CDvdZoneListenerC2Ev=0x08459970 _ZN16CDvdZoneListenerD2Ev=0x08459994 _ZN18CDvdPlayerListenerC2Ev=0x091892fc _ZN18CDvdPlayerListenerD2Ev=0x09189320 _ZN16CDvdTestListenerC2Ev=0x090809bc _ZN16CDvdTestListenerD2Ev=0x090809e0 _ZN21CHmiDiagnosisListenerC2Ev=0x09178484 _ZN21CHmiDiagnosisListenerD2Ev=0x091784a8 _ZN21CEngineeringAccessDvdC1EP19CSPHPersistenceStub=0x08926f44 _ZN21CEngineeringAccessDvdD1Ev=0x08927664 _ZN21CEngineeringAccessDvdD0Ev=0x08927400 _ZTV21CEngineeringAccessDvd=0x096d2334 _ZdlPv=0x0807e414 */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiDvdConstructor __asm__("d_09d04450");
extern const char sMediaPlayerName[] __asm__("s_096d2464");
extern const char sKeyPanelName[] __asm__("s_096d2478");
extern const char sMmeZoneName[] __asm__("s_096d2488");
extern const char sMmeDeviceName[] __asm__("s_096d2498");
extern const char sDriveName[] __asm__("s_096d24a4");
extern const char sDvdTestName[] __asm__("s_096d24b4");
extern const char sHmiDiagnosisName[] __asm__("s_096d24c0");
extern const char sSourceFile[] __asm__("s_096d251c");
extern const char sMediaPlayerNull[] __asm__("s_096d24cc");
extern const char sKeyPanelNull[] __asm__("s_096d2540");
extern const char sMmePlaybackNull[] __asm__("s_096d2590");
extern const char sMmeDeviceNull[] __asm__("s_096d25e4");
extern const char sDriveNull[] __asm__("s_096d2630");
extern const char sDvdZoneNull[] __asm__("s_096d267c");
extern const char sPlayerNull[] __asm__("s_096d26cc");
extern const char sTestNull[] __asm__("s_096d2724");
extern const char sDiagnosisNull[] __asm__("s_096d2778");
extern const CHBTraceInfo tiDvdWriteInt __asm__("d_09d04474");
extern const char sWriteInt[] __asm__("s_096d27d0");
extern const char sRegionActual[] __asm__("s_096d280c");
extern const char sRegionStored[] __asm__("s_096d2838");
extern const char sDeleteCounter[] __asm__("s_096d2864");
extern const char sDeleteParental[] __asm__("s_096d2898");
extern const char sReadingTest[] __asm__("s_096d28c4");
extern const char sStopTest[] __asm__("s_096d28e8");
extern const char sStartTest[] __asm__("s_096d28f8");
extern const char sNoTestAction[] __asm__("s_096d2908");
extern const char sResetTemperature[] __asm__("s_096d292c");
extern const char sResetPassword[] __asm__("s_096d2960");
extern const char sInvalidKey[] __asm__("s_096d2988");
extern const CHBTraceInfo tiDvdWriteString __asm__("d_09d0445c");
extern const char sWriteString[] __asm__("s_096d2c5c");
extern const char sPasswordReset[] __asm__("s_096d2c98");
extern const char sDeleteParentalLevel[] __asm__("s_096d2cc0");
extern const char sInvalidStringKey[] __asm__("s_096d2cec");
extern const CHBTraceInfo tiDvdProcessEvent __asm__("d_09d04444");
extern const char sDriveError[] __asm__("s_096d2d2c");
extern const char sNoErrors[] __asm__("s_096d2d50");
extern const char sLoaderError[] __asm__("s_096d2d68");

CEngineeringAccessDvd::CEngineeringAccessDvd(CSPHPersistenceStub *stub)
    : CEngineeringAccess(stub),
      m_mediaPlayer(CMediaPlayer::getProxy(sMediaPlayerName)),
      m_keyPanel(CKeyPanel::getProxy(sKeyPanelName)),
      m_playback(CMmePlayback::getProxy(sMmeZoneName)),
      m_mmeDevice(CMmeDevice::getProxy(sMmeDeviceName)),
      m_drive(CDvdDrive::getProxy(sDriveName)),
      m_dvdZone(CDvdZone::getProxy(sMmeZoneName)),
      m_player(CDvdPlayer::getProxy(sMediaPlayerName)),
      m_testClient(CDvdTestClient::getProxy(sDvdTestName)),
      m_client(CHmiDiagnosis::getProxy(sHmiDiagnosisName)),
      m_flags(0)
{
    CHBTrace trace(&tiDvdConstructor);
    if (!m_mediaPlayer)
        trace.error(sMediaPlayerNull);
    if (!m_mediaPlayer)
        hbAssertFailed(115, sSourceFile);
    if (!m_keyPanel)
        trace.error(sKeyPanelNull);
    if (!m_keyPanel)
        hbAssertFailed(121, sSourceFile);
    if (!m_playback)
        trace.error(sMmePlaybackNull);
    if (!m_playback)
        hbAssertFailed(127, sSourceFile);
    if (!m_mmeDevice)
        trace.error(sMmeDeviceNull);
    if (!m_mmeDevice)
        hbAssertFailed(133, sSourceFile);
    if (!m_drive)
        trace.error(sDriveNull);
    if (!m_drive)
        hbAssertFailed(139, sSourceFile);
    if (!m_dvdZone)
        trace.error(sDvdZoneNull);
    if (!m_dvdZone)
        hbAssertFailed(145, sSourceFile);
    if (!m_player)
        trace.error(sPlayerNull);
    if (!m_player)
        hbAssertFailed(151, sSourceFile);
    if (!m_testClient)
        trace.error(sTestNull);
    if (!m_testClient)
        hbAssertFailed(157, sSourceFile);
    if (!m_client)
        trace.error(sDiagnosisNull);
    if (!m_client)
        hbAssertFailed(163, sSourceFile);
    setNotification();
}

CEngineeringAccessDvd::~CEngineeringAccessDvd()
{
    clearNotification();
    CMediaPlayer::releaseProxy(sMediaPlayerName);
    CKeyPanel::releaseProxy(sKeyPanelName);
    CMmePlayback::releaseProxy(sMmeZoneName);
    CMmeDevice::releaseProxy(sMmeDeviceName);
    CDvdDrive::releaseProxy(sDriveName);
    CDvdZone::releaseProxy(sMmeZoneName);
    CDvdPlayer::releaseProxy(sMediaPlayerName);
    CDvdTestClient::releaseProxy(sDvdTestName);
    CHmiDiagnosis::releaseProxy(sHmiDiagnosisName);
}

void CEngineeringAccessDvd::requestWriteInt(const long long &key, const int &value)
{
    CHBTrace trace(&tiDvdWriteInt);
    trace.info(sWriteInt, key);
    switch (key) {
    case 0x160010:
        trace.info(sRegionActual, value);
        if (value <= 8) {
            m_player->setRegionCode(value, 0);
            m_result = 0;
        } else {
            m_result = 4;
        }
        m_stub->responseWriteInt(1, key, m_result);
        break;
    case 0x160011:
        trace.info(sRegionStored, value);
        if (value <= 8) {
            m_player->setRegionCode(value, 1);
            m_result = 0;
        } else {
            m_result = 4;
        }
        m_stub->responseWriteInt(1, key, m_result);
        break;
    case 0x160012:
        trace.info(sDeleteCounter, value);
        if (value == 1) {
            m_player->deleteRegionCounter(1);
            m_result = 0;
        } else {
            m_result = 4;
        }
        m_stub->responseWriteInt(1, key, m_result);
        break;
    case 0x160013:
        trace.info(sDeleteParental);
        m_client->deleteParentalLevel();
        m_result = 0;
        m_stub->responseWriteInt(1, key, m_result);
        break;
    case 0x160014:
        trace.info(sReadingTest, value);
        if (value == 1) {
            trace.info(sStopTest);
            m_testClient->stop(this);
        } else if (value == 2 || value == 3) {
            trace.info(sStartTest);
            m_testClient->start(this, value);
            m_stub->responseWriteInt(1, key, 0);
        } else {
            trace.info(sNoTestAction, value);
            m_stub->responseWriteInt(1, key, 4);
        }
        break;
    case 0x160021:
        trace.info(sResetTemperature, value);
        if (value == 1) {
            m_player->resetMaxTemperature();
            m_result = 0;
        } else {
            m_result = 4;
        }
        m_stub->responseWriteInt(1, key, m_result);
        break;
    case 0x160022:
        trace.info(sResetPassword);
        m_client->resetPassword();
        m_result = 0;
        m_stub->responseWriteInt(1, key, m_result);
        break;
    default:
        trace.info(sInvalidKey);
        m_stub->responseWriteInt(1, key, 2);
        break;
    }
}

void CEngineeringAccessDvd::requestWriteString(const long long &key, const CHBString &text)
{
    CHBTrace trace(&tiDvdWriteString);
    trace.info(sWriteString, key);
    switch (key) {
    case 0x160022:
        trace.info(sPasswordReset);
        m_client->resetPassword();
        m_result = 0;
        m_stub->responseWriteString(1, key, m_result);
        break;
    case 0x160013:
        trace.info(sDeleteParentalLevel);
        m_client->deleteParentalLevel();
        m_result = 0;
        m_stub->responseWriteString(1, key, m_result);
        break;
    default:
        trace.info(sInvalidStringKey);
        m_stub->responseWriteString(1, key, 2);
        break;
    }
}

void CEngineeringAccessDvd::processDriveEvent(const SEngineeringEvent &event)
{
    switch (event.m_code) {
    case 1:
        if ((m_flags & 1) && m_drive->driveError()) {
            CHBTrace trace(&tiDvdProcessEvent);
            trace.info(sDriveError);
            m_stub->responseReadInt(1, 0x160018, -1, 4);
            m_flags &= ~1;
        }
        break;
    case 0xc0000000: {
        int value = 0;
        if (m_flags & 1) {
            CHBTrace trace(&tiDvdProcessEvent);
            m_flags &= ~1;
            if (m_drive->loaderState() == 8) {
                trace.info(sNoErrors);
                m_result = 0;
            } else {
                trace.info(sLoaderError);
                value = -1;
                m_result = 4;
            }
            m_stub->responseReadInt(1, 0x160018, value, m_result);
        }
        break;
    }
    }
}
