/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN7CHBListIcEC1Ev=0x0835cd10 _ZN7CHBListIcED1Ev=0x0835cd58 atexit=0x0804bfac _ZN7CHBListI17CBtSignalStrengthEC1ERKS1_=0x089316b8 _ZN7CHBListI17CBtSignalStrengthED1Ev=0x08930420 _ZN7CHBListI16CBtBondedProfileEC1ERKS1_=0x089304e8 _ZN7CHBListI16CBtBondedProfileED1Ev=0x087f7518 _ZN7CHBListI9CBtDeviceEC1ERKS1_=0x087f856c _ZN7CHBListI9CBtDeviceED1Ev=0x087f7410 _ZThn100_N35CEngineeringAccessPresCtrlBluetooth12processEventERK31CSPHBtPresCtrlNotificationEvent=0x08930034 _ZThn116_N35CEngineeringAccessPresCtrlBluetooth12processEventERK30CSPHBluetoothNotificationEvent=0x089302e8 _ZThn132_N35CEngineeringAccessPresCtrlBluetooth12processEventERK29CSGBluetoothNotificationEvent=0x0893174c _ZGVZN35CEngineeringAccessPresCtrlBluetooth17requestReadBufferERKxE6buffer=0x09d04654 _ZZN35CEngineeringAccessPresCtrlBluetooth17requestReadBufferERKxE6buffer=0x09d0465c __tcf_0=0x08930404 */
#include "CEngineeringAccessPresCtrlBluetooth.h"

extern const CHBTraceInfo traceRequestReadBuffer __asm__("d_09d04630");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d04618");
extern const char sRequestReadBufferKey[] __asm__("s_096d776c");
extern const char sHwswInfo[] __asm__("s_096d77b0");
extern const char sValid[] __asm__("s_096d77bc");
extern const char sStackSwVersion[] __asm__("s_096d77c4");
extern const char sTransceiverSwVersion[] __asm__("s_096d77d8");
extern const char sTransceiverHwVersion[] __asm__("s_096d77f0");
extern const char sNoInfo[] __asm__("s_096d7808");
extern const char sAvailable[] __asm__("s_096d7810");
extern const char sA2dp1Name[] __asm__("s_096d781c");
extern const char sGetDataForA2dp1Name[] __asm__("s_096d782c");
extern const char sA2dpConnectedAudioSource[] __asm__("s_096d7848");
extern const char sA2df1NameIs[] __asm__("s_096d7868");
extern const char sA2dp2Name[] __asm__("s_096d787c");
extern const char sGetDataForA2dp2Name[] __asm__("s_096d788c");
extern const char sA2dpConnectedAudioSink[] __asm__("s_096d78a8");
extern const char sA2df2NameIs[] __asm__("s_096d78c4");
extern const char sSupplementaryBtDevName[] __asm__("s_096d78d8");
extern const char sGetDataForSupplementaryBtDevName[] __asm__("s_096d78f4");
extern const char sSupplementaryBtDevConnected[] __asm__("s_096d791c");
extern const char sSupplementaryBtDevNameIs[] __asm__("s_096d793c");
extern const char sSupplementaryBtDevBondedProfile[] __asm__("s_096d7960");
extern const char sGetDataForSupplementaryBtDevBonded[] __asm__("s_096d7988");
extern const char sTelephoneConnectedBondedProfileIs[] __asm__("s_096d79bc");
extern const char sRequestReadBufferConnectedNameProfile[] __asm__("s_096d79e8");
extern const char sGetInfoWithDataOk[] __asm__("s_096d7a14");
extern const char sUndefined[] __asm__("s_096d7a2c");
extern const char sNotInTheSwitch[] __asm__("s_096d7a38");
extern const char sRequestReadBufferDataForKeyIsNotAvailable[] __asm__("s_096d7a4c");
extern const char sRequestReadBufferDataForKeyIsAvailable[] __asm__("s_096d7abc");
extern const char sRequestReadBufferKeyIsInvalid[] __asm__("s_096d7b18");
extern const char sProccessEventForBtOnOffStoredSuccess[] __asm__("s_096d6eb8");
extern const char sProccessEventForBtOnOffStoredFailed[] __asm__("s_096d6f0c");
extern const char sProccessEventGotEventWithUpdIdDisableHFPIfNoCradle[] __asm__("s_096d6f60");
extern const char sGotEventWithUpdIdResponseGetBthsInCradleCount[] __asm__("s_096d6fc0");
extern const char sCountOfHandsetIs[] __asm__("s_096d6ff4");
extern const char sCouldnTGetCountOfBthsIn[] __asm__("s_096d700c");
extern const char sTheNumberOfConnectedHandsets[] __asm__("s_096d7034");
extern const char sTheNumberOfHandsetsInCradle[] __asm__("s_096d705c");
extern const char sStateOfAutoConnectHandset[] __asm__("s_096d7084");
extern const char sProccessEventGotEventWithUpdIdBthsAutopairing[] __asm__("s_096d70a8");
extern const char sCountOfBtHandsetsWhichHasBeen[] __asm__("s_096d711c");
extern const char sNewHandsetWasAutoConnected[] __asm__("s_096d7150");
extern const char sThereIsNoHandsetToConnect[] __asm__("s_096d7170");
extern const char sTheDataFromInterfaceIsNotAvailable[] __asm__("s_096d7190");
extern const char sGotAnUnexpectedEventInCSPHBtPresCtrlNotificationEventX[] __asm__("s_096d71d0");
extern const char sProccessEventGotEventWithUpdIdSwitchBTState[] __asm__("s_096d7210");
extern const char sMPendingRequestsBitfieldX[] __asm__("s_096d7268");
extern const char sProccessEventForBtOnOffActual[] __asm__("s_096d7288");
extern const char sProccessEventGotEventWithUpdIdPasskeyResponse[] __asm__("s_096d72d4");
extern const char sGotAnUnexpectedEventInCSPHBluetoothNotificationEventX[] __asm__("s_096d7330");
extern const char sGotEventWithUpdIdResponseGetConnectionsStatusList[] __asm__("s_096d7b68");
extern const char sGetDataForRssiOfBtDevice[] __asm__("s_096d7ba0");
extern const char sFindProfileAudioSource[] __asm__("s_096d7bc0");
extern const char sGetDataRssi[] __asm__("s_096d7bdc");
extern const char sFindProfileAudioSink[] __asm__("s_096d7bec");
extern const char sGetDataForRssi[] __asm__("s_096d7c04");
extern const char sFindProfileSupplBtDev[] __asm__("s_096d7c18");
extern const char sNoDataForRssiSendingDefaultValue[] __asm__("s_096d7c34");
extern const char sGotAnUnexpectedEventInCSGBluetoothNotificationEventX[] __asm__("s_096d7c60");

