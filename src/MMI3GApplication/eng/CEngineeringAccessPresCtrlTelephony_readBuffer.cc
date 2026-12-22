/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN7CHBListIcEC1Ev=0x0835cd10 _ZN7CHBListIcED1Ev=0x0835cd58 atexit=0x0804bfac _ZN7CHBListI16CBtBondedProfileEC1ERKS1_=0x089304e8 _ZN7CHBListI16CBtBondedProfileED1Ev=0x087f7518 _ZN7CHBListI9CBtDeviceEC1ERKS1_=0x087f856c _ZN7CHBListI9CBtDeviceED1Ev=0x087f7410 __tcf_0=0x08940388 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN14CTelephonyLockC1ERKS_=0x08736828 _ZN14CTelephonyLockD1Ev=0x0873683c _ZN20CTelephonyIdentitiesC1ERKS_=0x087369f0 _ZN20CTelephonyIdentitiesD1Ev=0x08736a18 _ZN9CBthsInfoC1ERKS_=0x0913fa24 _ZN9CBthsInfoD1Ev=0x0913fa50 _ZZN35CEngineeringAccessPresCtrlTelephony17requestReadBufferERKxE6buffer=0x09d04aa4 _ZGVZN35CEngineeringAccessPresCtrlTelephony17requestReadBufferERKxE6buffer=0x09d04a9c */
#include "CEngineeringAccessPresCtrlTelephony.h"

extern const char sRequestReadBufferKey[] __asm__("s_096df884");
extern const char sTelStateMode[] __asm__("s_096df8c8");
extern const char sFormat[] __asm__("s_096df8e0");
extern const char sUndefined[] __asm__("s_096df8f4");
extern const char sFormat2[] __asm__("s_096df900");
extern const char sImsi[] __asm__("s_096df918");
extern const char sSimId[] __asm__("s_096df920");
extern const char sNadImei[] __asm__("s_096df92c");
extern const char sMeImei[] __asm__("s_096df938");
extern const char sNadImei2[] __asm__("s_096df944");
extern const char sNadImei3[] __asm__("s_096df290");
extern const char sImsi2[] __asm__("s_096df950");
extern const char sImsi3[] __asm__("s_096df2e4");
extern const char sTelephoneName[] __asm__("s_096df958");
extern const char sDataOk[] __asm__("s_096df388");
extern const char sMobilePhoneIsConnected[] __asm__("s_096df390");
extern const char sTelephoneName2[] __asm__("s_096df968");
extern const char sBondedProfile[] __asm__("s_096df97c");
extern const char sSimap[] __asm__("s_096df98c");
extern const char sHfp[] __asm__("s_096df994");
extern const char sTelephoneConnectedBondedProfileIs[] __asm__("s_096df998");
extern const char sHandset1Name[] __asm__("s_096df9c4");
extern const char sDataForHandset1NameIsOk[] __asm__("s_096df9d4");
extern const char sTheHandsetNameIsLongerThan16[] __asm__("s_096df9f4");
extern const char sHandset1Name2[] __asm__("s_096dfa24");
extern const char sHandset2Name[] __asm__("s_096dfa38");
extern const char sDataForHandset2NameIsOk[] __asm__("s_096dfa48");
extern const char sHandset2Name2[] __asm__("s_096dfa68");
extern const char sMeImei2[] __asm__("s_096dfa7c");
extern const char sMeImei3[] __asm__("s_096df570");
extern const char sLockState[] __asm__("s_096df270");
extern const char sRequestReadBufferDataForKeyIsNotAvailable[] __asm__("s_096dfa88");
extern const char sRequestReadBufferDataForKeyIsAvailable[] __asm__("s_096dfaf8");
extern const char sRequestReadBufferKeyIsInvalid[] __asm__("s_096dfb54");

extern const CHBTraceInfo traceRequestReadBuffer __asm__("d_09d04a78");

static inline int lockStateToEngineering(int state)
{
    switch (state) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    case 7:
        return 7;
    case 8:
        return 8;
    case 9:
        return 9;
    case 10:
        return 10;
    case 11:
        return 11;
    default:
        return 0;
    }
}

