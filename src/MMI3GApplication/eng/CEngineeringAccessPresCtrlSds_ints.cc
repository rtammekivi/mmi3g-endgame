/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN7CHBListI9CHBStringEC1ERKS1_=0x0806c508 */
#include "CEngineeringAccessPresCtrlSds.h"

extern const CHBTraceInfo traceRequestWriteInt __asm__("d_09d04754");
extern const CHBTraceInfo traceRequestReadInt __asm__("d_09d04748");
extern const char sRequestWriteIntKeyValue[] __asm__("s_096d9600");
extern const char sMic1RecordDeactivated[] __asm__("s_096d9644");
extern const char sMic1RecordActivated[] __asm__("s_096d965c");
extern const char sRefChanelRecordDeactivated[] __asm__("s_096d9674");
extern const char sRefChanelRecordActivated[] __asm__("s_096d9694");
extern const char sNadUl1RecordDeactivated[] __asm__("s_096d96b0");
extern const char sNadUl1RecordActivated[] __asm__("s_096d96cc");
extern const char sNadUl2RecordDeactivated[] __asm__("s_096d96e8");
extern const char sNadUl2RecordActivated[] __asm__("s_096d9704");
extern const char sNadRefRecordDeactivated[] __asm__("s_096d9720");
extern const char sNadRefRecordActivated[] __asm__("s_096d973c");
extern const char sNadDlRecordDeactivated[] __asm__("s_096d9758");
extern const char sNadDlRecordActivated[] __asm__("s_096d9774");
extern const char sBtUl1RecordDeactivated[] __asm__("s_096d978c");
extern const char sBtUl1RecordActivated[] __asm__("s_096d97a8");
extern const char sBtUl2RecordDeactivated[] __asm__("s_096d97c0");
extern const char sBtUl2RecordActivated[] __asm__("s_096d97dc");
extern const char sBtRefRecordDeactivated[] __asm__("s_096d97f4");
extern const char sBtRefRecordActivated[] __asm__("s_096d9810");
extern const char sBtDlRecordDeactivated[] __asm__("s_096d9828");
extern const char sBtDlRecordActivated[] __asm__("s_096d9844");
extern const char sBthsUlRecordDeactivated[] __asm__("s_096d985c");
extern const char sBthsUlRecordActivated[] __asm__("s_096d9878");
extern const char sBthsDlRecordDeactivated[] __asm__("s_096d9894");
extern const char sBthsDlRecordActivated[] __asm__("s_096d98b0");
extern const char sRequestWriteIntInvalidKey[] __asm__("s_096d98cc");
extern const char sRequestReadIntKey[] __asm__("s_096d9c84");
extern const char sClippingCounter[] __asm__("s_096d9cbc");
extern const char sClippingCounter2[] __asm__("s_096d9cd0");
extern const char sMicValueIsEmpty[] __asm__("s_096d9ce8");
extern const char sMicMinLevel[] __asm__("s_096d9cfc");
extern const char sMicMinLevel2[] __asm__("s_096d9d0c");
extern const char sMicMaxLevel[] __asm__("s_096d9d20");
extern const char sMicMaxLevel2[] __asm__("s_096d9d30");
extern const char sLastRecognizedConfidenceTheState[] __asm__("s_096d9d44");
extern const char sLastRecognizedConfidenceIsNotAvailable[] __asm__("s_096d9d74");
extern const char sMic1Record[] __asm__("s_096d9da0");
extern const char sRefChanelRecord[] __asm__("s_096d9dac");
extern const char sNadUl1Record[] __asm__("s_096d9dc0");
extern const char sNadUl2Record[] __asm__("s_096d9dd0");
extern const char sNadRefRecord[] __asm__("s_096d9de0");
extern const char sNadDlRecord[] __asm__("s_096d9df0");
extern const char sBtUl1Record[] __asm__("s_096d9e00");
extern const char sBtUl2Record[] __asm__("s_096d9e10");
extern const char sBtRefRecord[] __asm__("s_096d9e20");
extern const char sBtDlRecord[] __asm__("s_096d9e30");
extern const char sBthsUlRecord[] __asm__("s_096d9e40");
extern const char sBthsDlRecord[] __asm__("s_096d9e50");
extern const char sStoredVoiceEnrollmentRadio[] __asm__("s_096d9e60");
extern const char sStoredVoiceEnrollmentRadio2[] __asm__("s_096d9e80");
extern const char sStoredVoiceEnrollmentCd[] __asm__("s_096d9ea4");
extern const char sStoredVoiceEnrollmentCd2[] __asm__("s_096d9ec0");
extern const char sStoredVoiceEnrollmentAddrBook[] __asm__("s_096d9ee0");
extern const char sStoredVoiceEnrollmentAddrBook2[] __asm__("s_096d9f04");
extern const char sRequestReadIntDataForKeyIsNotAvailable[] __asm__("s_096d9f2c");
extern const char sRequestReadIntDataForKeyIsAvailable[] __asm__("s_096d9f98");
extern const char sRequestReadIntKeyIsInvalid[] __asm__("s_096d9fec");
extern const char sRequestReadIntPointerToCDiagnoseSpeechProxyCreateProxySSSDiagnoseIs[] __asm__("s_096da034");

