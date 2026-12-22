/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN14CTelephonyLockC1ERKS_=0x08736828 _ZN14CTelephonyLockD1Ev=0x0873683c _ZN20CTelephonyIdentitiesC1ERKS_=0x087369f0 _ZN20CTelephonyIdentitiesD1Ev=0x08736a18 _ZN15CTelephonyStateC1ERKS_=0x087366f8 _ZN15CTelephonyStateD1Ev=0x08736718 _ZN21CTelephonyTemperatureC1ERKS_=0x087367ac _ZN21CTelephonyTemperatureD1Ev=0x087367c0 _ZN19CCradleTemperaturesC1ERKS_=0x091996fc _ZN19CCradleTemperaturesD1Ev=0x09199710 _ZN7CHBListI14CTelephonyCallEC1ERKS1_=0x08732e9c _ZN7CHBListI14CTelephonyCallED1Ev=0x08732260 _ZN7CHBListI11CBtSimStateEC1ERKS1_=0x089403a4 _ZN7CHBListI11CBtSimStateED1Ev=0x0880ed28 _ZN9CBthsInfoC1ERKS_=0x0913fa24 _ZN9CBthsInfoD1Ev=0x0913fa50 */
#include "CEngineeringAccessPresCtrlTelephony.h"

extern const char sRequestReadIntKey[] __asm__("s_096df178");
extern const char sSignalQuality[] __asm__("s_096df1b8");
extern const char sSignalQualityInaccessible[] __asm__("s_096df1cc");
extern const char sRegisterState[] __asm__("s_096df1e8");
extern const char sRegisterStateInaccessible[] __asm__("s_096df1fc");
extern const char sNetworkType[] __asm__("s_096df218");
extern const char sNetworkTypeInaccessible[] __asm__("s_096df22c");
extern const char sMuteState[] __asm__("s_096df248");
extern const char sMuteStateInaccessible[] __asm__("s_096df258");
extern const char sLockState[] __asm__("s_096df270");
extern const char sNadImeiAvailable[] __asm__("s_096df27c");
extern const char sNadImei[] __asm__("s_096df290");
extern const char sNadState[] __asm__("s_096df2a0");
extern const char sSimidAvailable[] __asm__("s_096df2ac");
extern const char sNadSimid[] __asm__("s_096df2c4");
extern const char sImsiAvailable[] __asm__("s_096df2d4");
extern const char sImsi[] __asm__("s_096df2e4");
extern const char sNadSignalQuality[] __asm__("s_096df2f0");
extern const char sNadSignalQualityIsInaccessibleSendDefault[] __asm__("s_096df304");
extern const char sNadSignalQualityX[] __asm__("s_096df338");
extern const char sLineState[] __asm__("s_096df354");
extern const char sCallState[] __asm__("s_096df360");
extern const char sTheCallList[] __asm__("s_096df36c");
extern const char sConnected[] __asm__("s_096df37c");
extern const char sDataOk[] __asm__("s_096df388");
extern const char sMobilePhoneIsConnected[] __asm__("s_096df390");
extern const char sRecSignalStrenghIndicator[] __asm__("s_096df3ac");
extern const char sRecSignalStrenghIndicatorIsInaccessibleSend[] __asm__("s_096df3cc");
extern const char sRecSignalStrenghIndicatorX[] __asm__("s_096df40c");
extern const char sHandset1Connected[] __asm__("s_096df430");
extern const char sHandset2Connected[] __asm__("s_096df444");
extern const char sHandset1RecSignalStrengthIndicator[] __asm__("s_096df458");
extern const char sHandset1IsConnected[] __asm__("s_096df480");
extern const char sMPendingRequestsBitfieldX[] __asm__("s_096df498");
extern const char sSendRequest[] __asm__("s_096df4b8");
extern const char sHandset2RecSignalStrengthIndicator[] __asm__("s_096df4c8");
extern const char sHandset2IsConnected[] __asm__("s_096df4f0");
extern const char sStateOfActiveSim[] __asm__("s_096df508");
extern const char sDataForStateOfActiveSimIs[] __asm__("s_096df520");
extern const char sStateOfInsertedSim[] __asm__("s_096df544");
extern const char sMeImeiAvailable[] __asm__("s_096df55c");
extern const char sMeImei[] __asm__("s_096df570");
extern const char sReceivedFieldIntensity[] __asm__("s_096df580");
extern const char sReceivedFieldIntensityIsInaccessibleSendDefault[] __asm__("s_096df59c");
extern const char sReceivedFieldIntensityX[] __asm__("s_096df5d8");
extern const char sHandsfreeMode[] __asm__("s_096df5f8");
extern const char sNadTemperatureState[] __asm__("s_096de198");
extern const char sTemperatureCurrent[] __asm__("s_096df608");
extern const char sTemperatureMax[] __asm__("s_096df620");
extern const char sGetMaxTemperatureFromInterface[] __asm__("s_096df634");
extern const char sGetInvalidValue255ForTemperature[] __asm__("s_096df65c");
extern const char sTemperatureMin[] __asm__("s_096df684");
extern const char sGetMinTemperatureFromInterface[] __asm__("s_096df698");
extern const char sNadTemperature[] __asm__("s_096df6c0");
extern const char sGsmOnOffActual[] __asm__("s_096df6d4");
extern const char sGetInfoWithDataOkX[] __asm__("s_096df6e8");
extern const char sGsmIsOff[] __asm__("s_096df704");
extern const char sGsmIsOn[] __asm__("s_096df710");
extern const char sCouldNotGetInfoFromInterface[] __asm__("s_096df71c");
extern const char sGsmOnOffStored[] __asm__("s_096df740");
extern const char sNbOfConnectedHuc[] __asm__("s_096df754");
extern const char sRequestReadIntDataForKeyIsNotAvailable[] __asm__("s_096df76c");
extern const char sRequestReadIntDataForKeyIsAvailableX[] __asm__("s_096df7dc");
extern const char sRequestReadIntKeyIsInvalid[] __asm__("s_096df838");

