/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListIcEC1Ev=0x0835cd10 _ZN7CHBListIcED1Ev=0x0835cd58 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN7CHBListI9CHBStringEC1ERKS1_=0x0806c508 */
#include "CEngineeringAccessPresCtrlSds.h"

extern const CHBTraceInfo traceRequestReadBuffer __asm__("d_09d0473c");
extern const char sRequestReadBufferKey[] __asm__("s_096da08c");
extern const char sLastRule[] __asm__("s_096da0c8");
extern const char sVoiceEnrollments[] __asm__("s_096da0d4");
extern const char sClippingCounter[] __asm__("s_096da0e8");
extern const char sMicMinLevel[] __asm__("s_096da0fc");
extern const char sMicMaxLevel[] __asm__("s_096da10c");
extern const char sG2pError[] __asm__("s_096da11c");
extern const char sLanguageList[] __asm__("s_096da128");
extern const char sMicLevel[] __asm__("s_096da138");
extern const char sMicLevelIsNotAvailable[] __asm__("s_096da144");
extern const char sCommand[] __asm__("s_096d9bf0");
extern const char sCommand2[] __asm__("s_096d9bfc");
extern const char sRules1[] __asm__("s_096da160");
extern const char sRules12[] __asm__("s_096da16c");
extern const char sRules2[] __asm__("s_096da17c");
extern const char sRules22[] __asm__("s_096da188");
extern const char sRules3[] __asm__("s_096da198");
extern const char sRules32[] __asm__("s_096da1a4");
extern const char sRules4[] __asm__("s_096da1b4");
extern const char sRules42[] __asm__("s_096da1c0");
extern const char sRules5[] __asm__("s_096da1d0");
extern const char sRules52[] __asm__("s_096da1dc");
extern const char sRules6[] __asm__("s_096da1ec");
extern const char sRules62[] __asm__("s_096da1f8");
extern const char sRules7[] __asm__("s_096da208");
extern const char sRules72[] __asm__("s_096da214");
extern const char sRules8[] __asm__("s_096da224");
extern const char sRules82[] __asm__("s_096da230");
extern const char sRules9[] __asm__("s_096da240");
extern const char sRules92[] __asm__("s_096da24c");
extern const char sRules10[] __asm__("s_096da25c");
extern const char sRules102[] __asm__("s_096da268");
extern const char sG2pErrorLastAddrBookIndex[] __asm__("s_096da278");
extern const char sG2pErrorLastAddrBook[] __asm__("s_096da2a0");
extern const char sNotInTheSwitch[] __asm__("s_096da2c0");
extern const char sRequestReadBufferDataForKeyIsNotAvailable[] __asm__("s_096da2d4");
extern const char sRequestReadBufferDataForKeyIsAvailable[] __asm__("s_096da32c");
extern const char sRequestReadBufferKeyIsInvalid[] __asm__("s_096da380");
extern const char sPointerToCDiagnoseSpeechProxyCreateProxySSSDiagnoseIs0[] __asm__("s_096d9c3c");

