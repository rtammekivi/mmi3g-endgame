/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTraceMacros.h"
#include "CPMMETracksessionManager.h"

enum { TOP_IDLE = 0, TOP_ESTABLISHING = 1, TOP_READY = 2 };
enum {
    SESSION_ESTABLISHED = 0,
    SESSION_RESTORING = 1,
    SESSION_RESUMING_WAITING_FOR_PLAY = 2,
    SESSION_RESUMING = 3,
    SESSION_CREATING_NORMAL = 4,
    SESSION_CREATING_SEAMLESS = 5,
    SESSION_QUEUED_CHANGE = 6
};
enum { PLAY_STATE_PLAYING = 1, PLAY_STATE_PAUSED = 3 };
enum { TRACE_DEBUG = 64 };

extern const CHBTraceInfo traceTracksessionEstablished __asm__("d_09cf9b24");
extern const char sEmpty[] __asm__("s_09608eac");
extern const char sInvalid[] __asm__("s_0960add0");
extern const char sMediumQueued[] __asm__("s_0960add8");
extern const char msgEstablished[] __asm__("s_0960adf4");
extern const char msgMediumMismatch[] __asm__("s_0960ae54");
extern const char msgMediumUnknown[] __asm__("s_0960aef0");
extern const char msgIgnoringBecauseQueued[] __asm__("s_0960af64");
extern const char msgMediumChanging[] __asm__("s_0960afdc");
extern const char msgUninitialized[] __asm__("s_0960b050");
extern const char msgFailed[] __asm__("s_0960b0e0");
extern const char msgFailedCritical[] __asm__("s_0960b12c");
extern const char msgAbandonedResume[] __asm__("s_0960b198");
extern const char msgUnexpectedEstablished[] __asm__("s_0960b200");
extern const char msgStartIPod[] __asm__("s_0960b278");
extern const char msgUnexpectedRestoring[] __asm__("s_0960b2d0");
extern const char msgResumed[] __asm__("s_0960b32c");
extern const char msgUnexpectedResuming[] __asm__("s_0960b38c");
extern const char msgIPodCreatingNormal[] __asm__("s_0960b428");
extern const char msgIPodCreatingSeamless[] __asm__("s_0960b4b4");
extern const char msgIPodQueued[] __asm__("s_0960b544");
extern const char sTrue[] __asm__("s_0960b5cc");
extern const char sFalse[] __asm__("s_0960b5d4");
extern const char msgNoNeedForQueued[] __asm__("s_0960b5dc");
extern const char sSeamless[] __asm__("s_0960b644");
extern const char sNonSeamless[] __asm__("s_0960b650");
extern const char msgCreatingQueued[] __asm__("s_0960b660");
extern const char msgUnknownSessionState[] __asm__("s_0960a9f8");