void CEngineeringAccessPresCtrlBluetooth::requestReadBuffer(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadBuffer);
    trace.info(sRequestReadBufferKey, key);
    static CHBList<char> buffer;
    hbBufferResize(&buffer, 0, 0);
    m_status = ENG_TRANSACTION_FAILED;
    switch (key) {
    case 0xf0023:
        trace.info(sHwswInfo);
        if (mSGBluetoothProxyPtr->hasStackVersions()) {
            trace.info(sValid);
            const CBtStackVersions &versions = mSGBluetoothProxyPtr->getStackVersions(m_60);
            hbBufferAppend(&buffer, sStackSwVersion);
            hbBufferAppend(&buffer, versions.m_stackSoftware);
            hbBufferAppend(&buffer, sTransceiverSwVersion);
            hbBufferAppend(&buffer, versions.m_transceiverSoftware);
            hbBufferAppend(&buffer, sTransceiverHwVersion);
            hbBufferAppend(&buffer, versions.m_transceiverHardware);
        } else {
            hbBufferAppend(&buffer, sNoInfo);
            hbBufferAppend(&buffer, sAvailable);
        }
        hbBufferTerminate(&buffer);
        break;
    case 0xf0014: {
        trace.info(sA2dp1Name);
        CHBList<CBtBondedProfile> profiles(mSPHBluetoothProxyPtr->getBondedProfiles(m_60));
        int devicesState;
        CHBList<CBtDevice> devices(mSPHBluetoothProxyPtr->getDevices(devicesState));
        if (m_60 == 2 && devicesState == 2) {
            trace.info(sGetDataForA2dp1Name);
            for (unsigned char i = 0; i < profiles.count(); ++i) {
                if (profiles[i].m_profile == BT_PROFILE_AUDIO_SOURCE && profiles[i].m_state == BT_PROFILE_CONNECTED) {
                    trace.info(sA2dpConnectedAudioSource);
                    for (unsigned char k = 0; k < devices.count(); ++k) {
                        if (profiles[i].m_address == devices[k].m_address) {
                            hbBufferAppend(&buffer, devices[k].m_name);
                            hbBufferTerminate(&buffer);
                            if (trace.isEnabled(64))
                                trace.debug(sA2df1NameIs, devices[k].m_name.c_str());
                        }
                    }
                    m_status = ENG_OK;
                }
            }
        } else {
            hbBufferAppend(&buffer, -1);
            hbBufferTerminate(&buffer);
        }
        break;
    }
    case 0xf0016: {
        trace.info(sA2dp2Name);
        CHBList<CBtBondedProfile> profiles(mSPHBluetoothProxyPtr->getBondedProfiles(m_60));
        int devicesState;
        CHBList<CBtDevice> devices(mSPHBluetoothProxyPtr->getDevices(devicesState));
        if (m_60 == 2 && devicesState == 2) {
            trace.info(sGetDataForA2dp2Name);
            for (unsigned char i = 0; i < profiles.count(); ++i) {
                if (profiles[i].m_profile == BT_PROFILE_AUDIO_SINK && profiles[i].m_state == BT_PROFILE_CONNECTED) {
                    trace.info(sA2dpConnectedAudioSink);
                    for (unsigned char k = 0; k < devices.count(); ++k) {
                        if (profiles[i].m_address == devices[k].m_address) {
                            hbBufferAppend(&buffer, devices[k].m_name);
                            hbBufferTerminate(&buffer);
                            if (trace.isEnabled(64))
                                trace.debug(sA2df2NameIs, devices[k].m_name.c_str());
                        }
                    }
                    m_status = ENG_OK;
                }
            }
        } else {
            hbBufferAppend(&buffer, -1);
            hbBufferTerminate(&buffer);
        }
        break;
    }
    case 0xf0019: {
        trace.info(sSupplementaryBtDevName);
        CHBList<CBtBondedProfile> profiles(mSPHBluetoothProxyPtr->getBondedProfiles(m_60));
        int devicesState;
        CHBList<CBtDevice> devices(mSPHBluetoothProxyPtr->getDevices(devicesState));
        if (m_60 == 2 && devicesState == 2) {
            trace.info(sGetDataForSupplementaryBtDevName);
            unsigned char i = 0;
            unsigned char k = 0;
            bool found = false;
            for (; !found && i < profiles.count(); ++i) {
                if (profiles[i].m_profile != BT_PROFILE_NONE && profiles[i].m_profile != BT_PROFILE_2
                    && profiles[i].m_profile != BT_PROFILE_4 && profiles[i].m_profile != BT_PROFILE_HANDSET
                    && profiles[i].m_profile != BT_PROFILE_AUDIO_SOURCE && profiles[i].m_profile != BT_PROFILE_AUDIO_SINK
                    && profiles[i].m_profile != BT_PROFILE_100000 && profiles[i].m_state == BT_PROFILE_CONNECTED) {
                    trace.info(sSupplementaryBtDevConnected);
                    for (; !found && k < devices.count(); ++k) {
                        if (profiles[i].m_address == devices[k].m_address) {
                            hbBufferAppend(&buffer, devices[k].m_name);
                            hbBufferTerminate(&buffer);
                            if (trace.isEnabled(64))
                                trace.debug(sSupplementaryBtDevNameIs, devices[k].m_name.c_str());
                            found = true;
                        }
                    }
                    m_status = ENG_OK;
                }
            }
        } else {
            hbBufferAppend(&buffer, -1);
            hbBufferTerminate(&buffer);
        }
        break;
    }
    case 0xf0021: {
        trace.info(sSupplementaryBtDevBondedProfile);
        CHBList<CBtBondedProfile> profiles(mSPHBluetoothProxyPtr->getBondedProfiles(m_60));
        if (m_60 == 2) {
            trace.info(sGetDataForSupplementaryBtDevBonded);
            unsigned char i = 0;
            bool found = false;
            for (; !found && i < profiles.count(); ++i) {
                if (profiles[i].m_profile != BT_PROFILE_NONE && profiles[i].m_profile != BT_PROFILE_2
                    && profiles[i].m_profile != BT_PROFILE_4 && profiles[i].m_profile != BT_PROFILE_HANDSET
                    && profiles[i].m_profile != BT_PROFILE_AUDIO_SOURCE && profiles[i].m_profile != BT_PROFILE_AUDIO_SINK
                    && profiles[i].m_profile != BT_PROFILE_100000 && profiles[i].m_state == BT_PROFILE_CONNECTED) {
                    if (trace.isEnabled(64))
                        trace.debug(sTelephoneConnectedBondedProfileIs, bondedProfileName(profiles[i].m_profile).c_str());
                    hbBufferAppend(&buffer, bondedProfileName(profiles[i].m_profile));
                    hbBufferTerminate(&buffer);
                    found = true;
                    m_status = ENG_OK;
                }
            }
        } else {
            hbBufferAppend(&buffer, -1);
            hbBufferTerminate(&buffer);
        }
        break;
    }
    case 0xf0024: {
        trace.info(sRequestReadBufferConnectedNameProfile);
        CHBList<CBtBondedProfile> profiles(mSPHBluetoothProxyPtr->getBondedProfiles(m_60));
        int devicesState;
        CHBList<CBtDevice> devices(mSPHBluetoothProxyPtr->getDevices(devicesState));
        if (m_60 == 2 && devicesState == 2) {
            trace.info(sGetInfoWithDataOk);
            for (unsigned char i = 0; i < profiles.count(); ++i) {
                if (profiles[i].m_state == BT_PROFILE_CONNECTED) {
                    for (unsigned char k = 0; k < devices.count(); ++k) {
                        if (profiles[i].m_address == devices[k].m_address)
                            hbBufferAppend(&buffer, devices[k].m_name);
                    }
                    hbBufferAppend(&buffer, bondedProfileName(profiles[i].m_profile));
                }
            }
            hbBufferTerminate(&buffer);
            m_status = ENG_OK;
        } else {
            CHBString undefined(sUndefined);
            hbBufferAppend(&buffer, undefined);
            hbBufferAppend(&buffer, undefined);
            hbBufferTerminate(&buffer);
        }
        break;
    }
    default:
        trace.info(sNotInTheSwitch);
        m_status = ENG_INVALID_KEY;
        break;
    }
    switch (m_status) {
    case ENG_TRANSACTION_FAILED:
        trace.info(sRequestReadBufferDataForKeyIsNotAvailable, key);
        break;
    case ENG_OK:
        trace.info(sRequestReadBufferDataForKeyIsAvailable, key);
        break;
    default:
        trace.info(sRequestReadBufferKeyIsInvalid, key);
        break;
    }
    m_listener->responseReadBuffer(1, key, buffer, m_status);
}

