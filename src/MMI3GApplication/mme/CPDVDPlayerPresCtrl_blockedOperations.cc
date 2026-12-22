/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceBlockedOperations __asm__("d_09cf8bb0");
extern const char sBlockedTimePlaySearch[] __asm__("s_095f78f8");
extern const char sBlockedPttPlaySearch[] __asm__("s_095f792c");
extern const char sBlockedTitleSearch[] __asm__("s_095f7960");
extern const char sBlockedBlockStop[] __asm__("s_095f7990");
extern const char sBlockedBlockGoUp[] __asm__("s_095f79bc");
extern const char sBlockedTimePttSearch[] __asm__("s_095f79ec");
extern const char sBlockedPrevTopPgSearch[] __asm__("s_095f7a20");
extern const char sBlockedBlockNextPgSearch[] __asm__("s_095f7a54");
extern const char sBlockedBlockForwardScan[] __asm__("s_095f7a8c");
extern const char sBlockedBlockBackwardScan[] __asm__("s_095f7ac0");
extern const char sBlockedMenuCallTitle[] __asm__("s_095f7af8");
extern const char sBlockedCallRoot[] __asm__("s_095f7b2c");
extern const char sBlockedSubPicture[] __asm__("s_095f7b58");
extern const char sBlockedCallAudio[] __asm__("s_095f7b88");
extern const char sBlockedCallAngle[] __asm__("s_095f7bb4");
extern const char sBlockedCallPtt[] __asm__("s_095f7be0");
extern const char sBlockedResume[] __asm__("s_095f7c0c");
extern const char sBlockedButton[] __asm__("s_095f7c34");
extern const char sBlockedStillOff[] __asm__("s_095f7c5c");
extern const char sBlockedPauseOn[] __asm__("s_095f7c88");
extern const char sBlockedAudioChange[] __asm__("s_095f7cb4");
extern const char sBlockedSubPictureChange[] __asm__("s_095f7ce4");
extern const char sBlockedAngleChange[] __asm__("s_095f7d18");
extern const char sBlockedKaraokeChange[] __asm__("s_095f7d48");
extern const char sBlockedVideoChange[] __asm__("s_095f7d78");

enum EDVDUserOperation {
    UOP_TIME_PLAY_SEARCH,
    UOP_PTT_PLAY_SEARCH,
    UOP_TITLE_SEARCH,
    UOP_BLOCK_STOP,
    UOP_BLOCK_GO_UP,
    UOP_TIME_PTT_SEARCH,
    UOP_PREV_TOP_PG_SEARCH,
    UOP_BLOCK_NEXT_PG_SEARCH,
    UOP_BLOCK_FORWARD_SCAN,
    UOP_BLOCK_BACKWARD_SCAN,
    UOP_MENU_CALL_TITLE,
    UOP_CALL_ROOT,
    UOP_SUB_PICTURE,
    UOP_CALL_AUDIO,
    UOP_CALL_ANGLE,
    UOP_CALL_PTT,
    UOP_RESUME,
    UOP_BUTTON,
    UOP_STILL_OFF,
    UOP_PAUSE_ON,
    UOP_AUDIO_CHANGE,
    UOP_SUB_PICTURE_CHANGE,
    UOP_ANGLE_CHANGE,
    UOP_KARAOKE_CHANGE,
    UOP_VIDEO_CHANGE,
};

void dumpBlockedOperations(const unsigned mask) __asm__("FUN_08790e2c");

void dumpBlockedOperations(const unsigned mask)
{
    CHBTrace trace(&traceBlockedOperations);
    if ((mask >> UOP_TIME_PLAY_SEARCH) & 1)
        trace.info(sBlockedTimePlaySearch);
    if ((mask >> UOP_PTT_PLAY_SEARCH) & 1)
        trace.info(sBlockedPttPlaySearch);
    if ((mask >> UOP_TITLE_SEARCH) & 1)
        trace.info(sBlockedTitleSearch);
    if ((mask >> UOP_BLOCK_STOP) & 1)
        trace.info(sBlockedBlockStop);
    if ((mask >> UOP_BLOCK_GO_UP) & 1)
        trace.info(sBlockedBlockGoUp);
    if ((mask >> UOP_TIME_PTT_SEARCH) & 1)
        trace.info(sBlockedTimePttSearch);
    if ((mask >> UOP_PREV_TOP_PG_SEARCH) & 1)
        trace.info(sBlockedPrevTopPgSearch);
    if ((mask >> UOP_BLOCK_NEXT_PG_SEARCH) & 1)
        trace.info(sBlockedBlockNextPgSearch);
    if ((mask >> UOP_BLOCK_FORWARD_SCAN) & 1)
        trace.info(sBlockedBlockForwardScan);
    if ((mask >> UOP_BLOCK_BACKWARD_SCAN) & 1)
        trace.info(sBlockedBlockBackwardScan);
    if ((mask >> UOP_MENU_CALL_TITLE) & 1)
        trace.info(sBlockedMenuCallTitle);
    if ((mask >> UOP_CALL_ROOT) & 1)
        trace.info(sBlockedCallRoot);
    if ((mask >> UOP_SUB_PICTURE) & 1)
        trace.info(sBlockedSubPicture);
    if ((mask >> UOP_CALL_AUDIO) & 1)
        trace.info(sBlockedCallAudio);
    if ((mask >> UOP_CALL_ANGLE) & 1)
        trace.info(sBlockedCallAngle);
    if ((mask >> UOP_CALL_PTT) & 1)
        trace.info(sBlockedCallPtt);
    if ((mask >> UOP_RESUME) & 1)
        trace.info(sBlockedResume);
    if ((mask >> UOP_BUTTON) & 1)
        trace.info(sBlockedButton);
    if ((mask >> UOP_STILL_OFF) & 1)
        trace.info(sBlockedStillOff);
    if ((mask >> UOP_PAUSE_ON) & 1)
        trace.info(sBlockedPauseOn);
    if ((mask >> UOP_AUDIO_CHANGE) & 1)
        trace.info(sBlockedAudioChange);
    if ((mask >> UOP_SUB_PICTURE_CHANGE) & 1)
        trace.info(sBlockedSubPictureChange);
    if ((mask >> UOP_ANGLE_CHANGE) & 1)
        trace.info(sBlockedAngleChange);
    if ((mask >> UOP_KARAOKE_CHANGE) & 1)
        trace.info(sBlockedKaraokeChange);
    if ((mask >> UOP_VIDEO_CHANGE) & 1)
        trace.info(sBlockedVideoChange);
}
