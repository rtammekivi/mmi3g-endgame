/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/telephony */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN8CTelListIcEC1ERKS0_=0x084442e8 _ZN8CTelListIcED1Ev=0x0835cd58 _ZNK8CTelListIcEixEi=0x0835cd80 */

#include "CTTSPresCtrl.h"

extern const CHBTraceInfo d_09d07ea8 __asm__("d_09d07ea8");
extern const char s_09711e28[] __asm__("s_09711e28");
extern const char s_09711e2c[] __asm__("s_09711e2c");

void CTTSPersistenceData::processPersistenceEvent(const CDeviceNotificationEvent *)
{
    CHBTrace trace(&d_09d07ea8);
    if (m_persistenceProxy->getResult() == 0 && m_persistenceProxy->getKey() == TTS_LANGUAGE_KEY) {
        CHBString letter;
        CHBString language;
        CTelList<char> value = m_persistenceProxy->getValue();
        for (int i = 0; i < value.count(); i++) {
            letter.format(s_09711e28, value[i]);
            language.append(letter);
        }
        if (trace.isEnabled(64))
            trace.debug(s_09711e2c, language.c_str());
        m_presCtrl->setSISLanguage(language);
    }
}