void CEngineeringAccessPresCtrlBluetooth::processEvent(const CSPHBtPresCtrlNotificationEvent &event)
{
    CHBTrace trace(&traceProcessEvent);
    switch (event.m_id) {
    case 0x80000005:
        if (m_pendingRequests.m_bits.m_onOffStored) {
            if (mSPHBtPresCtrlProxyPtr->getSwitchResult(m_60)) {
                trace.info(sProccessEventForBtOnOffStoredSuccess);
                m_listener->responseWriteInt(1, 0xf0005, ENG_OK);
            } else {
                trace.info(sProccessEventForBtOnOffStoredFailed);
                m_listener->responseWriteInt(1, 0xf0005, 6);
            }
            m_pendingRequests.m_bits.m_onOffStored = false;
        }
        break;
    case 0x80000003:
        trace.info(sProccessEventGotEventWithUpdIdDisableHFPIfNoCradle);
        m_listener->responseWriteInt(1, 0xf0022, ENG_OK);
        break;
    case 0x80000001: {
        trace.info(sGotEventWithUpdIdResponseGetBthsInCradleCount);
        int autoConnect = 0;
        int count = mSPHBtPresCtrlProxyPtr->getCount(m_60);
        if (m_60 == 2) {
            trace.info(sCountOfHandsetIs, count);
        } else {
            trace.info(sCouldnTGetCountOfBthsIn);
            count = 0;
        }
        trace.info(sTheNumberOfConnectedHandsets, m_connectedHandsets);
        trace.info(sTheNumberOfHandsetsInCradle, count);
        if (m_connectedHandsets && m_connectedHandsets >= count) {
            autoConnect = 1;
            trace.info(sStateOfAutoConnectHandset, autoConnect);
        }
        m_listener->responseReadInt(1, 0xf0010, autoConnect, ENG_OK);
        break;
    }
    case 0x80000000: {
        trace.info(sProccessEventGotEventWithUpdIdBthsAutopairing);
        int count = mSPHBtPresCtrlProxyPtr->getCount(m_60);
        trace.info(sCountOfBtHandsetsWhichHasBeen, count);
        if (m_60 == 2) {
            if (count > 0)
                trace.info(sNewHandsetWasAutoConnected);
            else
                trace.info(sThereIsNoHandsetToConnect);
            m_listener->responseWriteInt(1, 0xf0010, ENG_OK);
        } else {
            trace.info(sTheDataFromInterfaceIsNotAvailable, 0);
        }
        break;
    }
    default:
        if (trace.isEnabled(64))
            trace.debug(sGotAnUnexpectedEventInCSPHBtPresCtrlNotificationEventX, event.m_id);
        break;
    }
}

