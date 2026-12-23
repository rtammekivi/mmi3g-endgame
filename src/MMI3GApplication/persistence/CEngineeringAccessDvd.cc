/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CHBDebugClientC2Ev=0x08075388 _ZN14CHBDebugClientD2Ev=0x080753b4 _ZN18CEngineeringAccessC2EP19CSPHPersistenceStub=0x08953b10 _ZN18CEngineeringAccessD2Ev=0x08953a78 _ZN20CMediaPlayerListenerC2Ev=0x09186924 _ZN20CMediaPlayerListenerD2Ev=0x09186948 _ZN17CKeyPanelListenerC2Ev=0x087087dc _ZN17CKeyPanelListenerD2Ev=0x08708800 _ZN20CMmePlaybackListenerC2Ev=0x08463170 _ZN20CMmePlaybackListenerD2Ev=0x08463194 _ZN18CMmeDeviceListenerC2Ev=0x084666e0 _ZN18CMmeDeviceListenerD2Ev=0x08466704 _ZN17CDvdDriveListenerC2Ev=0x0844d5b4 _ZN17CDvdDriveListenerD2Ev=0x0844d5d8 _ZN16CDvdZoneListenerC2Ev=0x08459970 _ZN16CDvdZoneListenerD2Ev=0x08459994 _ZN18CDvdPlayerListenerC2Ev=0x091892fc _ZN18CDvdPlayerListenerD2Ev=0x09189320 _ZN16CDvdTestListenerC2Ev=0x090809bc _ZN16CDvdTestListenerD2Ev=0x090809e0 _ZN21CHmiDiagnosisListenerC2Ev=0x09178484 _ZN21CHmiDiagnosisListenerD2Ev=0x091784a8 _ZN21CEngineeringAccessDvdC1EP19CSPHPersistenceStub=0x08926f44 _ZN21CEngineeringAccessDvdD1Ev=0x08927664 _ZN21CEngineeringAccessDvdD0Ev=0x08927400 _ZTV21CEngineeringAccessDvd=0x096d2334 _ZdlPv=0x0807e414 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN16CMediaIdentifierC1Ev=0x091825b2 _ZN16CMediaIdentifierD1Ev=0x091825ec _ZN14CMediaTypeListC1Ev=0x0879d8ac _ZN14CMediaTypeListD1Ev=0x0879d8cc _ZN16CMediaDeviceListC1Ev=0x0879d568 _ZN16CMediaDeviceListD1Ev=0x08776dc0 _ZN15CSlotStatusListC1ERKS_=0x0844bac8 _ZN15CSlotStatusListD1Ev=0x0844b764 _ZN16CParentalCountryC1ERKS_=0x08457404 */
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

bool operator==(const CHBString &text, const CHBString &other) __asm__("FUN_0806d7e8");
int findMediaType(const long long &device, const CMediaTypeList &types) __asm__("FUN_08928188");
int discTypeOf(int mediaType) __asm__("FUN_08927b74");