void CEngineeringAccessPresCtrlTelephony::requestReadBuffer(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadBuffer);
    trace.info(sRequestReadBufferKey, key);
    static CHBList<char> buffer;
    hbBufferResize(&buffer, 0, 0);
    m_status = ENG_TRANSACTION_FAILED;
    switch (key) {
    case 0x60000:
        if (mSPHTelephonyProxyPtr->isStateValid()) {
            const CTelephonyState &state = mSPHTelephonyProxyPtr->getState(m_60);
            int telState = state.m_state;
            int mode = state.m_mode;
            trace.info(sTelStateMode, telState, mode);
            hbBufferAppend(&buffer, telState);
            hbBufferAppend(&buffer, mode);
        } else {
            hbBufferAppend(&buffer, -1);
            hbBufferAppend(&buffer, -1);
        }
        hbBufferTerminate(&buffer);
        m_status = ENG_OK;
        break;
    case 0x60004:
        if (mSPHTelephonyProxyPtr->networkState() == 2) {
            const CTelephonyNetwork &network = mSPHTelephonyProxyPtr->getNetwork(m_60);
            const CHBString &provider = network.m_provider;
            const CHBString &country = network.m_country;
            int code = network.m_code;
            if (trace.isEnabled(64))
                trace.debug(sFormat, provider.c_str(), country.c_str(), code);
            hbBufferAppend(&buffer, provider);
            hbBufferAppend(&buffer, country);
            hbBufferAppend(&buffer, code);
        } else {
            CHBString undefined(sUndefined);
            hbBufferAppend(&buffer, undefined);
            hbBufferAppend(&buffer, undefined);
            hbBufferAppend(&buffer, -1);
        }
        hbBufferTerminate(&buffer);
        m_status = ENG_OK;
        break;
    case 0x60006:
        if (mSPHTelephonyProxyPtr->identitiesState() == 2) {
            const CTelephonyIdentities &identities = mSPHTelephonyProxyPtr->getIdentities(m_60);
            const CHBString &imsi = identities.m_imsi;
            const CHBString &simId = identities.m_simId;
            const CHBString &nadImei = identities.m_nadImei;
            const CHBString &meImei = identities.m_meImei;
            if (trace.isEnabled(64))
                trace.debug(sFormat2, imsi.c_str(), simId.c_str(), nadImei.c_str(), meImei.c_str());
            hbBufferAppend(&buffer, sImsi);
            hbBufferAppend(&buffer, imsi);
            hbBufferAppend(&buffer, sSimId);
            hbBufferAppend(&buffer, simId);
            hbBufferAppend(&buffer, sNadImei);
            hbBufferAppend(&buffer, nadImei);
            hbBufferAppend(&buffer, sMeImei);
            hbBufferAppend(&buffer, meImei);
        } else {
            CHBString undefined(sUndefined);
            hbBufferAppend(&buffer, sImsi);
            hbBufferAppend(&buffer, undefined);
            hbBufferAppend(&buffer, sSimId);
            hbBufferAppend(&buffer, undefined);
            hbBufferAppend(&buffer, sNadImei);
            hbBufferAppend(&buffer, undefined);
            hbBufferAppend(&buffer, sMeImei);
            hbBufferAppend(&buffer, undefined);
        }
        hbBufferTerminate(&buffer);
        m_status = ENG_OK;
        break;
    case 0x60020:
        mSGVersionInfoClientProxyPtr->requestVersions(this);
        break;
    case 0x60022: {
        trace.info(sNadImei2);
        CHBString imei(mSPHTelephonyProxyPtr->getIdentities(m_60).m_nadImei);
        if (m_60 == 2) {
            if ((unsigned)imei.length() > 39)
                imei = imei.left(40);
            if (trace.isEnabled(64))
                trace.debug(sNadImei3, imei.c_str());
            hbBufferAppend(&buffer, imei);
            hbBufferTerminate(&buffer);
            m_status = ENG_OK;
        } else {
            hbBufferAppend(&buffer, -1);
            hbBufferTerminate(&buffer);
        }
        break;
    }
    case 0x60026: {
        trace.info(sImsi2);
        CTelephonyIdentities identities(mSPHTelephonyProxyPtr->getIdentities(m_60));
        CHBString imsi(identities.m_imsi);
        if (m_60 == 2) {
            if ((unsigned)identities.m_imsi.length() > 39)
                imsi = identities.m_imsi.left(40);
            if (trace.isEnabled(64))
                trace.debug(sImsi3, imsi.c_str());
            hbBufferAppend(&buffer, imsi);
            hbBufferTerminate(&buffer);
            m_status = ENG_OK;
        } else {
            hbBufferAppend(&buffer, -1);
            hbBufferTerminate(&buffer);
        }
        break;
    }
    case 0x6002d: {
        trace.info(sTelephoneName);
        int activeProfile = mSPHBluetoothPrioManagementProxyPtr->getActiveProfile(m_60);
        if (m_60 == 2) {
            trace.info(sDataOk);
            if (activeProfile == 4 || activeProfile == 5) {
                trace.info(sMobilePhoneIsConnected);
                CHBList<CBtBondedProfile> profiles(mSPHBluetoothProxyPtr->getBondedProfiles(m_60));
                if (m_60 == 2) {
                    for (unsigned char i = 0; i < profiles.count(); ++i) {
                        if (profiles[i].m_state == 2 && (profiles[i].m_profile == 2 || profiles[i].m_profile == 4)) {
                            CHBList<CBtDevice> devices(mSPHBluetoothProxyPtr->getDevices(m_60));
                            if (m_60 == 2) {
                                for (unsigned char k = 0; k < devices.count(); ++k) {
                                    if (profiles[i].m_address == devices[k].m_address) {
                                        hbBufferAppend(&buffer, devices[k].m_name);
                                        hbBufferTerminate(&buffer);
                                        if (trace.isEnabled(64))
                                            trace.debug(sTelephoneName2, devices[k].m_name.c_str());
                                        m_status = ENG_OK;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        } else {
            hbBufferAppend(&buffer, -1);
            hbBufferTerminate(&buffer);
        }
        break;
    }
    case 0x6002f: {
        trace.info(sBondedProfile);
        int activeProfile = mSPHBluetoothPrioManagementProxyPtr->getActiveProfile(m_60);
        if (m_60 == 2) {
            trace.info(sDataOk);
            CHBString profile;
            if (activeProfile == 4) {
                profile = sSimap;
                m_status = ENG_OK;
            } else if (activeProfile == 5) {
                profile = sHfp;
                m_status = ENG_OK;
            }
            if (trace.isEnabled(64))
                trace.debug(sTelephoneConnectedBondedProfileIs, profile.c_str());
            hbBufferAppend(&buffer, profile);
            hbBufferTerminate(&buffer);
        } else {
            hbBufferAppend(&buffer, -1);
            hbBufferTerminate(&buffer);
        }
        break;
    }
    case 0x60032: {
        trace.info(sHandset1Name);
        CBthsInfo info(mSPHBthsHmiCtrlProxy1Ptr->getBthsInfo(m_60));
        if (m_60 == 2) {
            trace.info(sDataForHandset1NameIsOk);
            CHBString name(info.m_handsetName);
            if ((unsigned)info.m_handsetName.length() > 15) {
                trace.info(sTheHandsetNameIsLongerThan16);
                name = info.m_handsetName.left(16);
            }
            if (trace.isEnabled(64))
                trace.debug(sHandset1Name2, info.m_handsetName.c_str());
            hbBufferAppend(&buffer, name);
            hbBufferTerminate(&buffer);
            m_status = ENG_OK;
        } else {
            hbBufferAppend(&buffer, -1);
            hbBufferTerminate(&buffer);
        }
        break;
    }
    case 0x60034: {
        trace.info(sHandset2Name);
        CBthsInfo info(mSPHBthsHmiCtrlProxy2Ptr->getBthsInfo(m_60));
        if (m_60 == 2) {
            trace.info(sDataForHandset2NameIsOk);
            CHBString name(info.m_handsetName);
            if ((unsigned)info.m_handsetName.length() > 15) {
                trace.info(sTheHandsetNameIsLongerThan16);
                name = info.m_handsetName.left(16);
            }
            if (trace.isEnabled(64))
                trace.debug(sHandset2Name2, info.m_handsetName.c_str());
            hbBufferAppend(&buffer, name);
            hbBufferTerminate(&buffer);
            m_status = ENG_OK;
        } else {
            hbBufferAppend(&buffer, -1);
            hbBufferTerminate(&buffer);
        }
        break;
    }
    case 0x60039: {
        trace.info(sMeImei2);
        CTelephonyIdentities identities(mSPHTelephonyProxyPtr->getIdentities(m_60));
        CHBString imei(identities.m_meImei);
        if (m_60 == 2) {
            if ((unsigned)imei.length() > 39)
                imei = imei.left(40);
            if (trace.isEnabled(64))
                trace.debug(sMeImei3, imei.c_str());
            hbBufferAppend(&buffer, imei);
            hbBufferTerminate(&buffer);
            m_status = ENG_OK;
        } else {
            hbBufferAppend(&buffer, -1);
            hbBufferTerminate(&buffer);
        }
        break;
    }
    case 0x60001: {
        trace.info(sLockState);
        CTelephonyLock lock(mSPHTelephonyProxyPtr->getLock(m_60));
        if (m_60 == 2) {
            hbBufferAppend(&buffer, lockStateToEngineering(lock.m_state));
            hbBufferAppend(&buffer, lock.m_retries);
            hbBufferTerminate(&buffer);
            m_status = ENG_OK;
        }
        break;
    }
    default:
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
