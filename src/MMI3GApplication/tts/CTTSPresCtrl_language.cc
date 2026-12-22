/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/telephony */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZNK8CTelListI9CHBStringEixEi=0x080643b4 _ZN9CHBStringC1EPKc=0x08078040 */

#include "CTTSPresCtrl.h"

extern const CHBTraceInfo d_09d07e00 __asm__("d_09d07e00");
extern const CHBTraceInfo d_09d07d4c __asm__("d_09d07d4c");
extern const CHBTraceInfo d_09d07d64 __asm__("d_09d07d64");
extern const CHBTraceInfo d_09d07d58 __asm__("d_09d07d58");
extern const char s_0970fc00[] __asm__("s_0970fc00");
extern const char s_0970fc18[] __asm__("s_0970fc18");
extern const char s_097108c0[] __asm__("s_097108c0");
extern const char s_097108e8[] __asm__("s_097108e8");
extern const char s_09710900[] __asm__("s_09710900");
extern const char s_0971093c[] __asm__("s_0971093c");
extern const char s_09710974[] __asm__("s_09710974");
extern const char s_097109c0[] __asm__("s_097109c0");
extern const char s_097109c8[] __asm__("s_097109c8");
extern const char s_09710a10[] __asm__("s_09710a10");
extern const char s_09710a5c[] __asm__("s_09710a5c");

int CTTSPresCtrl::checkLanguage(const CHBString &language)
{
    CHBTrace trace(&d_09d07e00);
    if (trace.isEnabled(64))
        trace.debug(s_0970fc00, language.c_str());
    int available = 0;
    if (m_languagesValidity == TTS_DATA_VALID) {
        const CTTSStringList &languages = m_languages;
        for (int i = 0; i < languages.count(); i++) {
            if (language == languages[i]) {
                if (trace.isEnabled(64))
                    trace.debug(s_0970fc18, language.c_str());
                available = 1;
                break;
            }
        }
    }
    return available;
}

void CTTSPresCtrl::finishLanguageSetting()
{
    CHBTrace trace(&d_09d07d4c);
    if (trace.isEnabled(64))
        trace.debug(s_097108c0, m_value.c_str());
    setLanguage(m_requestedLanguage);
    m_requestedLanguage = emptyTTSString;
    if (m_sisLanguage == m_language)
        m_sisLanguage = emptyTTSString;
    if (m_initializing) {
        m_initializing = 0;
        funcJobAdd(TTSJOB_INTERNAL_GET_REQUEST, TTSJOB_GET, TTSPAR_SPEED, TTSJOB_VALUE_NONE, 0);
    } else {
        funcJobAdd(TTSJOB_INTERNAL_GET_REQUEST, TTSJOB_GET, TTSPAR_AVAILVOICEID, TTSJOB_VALUE_NONE, 0);
    }
}

void CTTSPresCtrl::setSISLanguage(const CHBString &language)
{
    CHBTrace trace(&d_09d07d64);
    if (trace.isEnabled(64))
        trace.debug(s_097108e8, language.c_str());
    if ((m_languageValidity == TTS_DATA_VALID && language == m_language) || language == m_requestedLanguage) {
        trace.warning(s_09710900, language.c_str());
        return;
    }
    m_sisLanguage = language;
    if (!checkTTSReady(UPD_ID_NOP))
        return;
    if (!initTTSRequest(UPD_ID_NOP))
        return;
    if (m_languagesValidity != TTS_DATA_VALID) {
        trace.info(s_0971093c);
        return;
    }
    if (!m_requestedLanguage.isEmpty()) {
        if (trace.isEnabled(64))
            trace.debug(s_09710974, m_requestedLanguage.c_str());
        return;
    }
    if (checkLanguage(language)) {
        m_requestedLanguage = language;
    } else {
        CHBString defaultLanguage = m_languages.count() > 0 ? m_languages[0] : CHBString(s_097109c0);
        trace.warning(s_097109c8, language.c_str(), defaultLanguage.c_str());
        m_sisLanguage = defaultLanguage;
        m_requestedLanguage = defaultLanguage;
    }
    funcJobAdd(TTSJOB_INTERNAL_GET_REQUEST, TTSJOB_GET, TTSPAR_AVAILVOICEID, TTSJOB_VALUE_NONE, 0);
}

void CTTSPresCtrl::checkSISLanguage()
{
    CHBTrace trace(&d_09d07d58);
    int empty = m_sisLanguage.isEmpty();
    if (!empty) {
        if (trace.isEnabled(64))
            trace.debug(s_09710a10, m_sisLanguage.c_str());
        setSISLanguage(m_sisLanguage);
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_09710a5c, m_sisLanguage.c_str());
    }
}
