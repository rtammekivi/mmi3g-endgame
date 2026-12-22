/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN14CGNavDevLANGSMC1EP12CGNavDevCtrl=0x08d78e10 _ZN14CGNavDevLANGSMC2ERK9CHBStringP12CGNavDevCtrl=0x08d78ed8 _ZN15CGNavDevMachineC2ERK9CHBStringP12CGNavDevCtrl=0x08d847d8 _ZN16CGNavDevLANGDBSMC1EP12CGNavDevCtrl=0x08d772d0 _ZN16CGNavDevSpeakersC1Ev=0x0810134c _ZN20CGNavDevLanguageCodeC1Ev=0x0833a654 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV14CGNavDevLANGSM=0x09840da4 _ZTV16CGNavDevLANGDBSM=0x0984087c */
#include "CGNavDevCtrl.h"
#include "CGNavDevLANGSM.h"

extern const char s_cGNavDevLANGSM[] __asm__("s_09840fd4");
extern const char s_cGNavDevLANGDBSM[] __asm__("s_098408f0");
extern const CHBTraceInfo traceNavigationTopicLANG __asm__("d_09d0f578");
extern const CHBTraceInfo traceTopicLANGDB __asm__("d_09d0f51c");

CGNavDevLANGSM::CGNavDevLANGSM(CGNavDevCtrl *controller)
    : CGNavDevMachine(s_cGNavDevLANGSM, controller), m_language(0), m_speakerId(0), m_speakerType(0), m_loadingLanguage(0), m_loadingSpeakerId(0), m_loadingSpeakerType(0), m_pendingLanguage(0), m_pendingSpeakerId(0), m_pendingSpeakerType(0), m_requestedSpeaker(0), m_loadProgress(0), m_speakerIndex(0), m_isLoadStarted(0), m_retries(0)
{
    CHBTrace trace(&traceNavigationTopicLANG);
}

CGNavDevLANGSM::CGNavDevLANGSM(const CHBString &name, CGNavDevCtrl *controller)
    : CGNavDevMachine(name, controller), m_language(0), m_speakerId(0), m_speakerType(0), m_loadingLanguage(0), m_loadingSpeakerId(0), m_loadingSpeakerType(0), m_pendingLanguage(0), m_pendingSpeakerId(0), m_pendingSpeakerType(0), m_requestedSpeaker(0), m_loadProgress(0), m_speakerIndex(0), m_isLoadStarted(0), m_retries(0)
{
    CHBTrace trace(&traceNavigationTopicLANG);
}

CGNavDevLANGDBSM::CGNavDevLANGDBSM(CGNavDevCtrl *controller)
    : CGNavDevLANGSM(s_cGNavDevLANGDBSM, controller), m_isWaitingForLanguage(0)
{
    CHBTrace trace(&traceTopicLANGDB);
}
