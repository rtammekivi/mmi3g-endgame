/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevLANGSM.h"

extern const char s_findTheSpeakerForTheRequestLTId[] __asm__("s_09840fe4");
extern const char s_returnDemandedSpeaker[] __asm__("s_09841018");
extern const char s_languageNotFoundReturnSpeaker0[] __asm__("s_09841030");
extern const char s_defaultSpeakerFound[] __asm__("s_09841058");
extern const char s_maleDefaultSpeakerFound[] __asm__("s_09841074");
extern const char s_femaleDefaultSpeakerFound[] __asm__("s_09841094");
extern const char s_speakertypeNotHandled[] __asm__("s_098410b4");
extern const char s_returnSpeaker[] __asm__("s_098410d0");
extern const CHBTraceInfo traceNavigationTopicLANG __asm__("d_09d0f578");

int CGNavDevLANGSM::findSpeaker(const CGNavDevLanguageCode &code, int speakerType, unsigned char speakerId)
{
    CHBTrace trace(&traceNavigationTopicLANG);
    if (trace.isEnabled(64))
        trace.debug(s_findTheSpeakerForTheRequestLTId, code.toString().c_str(), speakerType, speakerId);
    if (speakerType == SPEAKER_BY_ID) {
        if (trace.isEnabled(64))
            trace.debug(s_returnDemandedSpeaker);
        return speakerId;
    }
    int language = -1;
    for (int i = 0; language == -1 && i < m_speakers.count(); i++) {
        if (m_speakers.at(i).code() == code)
            language = i;
    }
    if (language == -1) {
        if (trace.isEnabled(64))
            trace.debug(s_languageNotFoundReturnSpeaker0);
        return 0;
    }
    int isFound = 0;
    int speaker = 0;
    for (int i = 0; !isFound && i < m_speakers.at(language).voices().count(); i++) {
        switch (speakerType) {
        case SPEAKER_DEFAULT:
            isFound = 1;
            speaker = m_speakers.at(language).voices().at(i).id();
            if (trace.isEnabled(64))
                trace.debug(s_defaultSpeakerFound, m_speakers.at(language).voices().at(i).toString().c_str());
            break;
        case SPEAKER_MALE:
            if (m_speakers.at(language).voices().at(i).isFemale() == 0) {
                isFound = 1;
                speaker = m_speakers.at(language).voices().at(i).id();
                if (trace.isEnabled(64))
                    trace.debug(s_maleDefaultSpeakerFound, m_speakers.at(language).voices().at(i).toString().c_str());
            }
            break;
        case SPEAKER_FEMALE:
            if (m_speakers.at(language).voices().at(i).isFemale() != 0) {
                isFound = 1;
                speaker = m_speakers.at(language).voices().at(i).id();
                if (trace.isEnabled(64))
                    trace.debug(s_femaleDefaultSpeakerFound, m_speakers.at(language).voices().at(i).toString().c_str());
            }
            break;
        default:
            trace.warning(s_speakertypeNotHandled, speakerType);
            speaker = 0;
            break;
        }
    }
    if (trace.isEnabled(64))
        trace.debug(s_returnSpeaker, speaker);
    return speaker;
}
