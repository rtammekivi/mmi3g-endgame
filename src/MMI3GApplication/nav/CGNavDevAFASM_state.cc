/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN15CGNavDevMachine11onConnectedEv=0x08d84a5c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevAFASM.h"

extern const char s_stateMSpeakingMMuted[] __asm__("s_09841680");
extern const char s_format[] __asm__("s_09841878");
extern const char s_sDisconnected[] __asm__("s_0984187c");
extern const char s_sInit[] __asm__("s_0984188c");
extern const char s_sIdle[] __asm__("s_09841894");
extern const char s_sRequestedToAudio[] __asm__("s_0984189c");
extern const char s_sAcceptFromAudio[] __asm__("s_098418b0");
extern const char s_sDeniedFromAudio[] __asm__("s_098418c4");
extern const char s_sRequestAFAFromNavi[] __asm__("s_098418d8");
extern const char s_sAbortAFAFromNavi[] __asm__("s_098418ec");
extern const char s_sRepeatAFAFromNavi[] __asm__("s_09841900");
extern const char s_sMuteAFAFromNavi[] __asm__("s_09841914");

CHBString CGNavDevAFASM::stateText() const
{
    CHBString text;
    text.format(s_stateMSpeakingMMuted, name().c_str(), stateName(), state(), m_isSpeaking, m_isMuted);
    return text;
}

void CGNavDevAFASM::onConnected()
{
    CGNavDevMachine::onConnected();
    if (m_client)
        m_client->connect(controller()->device().functions()->deviceId(), controller()->device().functions()->instance());
}

const char *CGNavDevAFASM::stateName() const
{
    const char *name;
    switch (state()) {
    default:
        name = s_format;
        break;
    case STATE_DISCONNECTED:
        name = s_sDisconnected;
        break;
    case STATE_INIT:
        name = s_sInit;
        break;
    case STATE_IDLE:
        name = s_sIdle;
        break;
    case STATE_REQUESTED_TO_AUDIO:
        name = s_sRequestedToAudio;
        break;
    case STATE_ACCEPTED_FROM_AUDIO:
        name = s_sAcceptFromAudio;
        break;
    case STATE_DENIED_FROM_AUDIO:
        name = s_sDeniedFromAudio;
        break;
    case STATE_REQUESTING_ANNOUNCEMENT:
        name = s_sRequestAFAFromNavi;
        break;
    case STATE_ABORTING_ANNOUNCEMENT:
        name = s_sAbortAFAFromNavi;
        break;
    case STATE_REPEATING_ANNOUNCEMENT:
        name = s_sRepeatAFAFromNavi;
        break;
    case STATE_MUTING_ANNOUNCEMENTS:
        name = s_sMuteAFAFromNavi;
        break;
    }
    return name;
}