extern const CHBTraceInfo traceReadInt __asm__("d_09d04468");
extern const char textRequest[] __asm__("s_096d3038");
extern const char textRegionChanges[] __asm__("s_096d3070");
extern const char textRegionChangesValue[] __asm__("s_096d3090");
extern const char textRegionChangesInvalid[] __asm__("s_096d30b4");
extern const char textDiscRegionCode[] __asm__("s_096d30e4");
extern const char textDiscRegionCodeValue[] __asm__("s_096d3120");
extern const char textDiscRegionCodeDefault[] __asm__("s_096d3144");
extern const char textDiscRegionCodeInvalid[] __asm__("s_096d318c");
extern const char textParentalStatus[] __asm__("s_096d31e8");
extern const char textParentalStatusOk[] __asm__("s_096d31f4");
extern const char textParentalStatusInvalid[] __asm__("s_096d3224");
extern const char textEjectKeyState[] __asm__("s_096d326c");
extern const char textEjectKeyArrived[] __asm__("s_096d32a8");
extern const char textEjectKeyReleased[] __asm__("s_096d32c4");
extern const char textEjectKeyNotReleased[] __asm__("s_096d3304");
extern const char textEjectKeyInvalid[] __asm__("s_096d3348");
extern const char textInteractionStateOk[] __asm__("s_096d33a4");
extern const char textPlaybackInvalid[] __asm__("s_096d33f8");
extern const char textPlaybackReadyToPlay[] __asm__("s_096d3440");
extern const char textPlaybackPlaying[] __asm__("s_096d347c");
extern const char textPlaybackStopped[] __asm__("s_096d34b4");
extern const char textPlaybackPaused[] __asm__("s_096d34ec");
extern const char textPlaybackSeekForward[] __asm__("s_096d3520");
extern const char textPlaybackSeekBackward[] __asm__("s_096d355c");
extern const char textPlaybackDefault[] __asm__("s_096d3598");
extern const char textInteractionStateInvalid[] __asm__("s_096d35c0");
extern const char textPlaybackModeOk[] __asm__("s_096d361c");
extern const char textPlaybackModeListOk[] __asm__("s_096d3664");
extern const char textPlaybackModeListInvalid[] __asm__("s_096d36b0");
extern const char textPlaybackModeInvalid[] __asm__("s_096d3708");
extern const char textActiveMedia[] __asm__("s_096d375c");
extern const char textActiveMediaInvalid[] __asm__("s_096d3778");
extern const char textDeviceListInvalid[] __asm__("s_096d37a0");
extern const char textDiscState[] __asm__("s_096d37dc");
extern const char textSlotEmpty[] __asm__("s_096d3838");
extern const char textSlotUnknown[] __asm__("s_096d384c");
extern const char textSlotDiscIn[] __asm__("s_096d3860");
extern const char textDiscStateDefault[] __asm__("s_096d3874");
extern const char textDiscStateFailed[] __asm__("s_096d38b0");
extern const char textDriveStateOk[] __asm__("s_096d3900");
extern const char textDriveStateNormal[] __asm__("s_096d3948");
extern const char textDriveStateLoaderFailure[] __asm__("s_096d3998");
extern const char textDriveStateTemperatureHigh[] __asm__("s_096d39b8");
extern const char textSlotUnavailable[] __asm__("s_096d39dc");
extern const char textDriveStateInvalid[] __asm__("s_096d39f4");
extern const char textPickupOk[] __asm__("s_096d3a40");
extern const char textIncorrectDisc[] __asm__("s_096d3a8c");
extern const char textPickupInvalid[] __asm__("s_096d3ac0");
extern const char textDiscType[] __asm__("s_096d3b18");
extern const char textMediaTypeInvalid[] __asm__("s_096d3b70");
extern const char textDeviceIdInvalid[] __asm__("s_096d3bcc");
extern const char textDiscTypeValue[] __asm__("s_096d3c28");
extern const char textDiscTypeInvalid[] __asm__("s_096d3c84");
extern const char textAudioCodec[] __asm__("s_096d3ce0");
extern const char textAudioCodecValue[] __asm__("s_096d3cf8");
extern const char textAudioCodecValid[] __asm__("s_096d3d0c");
extern const char textRawa[] __asm__("s_096d3d34");
extern const char textM1a3[] __asm__("s_096d3d3c");
extern const char textM2ap[] __asm__("s_096d3d44");
extern const char textWmaa[] __asm__("s_096d3d4c");
extern const char textM2ac[] __asm__("s_096d3d54");
extern const char textM4ac[] __asm__("s_096d3d5c");
extern const char textRapa[] __asm__("s_096d3d64");
extern const char textAudioCodecOther[] __asm__("s_096d3d6c");
extern const char textCodecInvalid[] __asm__("s_096d3d90");
extern const char textVideoCodec[] __asm__("s_096d3db4");
extern const char textVideoCodecValue[] __asm__("s_096d3dcc");
extern const char textVideoCodecValid[] __asm__("s_096d3de0");
extern const char textMp1v[] __asm__("s_096d3e08");
extern const char textMp2v[] __asm__("s_096d3e10");
extern const char textMp4v[] __asm__("s_096d3e18");
extern const char textVideoCodecOther[] __asm__("s_096d3e20");
extern const char textTemperature[] __asm__("s_096d3e44");
extern const char textTemperatureOk[] __asm__("s_096d3e74");
extern const char textTemperatureUnknown[] __asm__("s_096d3ec0");
extern const char textTemperatureValue[] __asm__("s_096d3f04");
extern const char textTemperatureTooHigh[] __asm__("s_096d3f28");
extern const char textTemperatureTooLow[] __asm__("s_096d3f70");
extern const char textTemperatureInvalid[] __asm__("s_096d3fb8");
extern const char textTemperatureDefault[] __asm__("s_096d400c");
extern const char textMaxTemperature[] __asm__("s_096d403c");
extern const char textMaxTemperatureValue[] __asm__("s_096d4058");
extern const char textMaxTemperatureInvalid[] __asm__("s_096d4094");
extern const char textReadBlocks[] __asm__("s_096d40f0");
extern const char textReadBlocksValue[] __asm__("s_096d4110");
extern const char textDefectiveBlocks[] __asm__("s_096d412c");
extern const char textDefectiveBlocksValue[] __asm__("s_096d4150");
extern const char textMinDataRate[] __asm__("s_096d4170");
extern const char textMinDataRateValue[] __asm__("s_096d4184");
extern const char textMaxDataRate[] __asm__("s_096d41a0");
extern const char textMaxDataRateValue[] __asm__("s_096d41b4");
extern const char textAverageDataRate[] __asm__("s_096d41d0");
extern const char textAverageDataRateValue[] __asm__("s_096d41e8");
extern const char textRegionCode[] __asm__("s_096d4208");
extern const char textRegionCodeRaw[] __asm__("s_096d4220");
extern const char textRegionCodeValue[] __asm__("s_096d4238");
extern const char textRegionCodeInvalid[] __asm__("s_096d4270");
extern const char textTestStatus[] __asm__("s_096d42c4");
extern const char textTestStatusValue[] __asm__("s_096d42e0");
extern const char textTestProgress[] __asm__("s_096d42fc");
extern const char textTestProgressValue[] __asm__("s_096d4310");
extern const char textCurrentDataRate[] __asm__("s_096d4328");
extern const char textCurrentDataRateValue[] __asm__("s_096d4344");
extern const char textEject[] __asm__("s_096d4364");
extern const char textDiscInDrive[] __asm__("s_096d438c");
extern const char textDiscInDriveOk[] __asm__("s_096d43a0");
extern const char textDiscInDriveTrue[] __asm__("s_096d43e8");
extern const char textDiscInDriveFalse[] __asm__("s_096d4420");
extern const char textDiscInDriveInvalid[] __asm__("s_096d4458");
extern const char textInvalidKey[] __asm__("s_096d44a8");
extern const char textResult[] __asm__("s_096d44e4");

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

