/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CBthsInfoC1ERKS_=0x0913fa24 _ZN9CBthsInfoD1Ev=0x0913fa50 */
#include "CEngineeringAccessPresCtrlTelephony.h"

extern const CHBTraceInfo traceRequestReadString __asm__("d_09d04a60");
extern const char sRequestReadStringKey[] __asm__("s_096de0e0");
extern const char sInvalidValue[] __asm__("s_096de124");
extern const char sSimid[] __asm__("s_096de134");
extern const char sSimid2[] __asm__("s_096de13c");
extern const char sRequestReadStringSimidIsNotAvailable[] __asm__("s_096de148");
extern const char sNadTemperatureState[] __asm__("s_096de198");
extern const char sInvalid[] __asm__("s_096de1b0");
extern const char sSerialNumHandset1[] __asm__("s_096de1b8");
extern const char sDataForSerialNumHandset1IsData[] __asm__("s_096de1d0");
extern const char sSerialNumHandset12[] __asm__("s_096de1f8");
extern const char sTheLengthOfSerialNumberHandset1[] __asm__("s_096de214");
extern const char sText[] __asm__("s_096de240");
extern const char sTheNewLengthOfSerialNumberHandset1[] __asm__("s_096de244");
extern const char sNewSerialNumHandset1[] __asm__("s_096de274");
extern const char sText2[] __asm__("s_096de294");
extern const char sSerialNumHandset2[] __asm__("s_096de2ac");
extern const char sDataForSerialNumHandset2IsData[] __asm__("s_096de2c4");
extern const char sSerialNumHandset22[] __asm__("s_096de2ec");
extern const char sTheLengthOfSerialNumberHandset2[] __asm__("s_096de308");
extern const char sTheNewLengthOfSerialNumberHandset2[] __asm__("s_096de334");
extern const char sNewSerialNumHandset2[] __asm__("s_096de364");
extern const char sSystemnameHandset1[] __asm__("s_096de384");
extern const char sDataForSystemnameHandset1IsDataOk[] __asm__("s_096de39c");
extern const char sSystemnameHandset12[] __asm__("s_096de3c4");
extern const char sTheLengthOfSystemNameHandset1[] __asm__("s_096de3e0");
extern const char sTheNewLengthOfSystemNameHandset1[] __asm__("s_096de408");
extern const char sNewSystemnameHandset1[] __asm__("s_096de434");
extern const char sText3[] __asm__("s_096de454");
extern const char sSystemnameHandset2[] __asm__("s_096de464");
extern const char sDataForSystemnameHandset2IsDataOk[] __asm__("s_096de47c");
extern const char sSystemnameHandset22[] __asm__("s_096de4a4");
extern const char sTheLengthOfSystemNameHandset2[] __asm__("s_096de4c0");
extern const char sTheNewLengthOfSystemNameHandset2[] __asm__("s_096de4e8");
extern const char sNewSystemnameHandset2[] __asm__("s_096de514");
extern const char sHwVersionNumHandset1[] __asm__("s_096de534");
extern const char sDataForHwVersionNumHandset1Is[] __asm__("s_096de550");
extern const char sHwVersionNumHandset12[] __asm__("s_096de57c");
extern const char sTheLengthOfHwVersionNumberHandset1[] __asm__("s_096de59c");
extern const char sTheNewLengthOfHwVersionNumber[] __asm__("s_096de5cc");
extern const char sNewHwVersionNumHandset1[] __asm__("s_096de600");
extern const char sText4[] __asm__("s_096de624");
extern const char sHwVersionNumHandset2[] __asm__("s_096de628");
extern const char sDataForHwVersionNumHandset2Is[] __asm__("s_096de644");
extern const char sHwVersionNumHandset22[] __asm__("s_096de670");
extern const char sTheLengthOfHwVersionNumberHandset2[] __asm__("s_096de690");
extern const char sTheNewLengthOfHwVersionNumber2[] __asm__("s_096de6c0");
extern const char sNewHwVersionNumHandset2[] __asm__("s_096de6f4");
extern const char sHwNumberHandset1[] __asm__("s_096de718");
extern const char sDataForHwNumberHandset1IsData[] __asm__("s_096de72c");
extern const char sHwNumberHandset12[] __asm__("s_096de754");
extern const char sTheLengthOfHwNumberHandset1[] __asm__("s_096de76c");
extern const char sTheNewLengthOfHwNumberHandset1[] __asm__("s_096de794");
extern const char sNewHwNumberHandset1[] __asm__("s_096de7c0");
extern const char sText5[] __asm__("s_096de7dc");
extern const char sHwNumberHandset2[] __asm__("s_096de7e8");
extern const char sDataForHwNumberHandset2IsData[] __asm__("s_096de7fc");
extern const char sHwNumberHandset22[] __asm__("s_096de824");
extern const char sTheLengthOfHwNumberHandset2[] __asm__("s_096de83c");
extern const char sTheNewLengthOfHwNumberHandset2[] __asm__("s_096de864");
extern const char sNewHwNumberHandset2[] __asm__("s_096de890");
extern const char sSwVersionHandset1[] __asm__("s_096de8ac");
extern const char sDataForSwVersionHandset1IsData[] __asm__("s_096de8c4");
extern const char sSwVersionHandset12[] __asm__("s_096de8ec");
extern const char sTheLengthOfSwVersionNumberHandset1[] __asm__("s_096de908");
extern const char sTheNewLengthOfSwVersionNumber[] __asm__("s_096de938");
extern const char sNewSwVersionHandset1[] __asm__("s_096de96c");
extern const char sText6[] __asm__("s_096de98c");
extern const char sSwVersionHandset2[] __asm__("s_096de994");
extern const char sDataForSwVersionHandset2IsData[] __asm__("s_096de9ac");
extern const char sSwVersionHandset22[] __asm__("s_096de9d4");
extern const char sTheLengthOfSwVersionNumberHandset2[] __asm__("s_096de9f0");
extern const char sTheNewLengthOfSwVersionNumber2[] __asm__("s_096dea20");
extern const char sNewSwVersionHandset2[] __asm__("s_096dea54");
extern const char sSparePartNumHandset1[] __asm__("s_096dea74");
extern const char sDataForSparePartNumHandset1Is[] __asm__("s_096dea90");
extern const char sSparePartNumHandset12[] __asm__("s_096deabc");
extern const char sTheLengthOfSparePartNumberHandset1[] __asm__("s_096deadc");
extern const char sTheNewLengthOfSparePartNumber[] __asm__("s_096deb0c");
extern const char sNewSparePartNumHandset1[] __asm__("s_096deb40");
extern const char sSparePartNumHandset2[] __asm__("s_096deb64");
extern const char sDataForSparePartNumHandset2Is[] __asm__("s_096deb80");
extern const char sSparePartNumHandset22[] __asm__("s_096deba8");
extern const char sTheLengthOfSparePartNumberHandset2[] __asm__("s_096debc8");
extern const char sTheNewLengthOfSparePartNumber2[] __asm__("s_096debf8");
extern const char sNewSparePartNumHandset2[] __asm__("s_096dec2c");
extern const char sNotInTheRequestReadStringSwitchKey[] __asm__("s_096dec50");
extern const char sRequestReadStringDataForKeyIsNotAvailable[] __asm__("s_096dec78");
extern const char sRequestReadStringDataForKeyIsAvailable[] __asm__("s_096dece8");
extern const char sRequestReadStringKeyIsInvalid[] __asm__("s_096ded44");
extern const char sOutput[] __asm__("s_096ded94");

