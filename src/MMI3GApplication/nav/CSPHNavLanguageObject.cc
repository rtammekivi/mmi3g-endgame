/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN24CNavLanguageSpeechClientD2Ev=0x00000000 _ZN24CNavLanguageDeviceClientD2Ev=0x00000000 _ZN25CNavLanguageTimerListenerD2Ev=0x00000000 _ZN25CNavLanguageTimerListenerC2Ev=0x0808581c _ZN23CNavLanguageSpeakerListD1Ev=0x00000001 _ZN9CHBStringD1Ev=0x08077774 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN16CHBPeriodicTimerD1Ev=0x08094ab4 _ZTV21CSPHNavLanguageObject=0x0956c0c4 _ZN21CSPHNavLanguageObjectC1EP21CNavLanguagePresenter=0x08584d58 _ZN24CNavLanguageSpeechClientC2EPKc=0x0873726c _ZN24CNavLanguageDeviceClientC2EPKc=0x080fb98c _ZN23CNavLanguageSpeakerListC1Ev=0x0810134c _ZN14CNavStringListC1Ev=0x080642b0 _ZN16CHBPeriodicTimerC1EP25CNavLanguageTimerListener=0x08094968 */
#include "CSPHNavLanguageObject.h"

extern const char s_ttsPresCtrl[] __asm__("s_0956c6c0");
extern const char s_navDevCtrl[] __asm__("s_0956c6cc");
extern CSPHNavLanguageObject *navLanguage __asm__("d_09a37a78");

CSPHNavLanguageObject::CSPHNavLanguageObject(CNavLanguagePresenter *presenter)
    : CNavLanguageSpeechClient(s_ttsPresCtrl),
      CNavLanguageDeviceClient(s_navDevCtrl),
      m_presenter(presenter),
      m_isLanguagePending(0),
      m_speakerId(0),
      m_retryTimer(this),
      m_isGuidanceStopped(0),
      m_isSpeaking(0),
      m_isGuidanceActive(0),
      m_isReportPending(1),
      m_isVoiceOutputFailed(0)
{
    navLanguage = this;
    request(0xc0000005, 1);
    request(0xc0000001, 1);
    setState(4);
}
