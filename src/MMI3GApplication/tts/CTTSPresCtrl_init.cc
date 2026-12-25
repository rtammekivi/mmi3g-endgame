/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/telephony */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CTTSPresCtrl.h"

extern const CHBTraceInfo d_09d07d70 __asm__("d_09d07d70");
extern const char s_09710dd4[] __asm__("s_09710dd4");
extern const char s_097103f4[] __asm__("s_097103f4");
extern const char s_09710418[] __asm__("s_09710418");
extern const char s_09710e0c[] __asm__("s_09710e0c");
extern const char s_09710e4c[] __asm__("s_09710e4c");

void CTTSPresCtrl::initTTS()
{
    CHBTrace trace(&d_09d07d70);
    if (!m_initializing) {
        trace.warning(s_09710dd4);
        checkSISLanguage();
        return;
    }
    if (!m_roleSet) {
        trace.warning(s_097103f4);
        return;
    }
    int parameter = TTSPAR_NONE;
    if (m_consumer.getDevice()->m_connectionValidity == TTS_DATA_VALID
        && m_consumer.getDevice()->getConnectionState() == TTS_CONNECTED) {
        parameter = TTSPAR_NONE;
    } else {
        trace.warning(s_09710418);
        return;
    }
    if (m_languagesValidity != TTS_DATA_VALID) {
        trace.info(s_09710e0c);
        funcJobAdd(TTSJOB_INTERNAL_GET_REQUEST, TTSJOB_GET, TTSPAR_AVAILLANG, TTSJOB_VALUE_NONE, 0);
        return;
    }
    if (m_sisLanguage.isEmpty()) {
        trace.warning(s_09710e4c);
        return;
    }
    m_currentParameter = parameter;
    setSISLanguage(m_sisLanguage);
}