extern const CHBTraceInfo traceRequestReadInt __asm__("d_09d04a84");
extern const char sEmpty[] __asm__("d_096df2c0");

static inline int isGsmOff(int state)
{
    return state == 2 || state == 4;
}

void CEngineeringAccessPresCtrlTelephony::requestReadInt(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadInt);
    trace.info(sRequestReadIntKey, key);
    int value = 0;
    m_status = ENG_TRANSACTION_FAILED;
    switch (key) {
    case 0x60002:
        if (mSPHTelephonyProxyPtr->signalQualityState() == 2) {
            value = mSPHTelephonyProxyPtr->getSignalQuality(m_60);
            trace.info(sSignalQuality, value);
            m_status = ENG_OK;
        } else {
            trace.info(sSignalQualityInaccessible);
            value = -1;
            m_status = 6;
        }
        break;
    case 0x60003:
        if (mSPHTelephonyProxyPtr->registerStateState() == 2) {
            value = mSPHTelephonyProxyPtr->getRegisterState(m_60);
            trace.info(sRegisterState, value);
            m_status = ENG_OK;
        } else {
            trace.info(sRegisterStateInaccessible);
            value = -1;
            m_status = 6;
        }
        break;
    case 0x60005:
        if (mSPHTelephonyProxyPtr->networkTypeState() == 2) {
            value = mSPHTelephonyProxyPtr->getNetworkType(m_60);
            trace.info(sNetworkType, value);
            m_status = ENG_OK;
        } else {
            trace.info(sNetworkTypeInaccessible);
            value = -1;
            m_status = 6;
        }
        break;
    case 0x60007:
        if (mSPHTelephonyProxyPtr->muteStateState() == 2) {
            value = mSPHTelephonyProxyPtr->getMuteState(m_60);
            trace.info(sMuteState, value);
            m_status = ENG_OK;
        } else {
            trace.info(sMuteStateInaccessible);
            value = -1;
            m_status = 6;
        }
        break;
    case 0x60001: {
        trace.info(sLockState);
        CTelephonyLock lock = mSPHTelephonyProxyPtr->getLock(m_60);
        if (m_60 == 2) {
            switch (lock.m_state) {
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
            case 6:
                value = 6;
                break;
            case 7:
                value = 7;
                break;
            case 8:
                value = 8;
                break;
            case 9:
                value = 9;
                break;
            case 10:
                value = 10;
                break;
            case 11:
                value = 11;
                break;
            default:
                value = 0;
                break;
            }
            m_status = ENG_OK;
        }
        break;
    }
    case 0x60021: {
        trace.info(sNadImeiAvailable);
        CTelephonyIdentities identities = mSPHTelephonyProxyPtr->getIdentities(m_60);
        if (m_60 == 2) {
            if (identities.m_nadImeiState == 2)
                value = 1;
            if (trace.isEnabled(64))
                trace.debug(sNadImei, identities.m_nadImei.c_str());
            m_status = ENG_OK;
        }
        break;
    }
    case 0x60023: {
        trace.info(sNadState);
        int nadState = mSPHTelephonyProxyPtr->getNadState(m_60);
        if (m_60 == 2) {
            switch (nadState) {
            case 0:
                value = 0;
                break;
            case 1:
                value = 1;
                break;
            default:
                value = 0;
                break;
            }
            m_status = ENG_OK;
        }
        break;
    }
    case 0x60024: {
        trace.info(sSimidAvailable);
        CHBString simId = mSGTelephonyProxyPtr->getSimId(m_60);
        if (m_60 == 2) {
            if (simId != sEmpty)
                value = 1;
            if (trace.isEnabled(64))
                trace.debug(sNadSimid, simId.c_str());
            m_status = ENG_OK;
        }
        break;
    }
    case 0x60027: {
        trace.info(sImsiAvailable);
        CTelephonyIdentities identities = mSPHTelephonyProxyPtr->getIdentities(m_60);
        if (m_60 == 2) {
            if (identities.m_imsiState == 2)
                value = 1;
            if (trace.isEnabled(64))
                trace.debug(sImsi, identities.m_imsi.c_str());
            m_status = ENG_OK;
        }
        break;
    }
    case 0x60028:
        trace.info(sNadSignalQuality);
        value = mSPHTelephonyProxyPtr->getSignalQuality(m_60);
        if (m_60 == 2) {
            if (value == 255) {
                value = 0;
                trace.info(sNadSignalQualityIsInaccessibleSendDefault);
            }
            trace.info(sNadSignalQualityX, value);
            m_status = ENG_OK;
        } else {
            value = 0;
        }
        break;
    case 0x60029: {
        trace.info(sLineState);
        int lineState = mSPHTelephonyProxyPtr->getLineState(m_60);
        if (m_60 == 2) {
            switch (lineState) {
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
            case 6:
                value = 6;
                break;
            case 7:
                value = 7;
                break;
            case 8:
                value = 8;
                break;
            case 9:
                value = 9;
                break;
            case 10:
                value = 10;
                break;
            case 11:
                value = 11;
                break;
            case 12:
                value = 12;
                break;
            case 13:
                value = 13;
                break;
            default:
                value = 13;
                break;
            }
            m_status = ENG_OK;
        } else {
            value = 13;
        }
        break;
    }
    case 0x6002a: {
        trace.info(sCallState);
        CHBList<CTelephonyCall> calls = mSPHTelephonyProxyPtr->getCalls(m_60);
        CTelephonyLock lock = mSPHTelephonyProxyPtr->getLock(m_60);
        if (lock.m_state == 2 && m_60 == 2) {
            unsigned char count = calls.count();
            m_status = ENG_OK;
            trace.info(sTheCallList, count);
            if (count) {
                switch (calls[count - 1].m_state) {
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
                case 6:
                    value = 6;
                    break;
                }
            }
        }
        break;
    }
    case 0x6002c: {
        trace.info(sConnected);
        int activeProfile = mSPHBluetoothPrioManagementProxyPtr->getActiveProfile(m_60);
        if (m_60 == 2) {
            trace.info(sDataOk);
            if (activeProfile == 4 || activeProfile == 5) {
                trace.info(sMobilePhoneIsConnected);
                value = 1;
            }
            m_status = ENG_OK;
        }
        break;
    }
    case 0x6002e: {
        trace.info(sRecSignalStrenghIndicator);
        int activeProfile = mSPHBluetoothPrioManagementProxyPtr->getActiveProfile(m_60);
        if (m_60 == 2 && (activeProfile == 4 || activeProfile == 5)) {
            value = mSPHTelephonyProxyPtr->getSignalQuality(m_60);
            if (m_60 == 2) {
                if (value == 255) {
                    value = 0;
                    trace.info(sRecSignalStrenghIndicatorIsInaccessibleSend);
                }
                trace.info(sRecSignalStrenghIndicatorX, value);
                m_status = ENG_OK;
            }
        }
        break;
    }
    case 0x60030: {
        trace.info(sHandset1Connected);
        CBthsInfo info = mSPHBthsHmiCtrlProxy1Ptr->getBthsInfo(m_60);
        if (m_60 == 2)
            value = 1;
        else
            value = 0;
        m_status = ENG_OK;
        break;
    }
    case 0x60031: {
        trace.info(sHandset2Connected);
        CBthsInfo info = mSPHBthsHmiCtrlProxy2Ptr->getBthsInfo(m_60);
        if (m_60 == 2)
            value = 1;
        else
            value = 0;
        m_status = ENG_OK;
        break;
    }
    case 0x60033: {
        trace.info(sHandset1RecSignalStrengthIndicator);
        CBthsInfo info = mSPHBthsHmiCtrlProxy1Ptr->getBthsInfo(m_60);
        if (m_60 == 2) {
            trace.info(sHandset1IsConnected);
            trace.info(sMPendingRequestsBitfieldX, m_signalStrengthRequests);
            if (m_signalStrengthRequests == 0) {
                m_signalStrengthRequests |= 1;
                mSGBluetoothProxyPtr->requestConnectionsStatus(this);
                trace.info(sSendRequest);
            } else {
                m_status = ENG_OK;
                m_listener->responseReadInt(1, 0x60033, m_signalStrength, m_status);
                m_signalStrengthRequests &= ~1;
            }
            return;
        }
        break;
    }
    case 0x60035: {
        trace.info(sHandset2RecSignalStrengthIndicator);
        CBthsInfo info = mSPHBthsHmiCtrlProxy2Ptr->getBthsInfo(m_60);
        if (m_60 == 2) {
            trace.info(sHandset2IsConnected);
            if (m_signalStrengthRequests == 0) {
                m_signalStrengthRequests |= 2;
                mSGBluetoothProxyPtr->requestConnectionsStatus(this);
            } else {
                m_status = ENG_OK;
                m_listener->responseReadInt(1, 0x60035, m_signalStrength, m_status);
                m_signalStrengthRequests &= ~2;
            }
            return;
        }
        break;
    }
    case 0x60036: {
        trace.info(sStateOfActiveSim);
        int activeProfile = mSPHBluetoothPrioManagementProxyPtr->getActiveProfile(m_60);
        if (m_60 == 2) {
            trace.info(sDataForStateOfActiveSimIs);
            switch (activeProfile) {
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
                value = 2;
                break;
            case 4:
                value = 3;
                break;
            case 5:
                value = 3;
                break;
            default:
                value = 0;
                break;
            }
            m_status = ENG_OK;
        }
        break;
    }
    case 0x60037: {
        trace.info(sStateOfInsertedSim);
        CHBList<CBtSimState> sims = mSPHBluetoothPrioManagementProxyPtr->getSimStates(m_60);
        if (m_60 == 2) {
            if (sims[1].m_inserted == 1)
                value |= 1;
            if (sims[2].m_inserted == 1 || sims[3].m_inserted == 1)
                value |= 2;
            if (sims[4].m_inserted == 1 || sims[5].m_inserted == 1)
                value |= 4;
            m_status = ENG_OK;
        }
        break;
    }
    case 0x60038: {
        trace.info(sMeImeiAvailable);
        CTelephonyIdentities identities = mSPHTelephonyProxyPtr->getIdentities(m_60);
        if (m_60 == 2) {
            if (identities.m_meImeiState == 2)
                value = 1;
            if (trace.isEnabled(64))
                trace.debug(sMeImei, identities.m_meImei.c_str());
            m_status = ENG_OK;
        }
        break;
    }
    case 0x6003a: {
        trace.info(sReceivedFieldIntensity);
        int quality = mSPHTelephonyProxyPtr->getSignalQuality(m_60);
        if (m_60 == 2) {
            if (quality == 255) {
                value = 0;
                trace.info(sReceivedFieldIntensityIsInaccessibleSendDefault);
            } else {
                value = quality / 3 * 2 + 15;
            }
            trace.info(sReceivedFieldIntensityX, value);
            m_status = ENG_OK;
        } else {
            value = 0;
        }
        break;
    }
    case 0x6003b: {
        trace.info(sHandsfreeMode);
        int mode = mSPHTelephonyProxyPtr->getHandsfreeMode(m_60);
        if (m_60 == 2) {
            switch (mode) {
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
            }
            m_status = ENG_OK;
        }
        break;
    }
    case 0x6002b: {
        trace.info(sNadTemperatureState);
        CTelephonyTemperature temperature = mSPHTelephonyProxyPtr->getTemperature(m_60);
        if (m_60 == 2) {
            switch (temperature.m_state) {
            case 0:
                value = 0;
                break;
            case 3:
                value = 1;
                break;
            case 2:
                value = 2;
                break;
            }
            m_status = ENG_OK;
        }
        break;
    }
    case 0x6003c: {
        trace.info(sTemperatureCurrent);
        CCradleTemperatures temperatures = mSCradleDiagnoseProxyPtr->getTemperatures(m_60);
        if (m_60 == 2) {
            value = temperatures.m_current + 100;
            if (value > 255)
                value = 255;
            else if (value < 0)
                value = 0;
            m_status = ENG_OK;
        } else {
            value = 0;
        }
        break;
    }
    case 0x6003d: {
        trace.info(sTemperatureMax);
        CCradleTemperatures temperatures = mSCradleDiagnoseProxyPtr->getTemperatures(m_60);
        if (m_60 == 2) {
            value = temperatures.m_maximum;
            trace.info(sGetMaxTemperatureFromInterface, value);
            if (value == 255) {
                trace.info(sGetInvalidValue255ForTemperature);
                value = 200;
            } else {
                value += 100;
                m_status = ENG_OK;
            }
        } else {
            value = 0;
        }
        break;
    }
    case 0x6003e: {
        trace.info(sTemperatureMin);
        CCradleTemperatures temperatures = mSCradleDiagnoseProxyPtr->getTemperatures(m_60);
        if (m_60 == 2) {
            value = temperatures.m_minimum;
            trace.info(sGetMinTemperatureFromInterface, value);
            if (value == 255) {
                trace.info(sGetInvalidValue255ForTemperature);
                value = 40;
            } else {
                value += 100;
                m_status = ENG_OK;
            }
        } else {
            value = 0;
        }
        break;
    }
    case 0x6004f: {
        trace.info(sNadTemperature);
        CTelephonyTemperature temperature = mSPHTelephonyProxyPtr->getTemperature(m_60);
        if (m_60 == 2) {
            value = temperature.m_value;
            m_status = ENG_OK;
        } else {
            value = -274;
        }
        break;
    }
    case 0x6003f: {
        trace.info(sGsmOnOffActual);
        CTelephonyState state = mSPHTelephonyProxyPtr->getState(m_60);
        if (m_60 == 2) {
            trace.info(sGetInfoWithDataOkX, state.m_state);
            if (isGsmOff(state.m_state) || state.m_state == 10) {
                trace.info(sGsmIsOff);
                value = 0;
            } else if (state.m_state != 0) {
                trace.info(sGsmIsOn);
                value = 1;
            }
            m_status = ENG_OK;
        } else {
            trace.info(sCouldNotGetInfoFromInterface);
        }
        break;
    }
    case 0x60040: {
        trace.info(sGsmOnOffStored);
        CTelephonyState state = mSPHTelephonyProxyPtr->getState(m_60);
        if (m_60 == 2) {
            trace.info(sGetInfoWithDataOkX, state.m_state);
            if (isGsmOff(state.m_state) || state.m_state == 10) {
                trace.info(sGsmIsOff);
                value = 0;
            } else if (state.m_state != 0) {
                trace.info(sGsmIsOn);
                value = 1;
            }
            m_status = ENG_OK;
        } else {
            trace.info(sCouldNotGetInfoFromInterface);
        }
        break;
    }
    case 0x60050:
        trace.info(sNbOfConnectedHuc);
        mSPHBtPresCtrlProxyPtr->requestConnectedHandsets(this);
        mSPHBtPresCtrlProxyPtr->requestCradleHandsetCount(this);
        return;
    default:
        m_status = ENG_INVALID_KEY;
        break;
    }
    switch (m_status) {
    case ENG_TRANSACTION_FAILED:
        trace.info(sRequestReadIntDataForKeyIsNotAvailable, key, value);
        break;
    case ENG_OK:
        trace.info(sRequestReadIntDataForKeyIsAvailableX, key, value);
        break;
    default:
        trace.info(sRequestReadIntKeyIsInvalid, key);
        break;
    }
    m_listener->responseReadInt(1, key, value, m_status);
}
