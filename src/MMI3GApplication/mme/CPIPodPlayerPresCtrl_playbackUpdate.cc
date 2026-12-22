/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPIPodPlayerPresCtrl.h"

extern const CHBTraceInfo tracePlaybackUpdate __asm__("d_09cf8884");
extern const char sFileChange[] __asm__("s_095f1860");
extern const char sResumeDetailInfo[] __asm__("s_095f1898");
extern const char sWrongOffset[] __asm__("s_095f18f0");
extern const char sSkipsManual[] __asm__("s_095f193c");
extern const char sSkipsOffset[] __asm__("s_095f19a4");
extern const char sSkipsIgnored[] __asm__("s_095f19e4");
extern const char sPendingOffset[] __asm__("s_095f1a48");
extern const char sPendingDiscarded[] __asm__("s_095f1a80");
extern const char sFileBegin[] __asm__("s_095f1ad8");
extern const char sListEnd[] __asm__("s_095f1b10");
extern const char sSkipFolder[] __asm__("s_095f1b50");
extern const char sReshuffle[] __asm__("s_095f1b70");
extern const char sIgnoreStopped[] __asm__("s_095f1be4");
extern const char sStateChanged[] __asm__("s_095f1c48");
extern const char sStateIgnored[] __asm__("s_095f1c84");
extern const char sNoTracksession[] __asm__("s_095f1cec");
extern const char sInvalidState[] __asm__("s_095f1d30");
extern const char sRepeatChanged[] __asm__("s_095f1d68");
extern const char sOrderChanged[] __asm__("s_095f1d90");
extern const char sUnknownEvent[] __asm__("s_095f1db8");

const char *playEventName(int event) __asm__("FUN_08f75694");

enum {
    EVENT_PLAY = 0x80000001,
    EVENT_POSITION = 0xc0000000,
    EVENT_PLAY_ORDER = 0xc0000001,
    EVENT_REPEAT_MODE = 0xc0000002,
    EVENT_PLAY_STATE = 0xc0000003
};
enum { PLAY_EVENT_FILE_CHANGE, PLAY_EVENT_FILE_BEGIN, PLAY_EVENT_FILE_END, PLAY_EVENT_LIST_END };
enum { STATE_STOPPED = 4, STATE_STOPPED_WITH_ERROR = 11 };
enum { TRACE_DEBUG = 64 };
enum { SKIP_DONE = 2 };
enum { STATUS_VALID = 2 };

void CPIPodPlayerPresCtrl::handlePlaybackUpdate(const CMmePlaybackUpdate &update)
{
    if (!isActive())
        return;
    CHBTrace trace(&tracePlaybackUpdate);
    switch (update.id()) {
    case EVENT_PLAY: {
        int event = m_player->m_playEvent;
        const long long &fid = m_player->m_playEventFid;
        int position = entryOffset(m_entryID);
        switch (event) {
        case PLAY_EVENT_FILE_CHANGE: {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(sFileChange, playEventName(event), fid);
            m_isSkipping = SKIP_DONE;
            if (m_detailInfoState == 1) {
                trace.info(sResumeDetailInfo, m_entryID);
                m_detailInfoState = 0;
                m_iPod.requestTrackInfo(m_entryID);
            }
            int isNextTitle = 0;
            int isSkipPending = m_isSkipPending;
            int skips = m_skipBuffer;
            m_isSkipPending = 0;
            m_skipBuffer = 0;
            if (m_pendingOffset < 0) {
                if ((isSkipPending == 1) & (skips != 0) && m_folderSkipState == 0) {
                    int target = position + skips;
                    int count = m_entryCount;
                    int offset = target % count;
                    if (skips < 0)
                        offset = (count + offset) % count;
                    if (offset < 0) {
                        trace.error(sWrongOffset, offset, skips, position, count);
                        offset = -offset;
                    }
                    if (isMixedMode() && target >= m_entryCount)
                        isNextTitle = 1;
                    setPlayPosition(m_entryID);
                    setPlaybackOffset(offset);
                    if (isNextTitle == 1) {
                        trace.info(sSkipsManual, skips, offset, m_fileName.c_str());
                        m_isSkipping = 1;
                        m_isSkipPending = 1;
                        m_player->setFilePos(m_model->mediumID(), m_fileName, 0, 0);
                    } else if (offset != position) {
                        trace.info(sSkipsOffset, skips, offset);
                        m_isSkipping = 1;
                        m_isSkipPending = 1;
                        m_player->setTrackPos(offset + 1, 0, 0);
                    } else {
                        trace.info(sSkipsIgnored, position);
                    }
                }
            } else {
                if (isShuffleRestart() && m_pendingOffset < m_entryCount && m_pendingOffset != entryOffset(m_entryID)) {
                    trace.info(sPendingOffset, m_pendingOffset);
                    m_isSkipping = 1;
                    m_player->setTrackPos(m_pendingOffset + 1, 0, 0);
                } else {
                    trace.info(sPendingDiscarded, m_pendingOffset, m_entryCount, entryOffset(m_entryID));
                }
                m_pendingOffset = -1;
            }
            break;
        }
        case PLAY_EVENT_FILE_BEGIN:
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(sFileBegin, playEventName(event), fid);
            break;
        case PLAY_EVENT_LIST_END:
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(sListEnd, playEventName(event), fid);
            if (m_model->playmode() == 0) {
                trace.info(sSkipFolder);
                skipFolder(1, 0);
            }
            break;
        case PLAY_EVENT_FILE_END:
            if (position + 1 >= m_entryCount && isShuffleRestart() && isMixedMode()) {
                trace.info(sReshuffle);
                m_isShufflePending = 1;
            }
            break;
        }
        break;
    }
    case EVENT_POSITION:
        onPositionUpdate(update);
        break;
    case EVENT_PLAY_STATE:
        if (m_player->m_124 == STATUS_VALID) {
            int state = playbackState();
            updatePlaybackMode();
            if (m_tracksessions->isTracksessionSet()) {
                if (m_folderSkipState == 0) {
                    if (m_model->m204() == 2 && state == STATE_STOPPED &&
                        m_model->playbackState() == STATE_STOPPED_WITH_ERROR) {
                        trace.info(sIgnoreStopped);
                    } else {
                        if (trace.isEnabled(TRACE_DEBUG))
                            trace.debug(sStateChanged, state, sessionStateName(state), m_model->playbackState(),
                                        sessionStateName(m_model->playbackState()));
                        m_model->vf7(state);
                    }
                } else {
                    if (trace.isEnabled(TRACE_DEBUG))
                        trace.debug(sStateIgnored, state, sessionStateName(state), m_model->playbackState(),
                                    sessionStateName(m_model->playbackState()));
                }
                if (state == STATE_STOPPED)
                    onStopped();
            } else {
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(sNoTracksession, state, sessionStateName(state));
            }
        } else {
            trace.warning(sInvalidState);
        }
        break;
    case EVENT_REPEAT_MODE:
        trace.info(sRepeatChanged);
        updatePlaybackMode();
        break;
    case EVENT_PLAY_ORDER:
        trace.info(sOrderChanged);
        updatePlaybackMode();
        break;
    default:
        trace.warning(sUnknownEvent, update.id());
        break;
    }
}