extern "C" int atoi(const char *text) __asm__("FUN_0804c9d8");

void CEngineeringAccessPresCtrlSds::requestWriteInt(const EngKey &key, const int &value)
{
    CHBTrace trace(&traceRequestWriteInt);
    trace.info(sRequestWriteIntKeyValue, key, value);
    switch (key) {
    case 0xd0026:
        if (value == 0) {
            trace.info(sMic1RecordDeactivated);
            mActiveAudioArrayForRecord[0] = 0;
        } else {
            trace.info(sMic1RecordActivated);
            mActiveAudioArrayForRecord[0] = 1;
        }
        m_listener->responseWriteInt(1, key, 0);
        break;
    case 0xd0027:
        if (value == 0) {
            trace.info(sRefChanelRecordDeactivated);
            mActiveAudioArrayForRecord[1] = 0;
        } else {
            trace.info(sRefChanelRecordActivated);
            mActiveAudioArrayForRecord[1] = 1;
        }
        m_listener->responseWriteInt(1, key, 0);
        break;
    case 0xd0028:
        if (value == 0) {
            trace.info(sNadUl1RecordDeactivated);
            mActiveAudioArrayForRecord[2] = 0;
        } else {
            trace.info(sNadUl1RecordActivated);
            mActiveAudioArrayForRecord[2] = 1;
        }
        m_listener->responseWriteInt(1, key, 0);
        break;
    case 0xd0029:
        if (value == 0) {
            trace.info(sNadUl2RecordDeactivated);
            mActiveAudioArrayForRecord[3] = 0;
        } else {
            trace.info(sNadUl2RecordActivated);
            mActiveAudioArrayForRecord[3] = 1;
        }
        m_listener->responseWriteInt(1, key, 0);
        break;
    case 0xd002a:
        if (value == 0) {
            trace.info(sNadRefRecordDeactivated);
            mActiveAudioArrayForRecord[4] = 0;
        } else {
            trace.info(sNadRefRecordActivated);
            mActiveAudioArrayForRecord[4] = 1;
        }
        m_listener->responseWriteInt(1, key, 0);
        break;
    case 0xd002b:
        if (value == 0) {
            trace.info(sNadDlRecordDeactivated);
            mActiveAudioArrayForRecord[5] = 0;
        } else {
            trace.info(sNadDlRecordActivated);
            mActiveAudioArrayForRecord[5] = 1;
        }
        m_listener->responseWriteInt(1, key, 0);
        break;
    case 0xd002c:
        if (value == 0) {
            trace.info(sBtUl1RecordDeactivated);
            mActiveAudioArrayForRecord[6] = 0;
        } else {
            trace.info(sBtUl1RecordActivated);
            mActiveAudioArrayForRecord[6] = 1;
        }
        m_listener->responseWriteInt(1, key, 0);
        break;
    case 0xd002d:
        if (value == 0) {
            trace.info(sBtUl2RecordDeactivated);
            mActiveAudioArrayForRecord[7] = 0;
        } else {
            trace.info(sBtUl2RecordActivated);
            mActiveAudioArrayForRecord[7] = 1;
        }
        m_listener->responseWriteInt(1, key, 0);
        break;
    case 0xd002e:
        if (value == 0) {
            trace.info(sBtRefRecordDeactivated);
            mActiveAudioArrayForRecord[8] = 0;
        } else {
            trace.info(sBtRefRecordActivated);
            mActiveAudioArrayForRecord[8] = 1;
        }
        m_listener->responseWriteInt(1, key, 0);
        break;
    case 0xd002f:
        if (value == 0) {
            trace.info(sBtDlRecordDeactivated);
            mActiveAudioArrayForRecord[9] = 0;
        } else {
            trace.info(sBtDlRecordActivated);
            mActiveAudioArrayForRecord[9] = 1;
        }
        m_listener->responseWriteInt(1, key, 0);
        break;
    case 0xd0030:
        if (value == 0) {
            trace.info(sBthsUlRecordDeactivated);
            mActiveAudioArrayForRecord[10] = 0;
        } else {
            trace.info(sBthsUlRecordActivated);
            mActiveAudioArrayForRecord[10] = 1;
        }
        m_listener->responseWriteInt(1, key, 0);
        break;
    case 0xd0031:
        if (value == 0) {
            trace.info(sBthsDlRecordDeactivated);
            mActiveAudioArrayForRecord[11] = 0;
        } else {
            trace.info(sBthsDlRecordActivated);
            mActiveAudioArrayForRecord[11] = 1;
        }
        m_listener->responseWriteInt(1, key, 0);
        break;
    default:
        trace.info(sRequestWriteIntInvalidKey);
        m_listener->responseWriteInt(1, key, ENG_INVALID_KEY);
        break;
    }
}