CHBString temperatureStateName(CEngineeringAccessPresCtrlTelephony *self, const int &state) __asm__("FUN_0893f000");

void CEngineeringAccessPresCtrlTelephony::requestReadString(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadString);
    trace.info(sRequestReadStringKey, key);
    CHBString value(sInvalidValue);
    m_status = ENG_TRANSACTION_FAILED;
    switch (key) {
    case 0x60025:
        trace.info(sSimid);
        value = mSGTelephonyProxyPtr->getSimId(m_60);
        if (m_60 == 2) {
            if ((unsigned)value.length() > 39)
                value = value.left(40);
            if (trace.isEnabled(64))
                trace.debug(sSimid2, value.c_str());
            m_status = ENG_OK;
        } else {
            trace.info(sRequestReadStringSimidIsNotAvailable);
        }
        break;
    case 0x6002b:
        trace.info(sNadTemperatureState);
        if (mSGTelephonyDevicePhoneProxyPtr->temperatureStateState() == 2) {
            value = temperatureStateName(this, mSGTelephonyDevicePhoneProxyPtr->getTemperatureState(m_60));
            m_status = ENG_OK;
        } else {
            trace.info(sInvalid);
        }
        break;
    case 0x60042: {
        trace.info(sSerialNumHandset1);
        CBthsInfo info = mSPHBthsHmiCtrlProxy1Ptr->getBthsInfo(m_60);
        if (m_60 == 2) {
            trace.info(sDataForSerialNumHandset1IsData);
            value = info.m_serialNumber;
            if (trace.isEnabled(64))
                trace.debug(sSerialNumHandset12, value.c_str());
            if (trace.isEnabled(64))
                trace.debug(sTheLengthOfSerialNumberHandset1, value.length());
            if ((unsigned)info.m_serialNumber.length() < 20) {
                int missing = 20 - info.m_serialNumber.length();
                for (int i = 1; i <= missing; i++)
                    value.append(sText);
                if (trace.isEnabled(64))
                    trace.debug(sTheNewLengthOfSerialNumberHandset1, value.length());
                if (trace.isEnabled(64))
                    trace.debug(sNewSerialNumHandset1, value.c_str());
            }
            m_status = ENG_OK;
        } else {
            CHBString dashes(sText2);
        }
        break;
    }
    case 0x60043: {
        trace.info(sSerialNumHandset2);
        CBthsInfo info = mSPHBthsHmiCtrlProxy2Ptr->getBthsInfo(m_60);
        if (m_60 == 2) {
            trace.info(sDataForSerialNumHandset2IsData);
            value = info.m_serialNumber;
            if (trace.isEnabled(64))
                trace.debug(sSerialNumHandset22, value.c_str());
            if (trace.isEnabled(64))
                trace.debug(sTheLengthOfSerialNumberHandset2, value.length());
            if ((unsigned)value.length() < 20) {
                int missing = 20 - value.length();
                for (int i = 1; i <= missing; i++)
                    value.append(sText);
                if (trace.isEnabled(64))
                    trace.debug(sTheNewLengthOfSerialNumberHandset2, value.length());
                if (trace.isEnabled(64))
                    trace.debug(sNewSerialNumHandset2, value.c_str());
            }
            m_status = ENG_OK;
        } else {
            CHBString dashes(sText2);
        }
        break;
    }
    case 0x60044: {
        trace.info(sSystemnameHandset1);
        CBthsInfo info = mSPHBthsHmiCtrlProxy1Ptr->getBthsInfo(m_60);
        if (m_60 == 2) {
            trace.info(sDataForSystemnameHandset1IsDataOk);
            value = info.m_systemName;
            if (trace.isEnabled(64))
                trace.debug(sSystemnameHandset12, value.c_str());
            if (trace.isEnabled(64))
                trace.debug(sTheLengthOfSystemNameHandset1, value.length());
            if ((unsigned)value.length() < 13) {
                int missing = 13 - value.length();
                for (int i = 1; i <= missing; i++)
                    value.append(sText);
                if (trace.isEnabled(64))
                    trace.debug(sTheNewLengthOfSystemNameHandset1, value.length());
                if (trace.isEnabled(64))
                    trace.debug(sNewSystemnameHandset1, value.c_str());
            }
            m_status = ENG_OK;
        } else {
            CHBString dashes(sText3);
        }
        break;
    }
    case 0x60045: {
        trace.info(sSystemnameHandset2);
        CBthsInfo info = mSPHBthsHmiCtrlProxy2Ptr->getBthsInfo(m_60);
        if (m_60 == 2) {
            trace.info(sDataForSystemnameHandset2IsDataOk);
            value = info.m_systemName;
            if (trace.isEnabled(64))
                trace.debug(sSystemnameHandset22, value.c_str());
            if (trace.isEnabled(64))
                trace.debug(sTheLengthOfSystemNameHandset2, value.length());
            if ((unsigned)value.length() < 13) {
                int missing = 13 - value.length();
                for (int i = 1; i <= missing; i++)
                    value.append(sText);
                if (trace.isEnabled(64))
                    trace.debug(sTheNewLengthOfSystemNameHandset2, value.length());
                if (trace.isEnabled(64))
                    trace.debug(sNewSystemnameHandset2, value.c_str());
            }
            m_status = ENG_OK;
        } else {
            CHBString dashes(sText3);
        }
        break;
    }
    case 0x60046: {
        trace.info(sHwVersionNumHandset1);
        CBthsInfo info = mSPHBthsHmiCtrlProxy1Ptr->getBthsInfo(m_60);
        if (m_60 == 2) {
            trace.info(sDataForHwVersionNumHandset1Is);
            value = info.m_hardwareVersion;
            if (trace.isEnabled(64))
                trace.debug(sHwVersionNumHandset12, value.c_str());
            if (trace.isEnabled(64))
                trace.debug(sTheLengthOfHwVersionNumberHandset1, value.length());
            if ((unsigned)value.length() < 3) {
                int missing = 3 - value.length();
                for (int i = 1; i <= missing; i++)
                    value.append(sText);
                if (trace.isEnabled(64))
                    trace.debug(sTheNewLengthOfHwVersionNumber, value.length());
                if (trace.isEnabled(64))
                    trace.debug(sNewHwVersionNumHandset1, value.c_str());
            }
            m_status = ENG_OK;
        } else {
            CHBString dashes(sText4);
        }
        break;
    }
    case 0x60047: {
        trace.info(sHwVersionNumHandset2);
        CBthsInfo info = mSPHBthsHmiCtrlProxy2Ptr->getBthsInfo(m_60);
        if (m_60 == 2) {
            trace.info(sDataForHwVersionNumHandset2Is);
            value = info.m_hardwareVersion;
            if (trace.isEnabled(64))
                trace.debug(sHwVersionNumHandset22, value.c_str());
            if (trace.isEnabled(64))
                trace.debug(sTheLengthOfHwVersionNumberHandset2, value.length());
            if ((unsigned)value.length() < 3) {
                int missing = 3 - value.length();
                for (int i = 1; i <= missing; i++)
                    value.append(sText);
                if (trace.isEnabled(64))
                    trace.debug(sTheNewLengthOfHwVersionNumber2, value.length());
                if (trace.isEnabled(64))
                    trace.debug(sNewHwVersionNumHandset2, value.c_str());
            }
            m_status = ENG_OK;
        } else {
            CHBString dashes(sText4);
        }
        break;
    }
    case 0x60048: {
        trace.info(sHwNumberHandset1);
        CBthsInfo info = mSPHBthsHmiCtrlProxy1Ptr->getBthsInfo(m_60);
        if (m_60 == 2) {
            trace.info(sDataForHwNumberHandset1IsData);
            value = info.m_hardwareNumber;
            if (trace.isEnabled(64))
                trace.debug(sHwNumberHandset12, value.c_str());
            if (trace.isEnabled(64))
                trace.debug(sTheLengthOfHwNumberHandset1, value.length());
            if ((unsigned)value.length() < 11) {
                int missing = 11 - value.length();
                for (int i = 1; i <= missing; i++)
                    value.append(sText);
                if (trace.isEnabled(64))
                    trace.debug(sTheNewLengthOfHwNumberHandset1, value.length());
                if (trace.isEnabled(64))
                    trace.debug(sNewHwNumberHandset1, value.c_str());
            }
            m_status = ENG_OK;
        } else {
            CHBString dashes(sText5);
        }
        break;
    }
    case 0x60049: {
        trace.info(sHwNumberHandset2);
        CBthsInfo info = mSPHBthsHmiCtrlProxy2Ptr->getBthsInfo(m_60);
        if (m_60 == 2) {
            trace.info(sDataForHwNumberHandset2IsData);
            value = info.m_hardwareNumber;
            if (trace.isEnabled(64))
                trace.debug(sHwNumberHandset22, value.c_str());
            if (trace.isEnabled(64))
                trace.debug(sTheLengthOfHwNumberHandset2, value.length());
            if ((unsigned)value.length() < 11) {
                int missing = 11 - value.length();
                for (int i = 1; i <= missing; i++)
                    value.append(sText);
                if (trace.isEnabled(64))
                    trace.debug(sTheNewLengthOfHwNumberHandset2, value.length());
                if (trace.isEnabled(64))
                    trace.debug(sNewHwNumberHandset2, value.c_str());
            }
            m_status = ENG_OK;
        } else {
            CHBString dashes(sText5);
        }
        break;
    }
    case 0x6004a: {
        trace.info(sSwVersionHandset1);
        CBthsInfo info = mSPHBthsHmiCtrlProxy1Ptr->getBthsInfo(m_60);
        if (m_60 == 2) {
            trace.info(sDataForSwVersionHandset1IsData);
            value = info.m_softwareVersion;
            if (trace.isEnabled(64))
                trace.debug(sSwVersionHandset12, value.c_str());
            if (trace.isEnabled(64))
                trace.debug(sTheLengthOfSwVersionNumberHandset1, value.length());
            if ((unsigned)value.length() < 4) {
                int missing = 4 - value.length();
                for (int i = 1; i <= missing; i++)
                    value.append(sText);
                if (trace.isEnabled(64))
                    trace.debug(sTheNewLengthOfSwVersionNumber, value.length());
                if (trace.isEnabled(64))
                    trace.debug(sNewSwVersionHandset1, value.c_str());
            }
            m_status = ENG_OK;
        } else {
            CHBString dashes(sText6);
        }
        break;
    }
    case 0x6004b: {
        trace.info(sSwVersionHandset2);
        CBthsInfo info = mSPHBthsHmiCtrlProxy2Ptr->getBthsInfo(m_60);
        if (m_60 == 2) {
            trace.info(sDataForSwVersionHandset2IsData);
            value = info.m_softwareVersion;
            if (trace.isEnabled(64))
                trace.debug(sSwVersionHandset22, value.c_str());
            if (trace.isEnabled(64))
                trace.debug(sTheLengthOfSwVersionNumberHandset2, value.length());
            if ((unsigned)value.length() < 4) {
                int missing = 4 - value.length();
                for (int i = 1; i <= missing; i++)
                    value.append(sText);
                if (trace.isEnabled(64))
                    trace.debug(sTheNewLengthOfSwVersionNumber2, value.length());
                if (trace.isEnabled(64))
                    trace.debug(sNewSwVersionHandset2, value.c_str());
            }
            m_status = ENG_OK;
        } else {
            CHBString dashes(sText6);
        }
        break;
    }
    case 0x6004c: {
        trace.info(sSparePartNumHandset1);
        CBthsInfo info = mSPHBthsHmiCtrlProxy1Ptr->getBthsInfo(m_60);
        if (m_60 == 2) {
            trace.info(sDataForSparePartNumHandset1Is);
            value = info.m_sparePartNumber;
            if (trace.isEnabled(64))
                trace.debug(sSparePartNumHandset12, value.c_str());
            if (trace.isEnabled(64))
                trace.debug(sTheLengthOfSparePartNumberHandset1, value.length());
            if ((unsigned)value.length() < 11) {
                int missing = 11 - value.length();
                for (int i = 1; i <= missing; i++)
                    value.append(sText);
                if (trace.isEnabled(64))
                    trace.debug(sTheNewLengthOfSparePartNumber, value.length());
                if (trace.isEnabled(64))
                    trace.debug(sNewSparePartNumHandset1, value.c_str());
            }
            m_status = ENG_OK;
        } else {
            CHBString dashes(sText5);
        }
        break;
    }
    case 0x6004d: {
        trace.info(sSparePartNumHandset2);
        CBthsInfo info = mSPHBthsHmiCtrlProxy2Ptr->getBthsInfo(m_60);
        if (m_60 == 2) {
            trace.info(sDataForSparePartNumHandset2Is);
            value = info.m_sparePartNumber;
            if (trace.isEnabled(64))
                trace.debug(sSparePartNumHandset22, value.c_str());
            if (trace.isEnabled(64))
                trace.debug(sTheLengthOfSparePartNumberHandset2, value.length());
            if ((unsigned)value.length() < 11) {
                int missing = 11 - value.length();
                for (int i = 1; i <= missing; i++)
                    value.append(sText);
                if (trace.isEnabled(64))
                    trace.debug(sTheNewLengthOfSparePartNumber2, value.length());
                if (trace.isEnabled(64))
                    trace.debug(sNewSparePartNumHandset2, value.c_str());
            }
            m_status = ENG_OK;
        } else {
            CHBString dashes(sText5);
        }
        break;
    }
    default:
        trace.info(sNotInTheRequestReadStringSwitchKey);
        m_listener->responseReadString(1, key, value, 2);
        break;
    }
    switch (m_status) {
    case ENG_TRANSACTION_FAILED:
        trace.info(sRequestReadStringDataForKeyIsNotAvailable, key);
        break;
    case ENG_OK:
        trace.info(sRequestReadStringDataForKeyIsAvailable, key);
        break;
    default:
        trace.info(sRequestReadStringKeyIsInvalid, key);
        break;
    }
    if (trace.isEnabled(64))
        trace.debug(sOutput, value.c_str());
    m_listener->responseReadString(1, key, value, m_status);
}