void CEngineeringAccessPresCtrlBluetooth::processEvent(const CSPHBluetoothNotificationEvent &event)
{
    CHBTrace trace(&traceProcessEvent);
    switch (event.m_id) {
    case 0x80000008:
        trace.info(sProccessEventGotEventWithUpdIdSwitchBTState);
        trace.info(sMPendingRequestsBitfieldX, m_pendingRequests.m_all);
        if (m_pendingRequests.m_bits.m_onOffActual) {
            trace.info(sProccessEventForBtOnOffActual);
            m_listener->responseWriteInt(1, 0xf0004, ENG_OK);
            m_pendingRequests.m_bits.m_onOffActual = false;
        }
        break;
    case 0x80000000:
        trace.info(sProccessEventGotEventWithUpdIdPasskeyResponse);
        m_listener->responseWriteString(1, 0xf0008, ENG_OK);
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(sGotAnUnexpectedEventInCSPHBluetoothNotificationEventX, event.m_id);
        break;
    }
}

void CEngineeringAccessPresCtrlBluetooth::processEvent(const CSGBluetoothNotificationEvent &event)
{
    CHBTrace trace(&traceProcessEvent);
    switch (event.m_id) {
    case 0x80000011: {
        trace.info(sGotEventWithUpdIdResponseGetConnectionsStatusList);
        CHBList<CBtSignalStrength> strengths(mSGBluetoothProxyPtr->getSignalStrengths(m_60));
        int profilesState;
        CHBList<CBtBondedProfile> profiles(mSPHBluetoothProxyPtr->getBondedProfiles(profilesState));
        if (m_60 == 2 && profilesState == 2) {
            trace.info(sGetDataForRssiOfBtDevice);
            int strength;
            for (unsigned char i = 0; i < profiles.count(); ++i) {
                if (profiles[i].m_profile == BT_PROFILE_AUDIO_SOURCE) {
                    trace.info(sFindProfileAudioSource);
                    for (unsigned char k = 0; k < profiles.count(); ++k) {
                        if (strengths[k].m_address.toString() == profiles[i].m_address) {
                            trace.info(sGetDataRssi);
                            strength = strengths[k].m_strength;
                            m_listener->responseReadInt(1, 0xf0015, strength, ENG_OK);
                        }
                    }
                } else if (profiles[i].m_profile == BT_PROFILE_AUDIO_SINK) {
                    trace.info(sFindProfileAudioSink);
                    for (unsigned char k = 0; k < profiles.count(); ++k) {
                        if (strengths[k].m_address.toString() == profiles[i].m_address) {
                            trace.info(sGetDataForRssi);
                            strength = strengths[k].m_strength;
                            m_listener->responseReadInt(1, 0xf0017, strength, ENG_OK);
                        }
                    }
                } else if (profiles[i].m_profile != BT_PROFILE_NONE && profiles[i].m_profile != BT_PROFILE_2
                           && profiles[i].m_profile != BT_PROFILE_4 && profiles[i].m_profile != BT_PROFILE_HANDSET
                           && profiles[i].m_profile != BT_PROFILE_100000) {
                    trace.info(sFindProfileSupplBtDev);
                    for (unsigned char k = 0; k < profiles.count(); ++k) {
                        if (strengths[k].m_address.toString() == profiles[i].m_address) {
                            trace.info(sGetDataRssi);
                            strength = strengths[k].m_strength;
                            m_listener->responseReadInt(1, 0xf0020, strength, ENG_OK);
                        }
                    }
                }
            }
        } else {
            trace.info(sNoDataForRssiSendingDefaultValue);
            m_listener->responseReadInt(1, 0xf0015, 0, ENG_TRANSACTION_FAILED);
            m_listener->responseReadInt(1, 0xf0017, 0, ENG_TRANSACTION_FAILED);
            m_listener->responseReadInt(1, 0xf0020, 0, ENG_TRANSACTION_FAILED);
        }
        break;
    }
    default:
        if (trace.isEnabled(64))
            trace.debug(sGotAnUnexpectedEventInCSGBluetoothNotificationEventX, event.m_id);
        break;
    }
}
