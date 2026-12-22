/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CEngineeringAccessPresCtrlSds.h"

extern const CHBTraceInfo traceRequestReadString __asm__("d_09d04724");
extern const char sRequestReadStringKey[] __asm__("s_096d99a0");
extern const char sLastCommand[] __asm__("s_096d99dc");
extern const char sStringTtsPhrase[] __asm__("s_096d99ec");
extern const char sSssVersion[] __asm__("s_096d9a00");
extern const char sLastRuleTheState[] __asm__("s_096d9a0c");
extern const char sLastRuleIsNotAvailable[] __asm__("s_096d9a28");
extern const char sNotAvailable[] __asm__("s_096d9a44");
extern const char sLastRecognizedWordTheState[] __asm__("s_096d9a54");
extern const char sLastRecognizedWordIsNotAvailable[] __asm__("s_096d9a7c");
extern const char sLastNotEnrolledWordTheState[] __asm__("s_096d9aa4");
extern const char sLastNotEnrolledWordIsNotAvailable[] __asm__("s_096d9ad0");
extern const char sDialogVersionTheState[] __asm__("s_096d9af8");
extern const char sDialogVersionIsNotAvailable[] __asm__("s_096d9b1c");
extern const char sCurrentLanguageTheState[] __asm__("s_096d9b3c");
extern const char sCurrentLanguageIsNotAvailable[] __asm__("s_096d9b60");
extern const char sMinAmplitude[] __asm__("s_096d9b84");
extern const char sCurrentGsfStringTheState[] __asm__("s_096d9b94");
extern const char sMaxAmplitude[] __asm__("s_096d9bbc");
extern const char sCurrentGsfStringIsNotAvailable[] __asm__("s_096d9bcc");
extern const char sCommand[] __asm__("s_096d9bf0");
extern const char sCommand2[] __asm__("s_096d9bfc");
extern const char sGetSLastRecognizedWordWasInvalid[] __asm__("s_096d9c0c");
extern const char sInvalidKey[] __asm__("s_096d9c30");
extern const char sPointerToCDiagnoseSpeechProxyCreateProxySSSDiagnoseIs0[] __asm__("s_096d9c3c");

void CEngineeringAccessPresCtrlSds::requestReadString(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadString);
    trace.info(sRequestReadStringKey, key);
    if (mDiagnoseSpeechProxyPtr) {
        switch (key) {
        case 0xd0000:
            trace.info(sLastCommand);
            mSPHPersistenceProxyPtr->requestReadBuffer(0, 0x2042c);
            break;
        case 0xd0007:
            trace.info(sStringTtsPhrase);
            mSPHPersistenceProxyPtr->requestReadBuffer(0, 0x20433);
            break;
        case 0xd000a:
            trace.info(sSssVersion);
            mSPHPersistenceProxyPtr->requestReadBuffer(0, 0x20437);
            break;
        case 0xd0001:
            if (mDiagnoseSpeechProxyPtr->isRuleValid()) {
                int state;
                CHBString text(mDiagnoseSpeechProxyPtr->getRule(state));
                if (trace.isEnabled(64))
                    trace.debug(sLastRuleTheState, text.c_str(), state);
                m_listener->responseReadString(1, key, text, 0);
            } else {
                trace.info(sLastRuleIsNotAvailable);
                m_listener->responseReadString(1, key, CHBString(sNotAvailable), 6);
            }
            break;
        case 0xd0035:
            if (mDiagnoseSpeechProxyPtr->isWordValid()) {
                int state;
                CHBString text(mDiagnoseSpeechProxyPtr->getWord(state));
                if (trace.isEnabled(64))
                    trace.debug(sLastRecognizedWordTheState, text.c_str(), state);
                m_listener->responseReadString(1, key, text, 0);
            } else {
                trace.info(sLastRecognizedWordIsNotAvailable);
                m_listener->responseReadString(1, key, CHBString(sNotAvailable), 6);
            }
            break;
        case 0xd0038:
            if (mDiagnoseSpeechProxyPtr->areUnknownWordsValid()) {
                int state;
                CHBString text(mDiagnoseSpeechProxyPtr->getUnknownWords(state)[0]);
                if (trace.isEnabled(64))
                    trace.debug(sLastNotEnrolledWordTheState, text.c_str(), state);
                m_listener->responseReadString(1, key, text, 0);
            } else {
                trace.info(sLastNotEnrolledWordIsNotAvailable);
                m_listener->responseReadString(1, key, CHBString(sNotAvailable), 6);
            }
            break;
        case 0xd0009:
            if (mDiagnoseSpeechProxyPtr->isDialogVersionValid()) {
                int state;
                CHBString text(mDiagnoseSpeechProxyPtr->getDialogVersion(state));
                if (trace.isEnabled(64))
                    trace.debug(sDialogVersionTheState, text.c_str(), state);
                m_listener->responseReadString(1, key, text, 0);
            } else {
                trace.info(sDialogVersionIsNotAvailable);
                m_listener->responseReadString(1, key, CHBString(sNotAvailable), 6);
            }
            break;
        case 0xd000b:
            if (mDiagnoseSpeechProxyPtr->isLanguageValid()) {
                int state;
                CHBString text(mDiagnoseSpeechProxyPtr->getLanguage(state));
                if (trace.isEnabled(64))
                    trace.debug(sCurrentLanguageTheState, text.c_str(), state);
                m_listener->responseReadString(1, key, text, 0);
            } else {
                trace.info(sCurrentLanguageIsNotAvailable);
                m_listener->responseReadString(1, key, CHBString(sNotAvailable), 6);
            }
            break;
        case 0xd0034:
            if (mDiagnoseSpeechProxyPtr->isGsfStringValid()) {
                trace.info(sMinAmplitude);
                int state;
                CHBString text(mDiagnoseSpeechProxyPtr->getGsfString(state));
                if (trace.isEnabled(64))
                    trace.debug(sCurrentGsfStringTheState, text.c_str(), state);
                m_listener->responseReadString(1, key, text, 0);
            } else {
                trace.info(sMaxAmplitude);
                trace.info(sCurrentGsfStringIsNotAvailable);
                m_listener->responseReadString(1, key, CHBString(sNotAvailable), 6);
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
                m_listener->responseReadString(1, key, text, 0);
            } else {
                trace.info(sGetSLastRecognizedWordWasInvalid);
                m_listener->responseReadString(1, key, text, 4);
            }
            break;
        }
        default: {
            CHBString text(sInvalidKey);
            m_listener->responseReadString(1, key, text, ENG_INVALID_KEY);
            break;
        }
        }
    } else {
        trace.error(sPointerToCDiagnoseSpeechProxyCreateProxySSSDiagnoseIs0);
    }
}
