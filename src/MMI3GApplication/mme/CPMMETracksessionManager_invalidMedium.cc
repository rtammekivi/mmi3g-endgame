/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CPMMETracksessionManager.h"

enum { TOP_STATE_IDLE, TOP_STATE_CHANGING, TOP_STATE_ESTABLISHED };
enum { PLAYBACK_STATE_STOPPED = 2 };

extern const CHBTraceInfo traceInvalidateMedium __asm__("d_09cf9b18");
extern const char msgEstablishedInvalid[] __asm__("s_09609160");
extern const char msgInvalidWhileChanging[] __asm__("s_096091b0");

void storeLastMode(CPMediaManager *manager) __asm__("FUN_08780c74");

void CPMMETracksessionManager::invalidateMedium(unsigned medium)
{
    int unchanged = 0;
    if (medium == m_establishedMedium) {
        CHBTrace trace(&traceInvalidateMedium);
        m_trackChanging = unchanged;
        switch (m_topState) {
        case TOP_STATE_ESTABLISHED:
            trace.info(msgEstablishedInvalid, medium);
            if (isIPod())
                storeLastMode(m_manager);
            m_mediumId = medium;
            m_lastModeId = m_player->currentTrack();
            m_topState = TOP_STATE_CHANGING;
            changePlaybackState(PLAYBACK_STATE_STOPPED);
            clearEstablishedMedium();
            break;
        case TOP_STATE_CHANGING:
            trace.info(msgInvalidWhileChanging, medium);
            clearEstablishedMedium();
            break;
        }
    }
    if (m_pendingTopState == TOP_STATE_CHANGING && medium == m_pending.m_medium) {
        m_mediumId = medium;
        m_topState = TOP_STATE_CHANGING;
        m_pendingTopState = TOP_STATE_IDLE;
    }
}