void CEngineeringAccessDvd::requestReadInt(const long long &key)
{
    CHBTrace trace(&traceReadInt);
    trace.info(textRequest, key);
    int value = 0;
    m_result = 4;
    switch (key) {
    case 0x160000:
        trace.info(textRegionChanges);
        value = 6 - m_player->getRegionChangesLeft(m_value);
        if (m_value == 2) {
            trace.info(textRegionChangesValue, value);
            m_result = 0;
        } else {
            trace.info(textRegionChangesInvalid);
            value = -1;
        }
        break;
    case 0x160001: {
        trace.info(textDiscRegionCode);
        const SPickupInformation &pickup = m_drive->getPickupInformation(m_value);
        if (m_value == 2) {
            m_result = 0;
            if (pickup.discType() == 1) {
                value = m_dvdZone->getDiscRegionCode(m_value);
                trace.info(textDiscRegionCodeValue, value);
            } else {
                trace.info(textDiscRegionCodeDefault, value);
            }
        } else {
            trace.info(textDiscRegionCodeInvalid);
            value = -1;
        }
        break;
    }
    case 0x160002: {
        trace.info(textParentalStatus);
        SParentalMode mode = m_dvdZone->getParentalMode(m_value);
        if (m_value == 2) {
            trace.info(textParentalStatusOk, mode.m_level);
            m_result = 0;
            value = mode.m_level;
        } else {
            trace.info(textParentalStatusInvalid);
            value = 0;
        }
        break;
    }
    case 0x160003: {
        const SKeyState &key = m_keyPanel->getKeyState(m_value);
        if (m_value == 2) {
            trace.info(textEjectKeyState, key.m_source, key.m_code, key.m_state);
            if (key.m_code == 0x21) {
                trace.info(textEjectKeyArrived);
                m_result = 0;
                if (key.m_state == 0) {
                    value = 0;
                    trace.info(textEjectKeyReleased, value);
                } else {
                    value = 1;
                    trace.info(textEjectKeyNotReleased, value);
                }
            }
        } else {
            trace.info(textEjectKeyInvalid);
        }
        break;
    }
    case 0x160004: {
        CMediaDeviceList devices;
        CMediaIdentifier media;
        const int &state = m_mediaPlayer->getPlaybackState(m_value);
        if (m_value == 2) {
            trace.info(textInteractionStateOk);
            m_result = 0;
            switch (state) {
            case 0:
            case 2:
                value = 0x10;
                trace.info(textPlaybackInvalid);
                break;
            case 1:
                value = 8;
                trace.info(textPlaybackReadyToPlay);
                break;
            case 3:
            case 10:
                value = 1;
                trace.info(textPlaybackPlaying);
                break;
            case 4:
                value = 2;
                trace.info(textPlaybackStopped);
                break;
            case 5:
                value = 4;
                trace.info(textPlaybackPaused);
                break;
            case 6:
            case 8:
                value = 0x20;
                trace.info(textPlaybackSeekForward);
                break;
            case 7:
            case 9:
                value = 0x40;
                trace.info(textPlaybackSeekBackward);
                break;
            default:
                trace.info(textPlaybackDefault);
                break;
            }
        } else {
            trace.info(textInteractionStateInvalid);
            m_result = 4;
        }
        if (((value != 0) & (value != 0x10)) != 0) {
            int device = m_mediaPlayer->getPlaybackDevice(m_value);
            if (m_value == 2) {
                trace.info(textPlaybackModeOk);
                const CPlaybackModeList &modes = m_mediaPlayer->getPlaybackModeList(m_value);
                if (m_value == 2) {
                    m_result = 0;
                    trace.info(textPlaybackModeListOk);
                    for (int i = 0; i < modes.size(); ++i) {
                        if (modes.at(i).m_device == device) {
                            if (modes.at(i).m_random == 2)
                                value |= 0x800;
                            if (modes.at(i).m_repeat == 1)
                                value |= 0x2000;
                        }
                    }
                } else {
                    trace.info(textPlaybackModeListInvalid);
                    m_result = 4;
                }
            } else {
                trace.info(textPlaybackModeInvalid);
                m_result = 4;
            }
        }
        devices = m_mediaPlayer->getDeviceList(m_value);
        if (m_value == 2) {
            long long active = devices.activeDevice();
            media = m_mediaPlayer->getActiveMedia(m_value);
            if (m_value == 2) {
                trace.info(textActiveMedia, (int)media.m_id);
                if (media.m_id != active)
                    value = 0;
            } else {
                value = 0;
                trace.info(textActiveMediaInvalid);
            }
        } else {
            trace.info(textDeviceListInvalid);
            m_result = 4;
            value = 0;
        }
        break;
    }
    case 0x160005: {
        trace.info(textDiscState);
        CSlotStatusList slots(m_drive->getSlotInformation(m_value));
        value = 0;
        m_result = 0;
        if (m_value == 2) {
            switch (slots.at(0)) {
            case 2:
                trace.info(textSlotEmpty);
                value = 1;
                break;
            case 0:
            case 3:
                trace.info(textSlotUnknown);
                value = 2;
                break;
            case 1:
                trace.info(textSlotDiscIn);
                value = 8;
                break;
            default:
                trace.info(textDiscStateDefault);
                break;
            }
        } else {
            trace.info(textDiscStateFailed);
            m_result = 4;
            value = -1;
        }
        if (value != 1 && value != 2) {
            const SDriveState &state = m_drive->getDriveState(m_value);
            if (m_value == 2) {
                trace.info(textDriveStateOk);
                m_result = 0;
                switch (state.m_state) {
                case 1:
                    value = 8;
                    trace.info(textDriveStateNormal);
                    break;
                case 9:
                case 10:
                    trace.info(textDriveStateLoaderFailure);
                    value = 0x10;
                    break;
                case 6:
                    trace.info(textDriveStateTemperatureHigh);
                    value = 0x40;
                    break;
                default:
                    trace.info(textDiscStateDefault);
                    trace.info(textSlotUnavailable);
                    value = 0x80;
                    break;
                }
            } else {
                trace.info(textDriveStateInvalid);
                m_result = 4;
                value = -1;
            }
            if (value == 8) {
                const SPickupInformation &pickup = m_drive->getPickupInformation(m_value);
                if (m_value == 2) {
                    trace.info(textPickupOk);
                    if (pickup.discType() == 3 || pickup.discType() == 0) {
                        trace.info(textIncorrectDisc);
                        value = 2;
                    }
                } else {
                    trace.info(textPickupInvalid);
                    m_result = 4;
                    value = -1;
                }
            }
        }
        break;
    }
    case 0x160006: {
        trace.info(textDiscType);
        CMediaDeviceList devices;
        CMediaTypeList types;
        int index = -1;
        devices = m_mediaPlayer->getDeviceList(m_value);
        if (m_value == 2) {
            long long active = devices.activeDevice();
            types = m_mediaPlayer->getMediaTypes(m_value);
            if (m_value == 2)
                index = findMediaType(active, types);
            else
                trace.info(textMediaTypeInvalid);
        } else {
            trace.info(textDeviceIdInvalid);
        }
        if (index != -1) {
            value = discTypeOf(index);
            trace.info(textDiscTypeValue, value);
            m_result = 0;
        } else {
            trace.info(textDiscTypeInvalid);
        }
        devices.clear();
        types.clear();
        break;
    }
    case 0x160007: {
        trace.info(textAudioCodec);
        CHBString codec(m_playback->getAudioCodec(m_value));
        if (trace.isEnabled(64))
            trace.debug(textAudioCodecValue, codec.text());
        if (m_value == 2) {
            if (trace.isEnabled(64))
                trace.debug(textAudioCodecValid, codec.text());
            m_result = 0;
            if (codec == textRawa) {
                value = 1;
            } else if (codec == textM1a3) {
                value = 2;
            } else if (codec == textM2ap) {
                value = 4;
            } else if (codec == textWmaa) {
                value = 8;
            } else if (codec == textM2ac) {
                value = 0x10;
            } else if (codec == textM4ac) {
                value = 0x20;
            } else if (codec == textRapa) {
                value = 0x80;
            } else {
                value = 0;
                if (trace.isEnabled(64))
                    trace.debug(textAudioCodecOther, codec.text());
            }
        } else {
            trace.info(textCodecInvalid);
            value = -1;
        }
        break;
    }
    case 0x160008: {
        trace.info(textVideoCodec);
        CHBString codec(m_playback->getVideoCodec(m_value));
        if (trace.isEnabled(64))
            trace.debug(textVideoCodecValue, codec.text());
        if (m_value == 2) {
            if (trace.isEnabled(64))
                trace.debug(textVideoCodecValid, codec.text());
            if (codec == textMp1v) {
                value = 1;
            } else if (codec == textMp2v) {
                value = 2;
            } else if (codec == textMp4v) {
                value = 4;
            } else {
                value = 0;
                if (trace.isEnabled(64))
                    trace.debug(textVideoCodecOther, codec.text());
            }
            m_result = 0;
        } else {
            trace.info(textCodecInvalid);
            value = -1;
        }
        break;
    }
    case 0x160009:
        value = m_drive->getDriveState(m_value).m_temperature;
        trace.info(textTemperature, value);
        if (m_value == 2) {
            trace.info(textTemperatureOk);
            m_result = 0;
            if (value == (int)0x80000000) {
                trace.info(textTemperatureUnknown);
                value = 0x7e;
            } else {
                value += 100;
                trace.info(textTemperatureValue, value);
                if (value > 255) {
                    trace.info(textTemperatureTooHigh);
                    value = 255;
                } else if (value < 0) {
                    trace.info(textTemperatureTooLow);
                    value = 0;
                }
            }
        } else {
            trace.info(textTemperatureInvalid);
            trace.info(textTemperatureDefault);
            value = 0x7e;
        }
        break;
    case 0x16000a:
        trace.info(textMaxTemperature);
        value = m_player->getMaxDriveTemperature(m_value) + 100;
        if (m_value == 2) {
            trace.info(textMaxTemperatureValue, value);
            m_result = 0;
        } else {
            trace.info(textMaxTemperatureInvalid);
            value = 200;
        }
        break;
    case 0x16000b:
        trace.info(textReadBlocks);
        value = m_testClient->getReadBlocks(m_value);
        if (m_value == 2)
            m_result = 0;
        else
            value = -1;
        trace.info(textReadBlocksValue, value);
        break;
    case 0x16000c:
        trace.info(textDefectiveBlocks);
        value = m_testClient->getDefectiveBlocks(m_value);
        if (m_value == 2)
            m_result = 0;
        else
            value = -1;
        trace.info(textDefectiveBlocksValue, value);
        break;
    case 0x16000d:
        trace.info(textMinDataRate);
        value = m_testClient->getMinDataRate(m_value);
        if (m_value == 2)
            m_result = 0;
        else
            value = -1;
        trace.info(textMinDataRateValue, value);
        break;
    case 0x16000e:
        trace.info(textMaxDataRate);
        value = m_testClient->getMaxDataRate(m_value);
        if (m_value == 2)
            m_result = 0;
        else
            value = -1;
        trace.info(textMaxDataRateValue, value);
        break;
    case 0x16000f:
        trace.info(textAverageDataRate);
        value = m_testClient->getAverageDataRate(m_value);
        if (m_value == 2)
            m_result = 0;
        else
            value = -1;
        trace.info(textAverageDataRateValue, value);
        break;
    case 0x160010:
        trace.info(textRegionCode);
        value = m_mmeDevice->getSystemRegionCode(m_value);
        trace.info(textRegionCodeRaw, value);
        if (m_value == 2) {
            switch (value) {
            case 0:
                value = 0;
                break;
            case 1:
                value = 1;
                break;
            case 2:
                value = 2;
                break;
            case 4:
                value = 3;
                break;
            case 8:
                value = 4;
                break;
            case 0x10:
                value = 5;
                break;
            case 0x20:
                value = 6;
                break;
            case 0x40:
                value = 7;
                break;
            case 0x80:
                value = 8;
                break;
            }
            trace.info(textRegionCodeValue, value);
            m_result = 0;
        } else {
            trace.info(textRegionCodeInvalid);
            value = -1;
        }
        break;
    case 0x160015:
        trace.info(textTestStatus);
        value = m_testClient->getStatus(m_value);
        if (m_value == 2)
            m_result = 0;
        else
            value = -1;
        trace.info(textTestStatusValue, value);
        break;
    case 0x160016:
        trace.info(textTestProgress);
        value = m_testClient->getProgress(m_value);
        if (m_value == 2)
            m_result = 0;
        else
            value = -1;
        trace.info(textTestProgressValue, value);
        break;
    case 0x160017:
        trace.info(textCurrentDataRate);
        value = m_testClient->getCurrentDataRate(m_value);
        if (m_value == 2)
            m_result = 0;
        else
            value = -1;
        trace.info(textCurrentDataRateValue, value);
        break;
    case 0x160018:
        trace.info(textEject);
        m_flags |= 1;
        m_drive->eject(-2, 1, 1);
        return;
    case 0x160020: {
        trace.info(textDiscInDrive);
        const CSlotStatusList slots(m_drive->getSlotInformation(m_value));
        if (m_value == 2) {
            trace.info(textDiscInDriveOk);
            m_result = 0;
            if (slots.at(0) == 1) {
                trace.info(textDiscInDriveTrue);
                value = 1;
            } else {
                trace.info(textDiscInDriveFalse);
                value = 0;
            }
        } else {
            trace.info(textDiscInDriveInvalid);
            value = -1;
        }
        break;
    }
    default:
        trace.info(textInvalidKey);
        m_result = 2;
        break;
    }
    trace.info(textResult, value);
    m_stub->responseReadInt(1, key, value, m_result);
}