void CPMMETracksessionManager::tracksessionEstablished(const unsigned long long &id, int invalid)
{
    CHBTrace trace(&traceTracksessionEstablished);
    m_timer.stop();
    m_query = m_creatingQuery;
    if (!isCDC())
        m_creatingQuery = sEmpty;
    int playmodeState = m_104;
    m_104 = 2;
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(msgEstablished, m_topState, m_sessionState, invalid ? sInvalid : sEmpty, id, m_position,
                    m_pendingTopState ? sMediumQueued : sEmpty, m_query.c_str());
    switch (m_topState) {
    case TOP_READY:
        if (!invalid)
            mapTracksession(m_establishedMedium, id, m_query);
        if (m_medium.m_deviceType != 0) {
            if (m_establishedMedium == (unsigned)m_medium.m_fullId) {
                if (!invalid)
                    m_manager->tracksessionChanged(m_medium, id);
            } else {
                TRACE_ERROR(trace, msgMediumMismatch);
            }
        } else {
            TRACE_ERROR(trace, msgMediumUnknown, m_establishedMedium);
        }
        if (m_pendingTopState == 1) {
            TRACE_WARNING(trace, msgIgnoringBecauseQueued, m_pending.m_medium);
            m_pendingTopState = 0;
            m_establishedMedium = m_pending.m_medium;
            m_lastModeId = m_pending.m_lastModeId;
            m_medium = m_manager->getMedium((long long)m_establishedMedium);
            triggerMediumEstablished(m_pending.m_query);
            return;
        }
        break;
    case TOP_ESTABLISHING:
        TRACE_WARNING(trace, msgMediumChanging);
        m_pendingTopState = 0;
        m_sessionState = SESSION_ESTABLISHED;
        return;
    default:
        TRACE_INFO(trace, msgUninitialized, m_topState);
        m_sessionState = SESSION_ESTABLISHED;
        return;
    }
    if (invalid == 1) {
        if (m_sessionState == SESSION_ESTABLISHED) {
            TRACE_ERROR(trace, msgFailed, m_topState, m_sessionState);
        } else {
            TRACE_ERROR(trace, msgFailedCritical, m_topState, m_sessionState);
            m_sessionState = SESSION_ESTABLISHED;
        }
        return;
    }
    switch (m_sessionState) {
    case SESSION_ESTABLISHED:
        if (m_trackChanging == 1) {
            TRACE_WARNING(trace, msgAbandonedResume);
            m_trackChanging = 0;
        } else {
            TRACE_ERROR(trace, msgUnexpectedEstablished);
            m_query = sEmpty;
        }
        if (playState() == PLAY_STATE_PAUSED)
            changePlaybackState(PLAY_STATE_PAUSED);
        else
            changePlaybackState(PLAY_STATE_PLAYING);
        if (isIPod() || isCDC())
            m_creatingQuery = sEmpty;
        break;
    case SESSION_RESTORING:
        m_sessionState = SESSION_ESTABLISHED;
        if (isIPod()) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(msgStartIPod, m_establishedMedium, m_name.c_str());
            m_player->setFilePos(m_establishedMedium, m_name, m_position, 0);
        } else if (isCDC()) {
            TRACE_ERROR(trace, msgUnexpectedRestoring, m_establishedMedium);
        } else {
            m_creatingQuery = sEmpty;
        }
        changePlaybackState(PLAY_STATE_PLAYING);
        break;
    case SESSION_RESUMING:
        m_sessionState = SESSION_ESTABLISHED;
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(msgResumed, m_establishedMedium, m_name.c_str(), m_query.c_str());
        changePlaybackState(playState());
        break;
    case SESSION_RESUMING_WAITING_FOR_PLAY:
        TRACE_ERROR(trace, msgUnexpectedResuming);
        break;
    case SESSION_CREATING_NORMAL:
        if (isIPod())
            TRACE_ERROR(trace, msgIPodCreatingNormal);
        m_creatingQuery = sEmpty;
        m_sessionState = SESSION_ESTABLISHED;
        if (!isDVD())
            m_player->changeTrack(&m_track, &m_position, 1);
        changePlaybackState(PLAY_STATE_PLAYING);
        if (playmodeState == 0)
            playmodeChanged();
        break;
    case SESSION_CREATING_SEAMLESS:
        m_creatingQuery = sEmpty;
        m_sessionState = SESSION_ESTABLISHED;
        changePlaybackState(playState());
        if (isIPod())
            TRACE_ERROR(trace, msgIPodCreatingSeamless);
        if (playmodeState == 0)
            playmodeChanged();
        break;
    case SESSION_QUEUED_CHANGE:
        m_creatingQuery = sEmpty;
        if (isIPod())
            TRACE_ERROR(trace, msgIPodQueued);
        if (m_query == m_queuedQuery) {
            TRACE_INFO(trace, msgNoNeedForQueued, m_queuedSeamless ? sTrue : sFalse);
            m_sessionState = SESSION_ESTABLISHED;
            if (m_queuedSeamless) {
                changePlaybackState(playState());
            } else {
                if (!isDVD())
                    m_player->changeTrack(&m_track, &m_position, 1);
                if (playState() != PLAY_STATE_PAUSED)
                    changePlaybackState(PLAY_STATE_PLAYING);
                else
                    changePlaybackState(playState());
            }
            if (playmodeState == 0)
                playmodeChanged();
        } else {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(msgCreatingQueued, m_queuedSeamless ? sSeamless : sNonSeamless, m_queuedQuery.c_str());
            if (m_queuedSeamless)
                m_sessionState = SESSION_CREATING_SEAMLESS;
            else
                m_sessionState = SESSION_CREATING_NORMAL;
            createTracksession(m_queuedQuery, m_queuedSeamless);
        }
        break;
    default:
        TRACE_ERROR(trace, msgUnknownSessionState, m_sessionState);
        break;
    }
    m_trackChanging = 0;
    pruneMappings();
}