void CEngineeringAccessPresCtrlSds::requestReadBuffer(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadBuffer);
    trace.info(sRequestReadBufferKey, key);
    if (mDiagnoseSpeechProxyPtr) {
        CHBList<char> buffer;
        hbBufferResize(&buffer, 0, 0);
        m_status = ENG_TRANSACTION_FAILED;
        switch (key) {
        case 0xd0001:
            trace.info(sLastRule);
            mSPHPersistenceProxyPtr->requestReadArray(0, 0x2042d);
            break;
        case 0xd0002:
            trace.info(sVoiceEnrollments);
            mSPHPersistenceProxyPtr->requestReadArray(0, 0x2042e);
            break;
        case 0xd0003:
            trace.info(sClippingCounter);
            mSPHPersistenceProxyPtr->requestReadArray(0, 0x2042f);
            break;
        case 0xd0004:
            trace.info(sMicMinLevel);
            mSPHPersistenceProxyPtr->requestReadArray(0, 0x20430);
            break;
        case 0xd0005:
            trace.info(sMicMaxLevel);
            mSPHPersistenceProxyPtr->requestReadArray(0, 0x20431);
            break;
        case 0xd0008:
            trace.info(sG2pError);
            mSPHPersistenceProxyPtr->requestReadArray(0, 0x20434);
            break;
        case 0xd000c:
            trace.info(sLanguageList);
            if (mDiagnoseSpeechProxyPtr->isLanguageListValid()) {
                int state;
                CHBList<CHBString> list(mDiagnoseSpeechProxyPtr->getLanguageList(state));
                unsigned char count = list.count();
                for (unsigned char i = 0; i < count; i++)
                    hbBufferAppend(&buffer, list[i]);
                hbBufferTerminate(&buffer);
                m_status = ENG_OK;
            } else {
                m_status = 6;
            }
            break;
        case 0xd0036:
            trace.info(sMicLevel);
            if (mDiagnoseSpeechProxyPtr->areMicLevelsValid()) {
                int state;
                CHBList<CHBString> list(mDiagnoseSpeechProxyPtr->getMicLevels(state));
                unsigned char count = list.count();
                for (unsigned char i = 0; i < count; i++)
                    hbBufferAppend(&buffer, list[i]);
                hbBufferTerminate(&buffer);
                m_status = ENG_OK;
            } else {
                trace.info(sMicLevelIsNotAvailable);
                m_status = 6;
            }
            break;
        case 0xd000d: {
            trace.info(sCommand);
            CHBString text = mDiagnoseSpeechProxyPtr->getWord(m_60);
            if (m_60 == 2) {
                if (text.length() > 39u)
                    text = text.left(40);
                if (trace.isEnabled(64))
                    trace.debug(sCommand2, text.c_str());
                hbBufferAppend(&buffer, text);
                hbBufferTerminate(&buffer);
                m_status = ENG_OK;
            } else {
                hbBufferAppend(&buffer, -1);
                hbBufferTerminate(&buffer);
            }
            break;
        }
        case 0xd000e: {
            trace.info(sRules1);
            CHBString text = mDiagnoseSpeechProxyPtr->getRule(m_60);
            if (m_60 == 2) {
                m_recordNames[0] = text.left(40);
                if (trace.isEnabled(64))
                    trace.debug(sRules12, m_recordNames[0].c_str());
                hbBufferAppend(&buffer, text);
                hbBufferTerminate(&buffer);
                m_status = ENG_OK;
            } else {
                hbBufferAppend(&buffer, -1);
                hbBufferTerminate(&buffer);
            }
            break;
        }
        case 0xd000f: {
            trace.info(sRules2);
            CHBString text = mDiagnoseSpeechProxyPtr->getRule(m_60);
            if (m_60 == 2) {
                m_recordNames[1] = text.left(80);
                m_recordNames[1] = m_recordNames[1].mid(40);
                if (trace.isEnabled(64))
                    trace.debug(sRules22, m_recordNames[1].c_str());
                hbBufferAppend(&buffer, m_recordNames[1]);
                hbBufferTerminate(&buffer);
                m_status = ENG_OK;
            } else {
                hbBufferAppend(&buffer, -1);
                hbBufferTerminate(&buffer);
            }
            break;
        }
        case 0xd0010: {
            trace.info(sRules3);
            CHBString text = mDiagnoseSpeechProxyPtr->getRule(m_60);
            if (m_60 == 2) {
                m_recordNames[2] = text.left(120);
                m_recordNames[2] = m_recordNames[2].mid(40);
                if (trace.isEnabled(64))
                    trace.debug(sRules32, m_recordNames[2].c_str());
                hbBufferAppend(&buffer, m_recordNames[2]);
                hbBufferTerminate(&buffer);
                m_status = ENG_OK;
            } else {
                hbBufferAppend(&buffer, -1);
                hbBufferTerminate(&buffer);
            }
            break;
        }
        case 0xd0011: {
            trace.info(sRules4);
            CHBString text = mDiagnoseSpeechProxyPtr->getRule(m_60);
            if (m_60 == 2) {
                m_recordNames[3] = text.left(160);
                m_recordNames[3] = m_recordNames[3].mid(40);
                if (trace.isEnabled(64))
                    trace.debug(sRules42, m_recordNames[3].c_str());
                hbBufferAppend(&buffer, m_recordNames[3]);
                hbBufferTerminate(&buffer);
                m_status = ENG_OK;
            } else {
                hbBufferAppend(&buffer, -1);
                hbBufferTerminate(&buffer);
            }
            break;
        }
        case 0xd0012: {
            trace.info(sRules5);
            CHBString text = mDiagnoseSpeechProxyPtr->getRule(m_60);
            if (m_60 == 2) {
                m_recordNames[4] = text.left(200);
                m_recordNames[4] = m_recordNames[4].mid(40);
                if (trace.isEnabled(64))
                    trace.debug(sRules52, m_recordNames[4].c_str());
                hbBufferAppend(&buffer, m_recordNames[4]);
                hbBufferTerminate(&buffer);
                m_status = ENG_OK;
            } else {
                hbBufferAppend(&buffer, -1);
                hbBufferTerminate(&buffer);
            }
            break;
        }
        case 0xd0013: {
            trace.info(sRules6);
            CHBString text = mDiagnoseSpeechProxyPtr->getRule(m_60);
            if (m_60 == 2) {
                m_recordNames[5] = text.left(240);
                m_recordNames[5] = m_recordNames[5].mid(40);
                if (trace.isEnabled(64))
                    trace.debug(sRules62, m_recordNames[5].c_str());
                hbBufferAppend(&buffer, m_recordNames[5]);
                hbBufferTerminate(&buffer);
                m_status = ENG_OK;
            } else {
                hbBufferAppend(&buffer, -1);
                hbBufferTerminate(&buffer);
            }
            break;
        }
        case 0xd0014: {
            trace.info(sRules7);
            CHBString text = mDiagnoseSpeechProxyPtr->getRule(m_60);
            if (m_60 == 2) {
                m_recordNames[6] = text.left(280);
                m_recordNames[6] = m_recordNames[6].mid(40);
                if (trace.isEnabled(64))
                    trace.debug(sRules72, m_recordNames[6].c_str());
                hbBufferAppend(&buffer, m_recordNames[6]);
                hbBufferTerminate(&buffer);
                m_status = ENG_OK;
            } else {
                hbBufferAppend(&buffer, -1);
                hbBufferTerminate(&buffer);
            }
            break;
        }
        case 0xd0015: {
            trace.info(sRules8);
            CHBString text = mDiagnoseSpeechProxyPtr->getRule(m_60);
            if (m_60 == 2) {
                m_recordNames[7] = text.left(320);
                m_recordNames[7] = m_recordNames[7].mid(40);
                if (trace.isEnabled(64))
                    trace.debug(sRules82, m_recordNames[7].c_str());
                hbBufferAppend(&buffer, m_recordNames[7]);
                hbBufferTerminate(&buffer);
                m_status = ENG_OK;
            } else {
                hbBufferAppend(&buffer, -1);
                hbBufferTerminate(&buffer);
            }
            break;
        }
        case 0xd0016: {
            trace.info(sRules9);
            CHBString text = mDiagnoseSpeechProxyPtr->getRule(m_60);
            if (m_60 == 2) {
                m_recordNames[8] = text.left(360);
                m_recordNames[8] = m_recordNames[8].mid(40);
                if (trace.isEnabled(64))
                    trace.debug(sRules92, m_recordNames[8].c_str());
                hbBufferAppend(&buffer, m_recordNames[8]);
                hbBufferTerminate(&buffer);
                m_status = ENG_OK;
            } else {
                hbBufferAppend(&buffer, -1);
                hbBufferTerminate(&buffer);
            }
            break;
        }
        case 0xd0017: {
            trace.info(sRules10);
            CHBString text = mDiagnoseSpeechProxyPtr->getRule(m_60);
            if (m_60 == 2) {
                m_recordNames[9] = text.mid(40);
                if (trace.isEnabled(64))
                    trace.debug(sRules102, m_recordNames[9].c_str());
                hbBufferAppend(&buffer, m_recordNames[9]);
                hbBufferTerminate(&buffer);
                m_status = ENG_OK;
            } else {
                hbBufferAppend(&buffer, -1);
                hbBufferTerminate(&buffer);
            }
            break;
        }
        case 0xd001c:
        case 0xd001d:
        case 0xd001e:
        case 0xd001f:
        case 0xd0020:
        case 0xd0021:
        case 0xd0022:
        case 0xd0023:
        case 0xd0024:
        case 0xd0025: {
            int index = key - 0xd001c;
            const CHBList<CHBString> &words = mDiagnoseSpeechProxyPtr->getUnknownWords(m_60);
            trace.info(sG2pErrorLastAddrBookIndex, index);
            if (m_60 == 2) {
                if (trace.isEnabled(64))
                    trace.debug(sG2pErrorLastAddrBook, words[index].c_str());
                hbBufferAppend(&buffer, words[index]);
                hbBufferTerminate(&buffer);
                m_status = ENG_OK;
            } else {
                hbBufferAppend(&buffer, -1);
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
        case 6:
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
    } else {
        trace.error(sPointerToCDiagnoseSpeechProxyCreateProxySSSDiagnoseIs0);
    }
}
