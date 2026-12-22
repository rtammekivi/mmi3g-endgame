/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV26CNavDeviceSpeechOutputCtrl=0x0940b524 _ZN26CNavDeviceSpeechOutputCtrlC1Ei=0x081bc9ac _ZN9CHBObjectC2Ev=0x08075388 _ZN23CMostNotificationClientC2Ev=0x08c55ea4 _ZN16CMostEventClientC2Ev=0x08182f60 _ZN25CSNCNavSpeechOutputClientC2Ev=0x081ceef8 _ZN24CNavExDeviceSpeechOutputC1Ei=0x08e22998 _ZN11CMostHandleC1Ev=0x08defd08 _ZN11CMostHandleD1Ev=0x08defd54 _ZN18CNavSpeechLanguageC1Ehht=0x08e3bfe0 _ZN18CNavSpeechLanguageD1Ev=0x08e3c004 _ZN19CNavSpeechLanguagesC1Ei=0x08e3b8ac _ZN19CNavSpeechLanguagesD1Ev=0x08e3bbe4 _ZN12CNavSpeakersC1Ei=0x08e3274c _ZN12CNavSpeakersD1Ev=0x08e32ba4 */
#include "CNavDeviceSpeechOutputCtrl.h"

extern const char proxyName[] __asm__("s_0940b77c");
extern const unsigned notificationUpdateIds[] __asm__("d_0940b5a0");
extern const unsigned responseUpdateIds[] __asm__("d_0940b584");

CNavDeviceSpeechOutputCtrl::CNavDeviceSpeechOutputCtrl(int instance)
    : m_160(0), m_fblock(getNavigationFblock(instance, this, 0)), m_proxy(getCSNCNavSpeechOutputProxy(proxyName)), m_device(instance)
{
    m_device.responseSpeech_AvailableLanguages(CNavSpeechLanguages(16));
    CSpeechVolumeProperty &volume = m_fblock->speechVolume();
    if (volume.setVolume(0))
        volume.send();
    m_device.responseSpeech_Language(CNavSpeechLanguage(0, 0, 0), 0);
    m_device.responseSpeech_AvailableSpeakers(CMostHandle(), CNavSpeechLanguage(0, 0, 0), CNavSpeakers(16));
    CSpeechStatusProperty &status = m_fblock->speechStatus();
    status.setActive(0);
    if (status.setState(0))
        status.send();
    for (int i = 0; i < 3; i++)
        m_proxy->registerUpdate(notificationUpdateIds[i], this);
    for (int i = 0; i < 7; i++)
        m_proxy->registerUpdate(responseUpdateIds[i], this);
}
