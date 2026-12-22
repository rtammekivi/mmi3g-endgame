/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI16CBtBondedProfileEC1ERKS1_=0x089304e8 _ZN7CHBListI16CBtBondedProfileED1Ev=0x087f7518 _ZN7CHBListI9CBtDeviceEC1ERKS1_=0x087f856c _ZN7CHBListI9CBtDeviceED1Ev=0x087f7410 */
#include "CEngineeringAccessPresCtrlBluetooth.h"

extern const CHBTraceInfo traceRequestReadInt __asm__("d_09d0463c");
extern const char sRequestReadIntKey[] __asm__("s_096d7370");
extern const char sStatus[] __asm__("s_096d73b0");
extern const char sAccessibleMode[] __asm__("s_096d73b8");
extern const char sConnectedDevices[] __asm__("s_096d73cc");
extern const char sBondedDevices[] __asm__("s_096d73e0");
extern const char sBondedDevices2[] __asm__("s_096d73f0");
extern const char sBtOnOffActual[] __asm__("s_096d7404");
extern const char sBtOnOffStored[] __asm__("s_096d7418");
extern const char sSetChipLoopBackModeDummyFunction[] __asm__("s_096d742c");
extern const char sRequestReadIntAutoConnectHandset[] __asm__("s_096d7454");
extern const char sGetInfoForTranslateListWithDataOk[] __asm__("s_096d747c");
extern const char sTheNumberOfConnectedHandsets[] __asm__("s_096d7034");
extern const char sA2dpDeviceConnected[] __asm__("s_096d74a4");
extern const char sGetDataForA2dpDeviceConnected[] __asm__("s_096d74bc");
extern const char sA2dpIsConnected[] __asm__("s_096d74e0");
extern const char sA2dp1RecSignalStrengthIndicator[] __asm__("s_096d74f4");
extern const char sA2dp2RecSignalStrengthIndicator[] __asm__("s_096d751c");
extern const char sSupplementaryBtDevConnected[] __asm__("s_096d7544");
extern const char sGetDataForSupplementaryBtDevConnected[] __asm__("s_096d7564");
extern const char sSupplementaryBluetoothDeviceIsConnected[] __asm__("s_096d7590");
extern const char sSupplBtDevRecSignalStrengthIndicator[] __asm__("s_096d75bc");
extern const char sRequestReadIntUnknownKeyOrNotInThe[] __asm__("s_096d75e8");
extern const char sRequestReadIntDataForKeyIsNotAvailable[] __asm__("s_096d7654");
extern const char sRequestReadIntDataForKeyIsAvailable[] __asm__("s_096d76c4");
extern const char sRequestReadIntKeyIsInvalid[] __asm__("s_096d7720");