void CEngineeringAccessPresCtrlSds::requestReadInt(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadInt);
    trace.info(sRequestReadIntKey, key);
    int value = 0;
    m_status = ENG_TRANSACTION_FAILED;
    if (mDiagnoseSpeechProxyPtr) {
        switch (key) {
        case 0xd0003: {
            trace.info(sClippingCounter);
            const CHBList<CHBString> levels = mDiagnoseSpeechProxyPtr->getMicLevels(m_60);
            if (m_60 == 2) {
                if (levels.count()) {
                    value = atoi(levels[1].c_str());
                    trace.info(sClippingCounter2, value);
                    m_status = ENG_OK;
                } else {
                    trace.info(sMicValueIsEmpty);
                }
            }
            break;
        }
        case 0xd0004: {
            trace.info(sMicMinLevel);
            const CHBList<CHBString> levels = mDiagnoseSpeechProxyPtr->getMicLevels(m_60);
            if (m_60 == 2) {
                if (levels.count()) {
                    value = atoi(levels[3].c_str()) + 0x8000;
                    trace.info(sMicMinLevel2, value);
                    m_status = ENG_OK;
                } else {
                    trace.info(sMicValueIsEmpty);
                }
            }
            break;
        }
        case 0xd0005: {
            trace.info(sMicMaxLevel);
            const CHBList<CHBString> levels = mDiagnoseSpeechProxyPtr->getMicLevels(m_60);
            if (m_60 == 2) {
                if (levels.count()) {
                    value = atoi(levels[2].c_str()) + 0x8000;
                    trace.info(sMicMaxLevel2, value);
                    m_status = ENG_OK;
                } else {
                    trace.info(sMicValueIsEmpty);
                }
            }
            break;
        }
        case 0xd0037: {
            int state = mDiagnoseSpeechProxyPtr->getConfidenceState();
            if (state == 2) {
                value = mDiagnoseSpeechProxyPtr->getConfidence(state);
                trace.info(sLastRecognizedConfidenceTheState, value, state);
                m_status = ENG_OK;
            } else {
                trace.info(sLastRecognizedConfidenceIsNotAvailable);
                m_status = 6;
            }
            break;
        }
        case 0xd0026:
            trace.info(sMic1Record);
            value = mActiveAudioArrayForRecord[0];
            m_status = ENG_OK;
            break;
        case 0xd0027:
            trace.info(sRefChanelRecord);
            value = mActiveAudioArrayForRecord[1];
            m_status = ENG_OK;
            break;
        case 0xd0028:
            trace.info(sNadUl1Record);
            value = mActiveAudioArrayForRecord[2];
            m_status = ENG_OK;
            break;
        case 0xd0029:
            trace.info(sNadUl2Record);
            value = mActiveAudioArrayForRecord[3];
            m_status = ENG_OK;
            break;
        case 0xd002a:
            trace.info(sNadRefRecord);
            value = mActiveAudioArrayForRecord[4];
            m_status = ENG_OK;
            break;
        case 0xd002b:
            trace.info(sNadDlRecord);
            value = mActiveAudioArrayForRecord[5];
            m_status = ENG_OK;
            break;
        case 0xd002c:
            trace.info(sBtUl1Record);
            value = mActiveAudioArrayForRecord[6];
            m_status = ENG_OK;
            break;
        case 0xd002d:
            trace.info(sBtUl2Record);
            value = mActiveAudioArrayForRecord[7];
            m_status = ENG_OK;
            break;
        case 0xd002e:
            trace.info(sBtRefRecord);
            value = mActiveAudioArrayForRecord[8];
            m_status = ENG_OK;
            break;
        case 0xd002f:
            trace.info(sBtDlRecord);
            value = mActiveAudioArrayForRecord[9];
            m_status = ENG_OK;
            break;
        case 0xd0030:
            trace.info(sBthsUlRecord);
            value = mActiveAudioArrayForRecord[10];
            m_status = ENG_OK;
            break;
        case 0xd0031:
            trace.info(sBthsDlRecord);
            value = mActiveAudioArrayForRecord[11];
            m_status = ENG_OK;
            break;
        case 0xd0018: {
            trace.info(sStoredVoiceEnrollmentRadio);
            unsigned short enrollments = mDiagnoseSpeechProxyPtr->getRadioEnrollments(m_60);
            if (m_60 == 2) {
                value = enrollments;
                trace.info(sStoredVoiceEnrollmentRadio2, value);
                m_status = ENG_OK;
            }
            break;
        }
        case 0xd0019: {
            trace.info(sStoredVoiceEnrollmentCd);
            unsigned short enrollments = mDiagnoseSpeechProxyPtr->getCdEnrollments(m_60);
            if (m_60 == 2) {
                value = enrollments;
                trace.info(sStoredVoiceEnrollmentCd2, value);
                m_status = ENG_OK;
            }
            break;
        }
        case 0xd001a: {
            trace.info(sStoredVoiceEnrollmentAddrBook);
            unsigned short enrollments = mDiagnoseSpeechProxyPtr->getAddressBookEnrollments(m_60);
            if (m_60 == 2) {
                value = enrollments;
                trace.info(sStoredVoiceEnrollmentAddrBook2, value);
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
    } else {
        trace.error(sRequestReadIntPointerToCDiagnoseSpeechProxyCreateProxySSSDiagnoseIs);
    }
}