void CEngineeringAccessPresCtrlBluetooth::requestReadInt(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadInt);
    trace.info(sRequestReadIntKey, key);
    int value = 0;
    m_status = ENG_TRANSACTION_FAILED;
    switch (key) {
    case 0xf0000: {
        trace.info(sStatus);
        int bluetoothState = mSPHBluetoothProxyPtr->getBluetoothState(m_60);
        if (m_60 == 2) {
            switch (bluetoothState) {
            case 0:
            case 3:
                value = 0;
                break;
            case 1:
            case 4:
                value = 1;
                break;
            case 2:
                value = 2;
                break;
            default:
                value = 2;
                break;
            }
            m_status = ENG_OK;
        } else {
            value = 2;
        }
        break;
    }
    case 0xf0001: {
        trace.info(sAccessibleMode);
        int accessibleMode = mSPHBluetoothProxyPtr->getAccessibleMode(m_60);
        if (m_60 == 2) {
            switch (accessibleMode) {
            case 0:
                value = 0;
                break;
            case 1:
                value = 1;
                break;
            case 2:
                value = 2;
                break;
            case 3:
                value = 3;
                break;
            case 4:
                value = 4;
                break;
            case 5:
                value = 5;
                break;
            default:
                value = 0;
                break;
            }
            m_status = ENG_OK;
        }
        break;
    }
    case 0xf0002: {
        trace.info(sConnectedDevices);
        const CHBList<CBtDevice> devices = mSPHBluetoothProxyPtr->getDevices(m_60);
        if (m_60 == 2) {
            unsigned char count = devices.count();
            for (unsigned char i = 0; i < count; ++i) {
                if (devices[i].m_state == BT_DEVICE_CONNECTED)
                    ++value;
            }
            m_status = ENG_OK;
        }
        break;
    }
    case 0xf0003: {
        trace.info(sBondedDevices);
        const CHBList<CBtDevice> devices = mSPHBluetoothProxyPtr->getDevices(m_60);
        if (m_60 == 2) {
            value = devices.count();
            trace.info(sBondedDevices2, value);
            m_status = ENG_OK;
        }
        break;
    }
    case 0xf0004: {
        trace.info(sBtOnOffActual);
        int bluetoothState = mSPHBluetoothProxyPtr->getBluetoothState(m_60);
        if (m_60 == 2) {
            switch (bluetoothState) {
            default:
                value = 0;
                break;
            case 0:
                value = 1;
                break;
            case 1:
                value = 0;
                break;
            }
            m_status = ENG_OK;
        }
        break;
    }
    case 0xf0005: {
        trace.info(sBtOnOffStored);
        int bluetoothState = mSPHBluetoothProxyPtr->getBluetoothState(m_60);
        if (m_60 == 2) {
            switch (bluetoothState) {
            default:
                value = 0;
                break;
            case 0:
                value = 1;
                break;
            case 1:
                value = 0;
                break;
            }
            m_status = ENG_OK;
        }
        break;
    }
    case 0xf0007:
        trace.info(sSetChipLoopBackModeDummyFunction);
        break;
    case 0xf0010: {
        trace.info(sRequestReadIntAutoConnectHandset);
        CHBList<CBtBondedProfile> profiles = mSPHBluetoothProxyPtr->getBondedProfiles(m_60);
        if (m_60 == 2) {
            trace.info(sGetInfoForTranslateListWithDataOk);
            m_connectedHandsets = 0;
            for (unsigned char i = 0; i < profiles.count(); ++i) {
                if (profiles[i].m_profile == BT_PROFILE_HANDSET && profiles[i].m_state == BT_PROFILE_CONNECTED)
                    ++m_connectedHandsets;
            }
            trace.info(sTheNumberOfConnectedHandsets, m_connectedHandsets);
        }
        mSPHBtPresCtrlProxyPtr->requestCradleHandsetCount(this);
        return;
    }
    case 0xf0013: {
        trace.info(sA2dpDeviceConnected);
        CHBList<CBtBondedProfile> profiles = mSPHBluetoothProxyPtr->getBondedProfiles(m_60);
        if (m_60 == 2) {
            trace.info(sGetDataForA2dpDeviceConnected);
            for (unsigned char i = 0; !value && i < profiles.count(); ++i) {
                if ((profiles[i].m_profile == BT_PROFILE_AUDIO_SOURCE || profiles[i].m_profile == BT_PROFILE_AUDIO_SINK)
                    && profiles[i].m_state == BT_PROFILE_CONNECTED) {
                    trace.info(sA2dpIsConnected);
                    value = 1;
                }
            }
            m_status = ENG_OK;
        }
        break;
    }
    case 0xf0015:
        trace.info(sA2dp1RecSignalStrengthIndicator);
        mSGBluetoothProxyPtr->requestConnectionsStatus(this);
        return;
    case 0xf0017:
        trace.info(sA2dp2RecSignalStrengthIndicator);
        mSGBluetoothProxyPtr->requestConnectionsStatus(this);
        return;
    case 0xf0018: {
        trace.info(sSupplementaryBtDevConnected);
        CHBList<CBtBondedProfile> profiles = mSPHBluetoothProxyPtr->getBondedProfiles(m_60);
        if (m_60 == 2) {
            trace.info(sGetDataForSupplementaryBtDevConnected);
            for (unsigned char i = 0; !value && i < profiles.count(); ++i) {
                if (profiles[i].m_profile != BT_PROFILE_NONE && profiles[i].m_profile != BT_PROFILE_2
                    && profiles[i].m_profile != BT_PROFILE_4 && profiles[i].m_profile != BT_PROFILE_HANDSET
                    && profiles[i].m_profile != BT_PROFILE_AUDIO_SOURCE && profiles[i].m_profile != BT_PROFILE_AUDIO_SINK
                    && profiles[i].m_profile != BT_PROFILE_100000 && profiles[i].m_state == BT_PROFILE_CONNECTED) {
                    trace.info(sSupplementaryBluetoothDeviceIsConnected);
                    value = 1;
                }
            }
            m_status = ENG_OK;
        }
        break;
    }
    case 0xf0020:
        trace.info(sSupplBtDevRecSignalStrengthIndicator);
        mSGBluetoothProxyPtr->requestConnectionsStatus(this);
        return;
    case 0xf0022: {
        int handsfreeDisabled = mSPHBtPresCtrlProxyPtr->getHandsfreeDisabled(m_60);
        if (m_60 == 2) {
            switch (handsfreeDisabled) {
            case 1:
                value = 0;
                break;
            case 0:
                value = 1;
                break;
            }
            m_status = ENG_OK;
        }
        break;
    }
    default:
        trace.info(sRequestReadIntUnknownKeyOrNotInThe);
        m_status = ENG_INVALID_KEY;
        break;
    }
    switch (m_status) {
    case ENG_TRANSACTION_FAILED:
        trace.info(sRequestReadIntDataForKeyIsNotAvailable, key, value);
        break;
    case ENG_OK:
        trace.info(sRequestReadIntDataForKeyIsAvailable, key, value);
        break;
    default:
        trace.info(sRequestReadIntKeyIsInvalid, key);
        break;
    }
    m_listener->responseReadInt(1, key, value, m_status);
}
