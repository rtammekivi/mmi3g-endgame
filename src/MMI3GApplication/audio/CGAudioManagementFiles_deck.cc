/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGAudioManagementFiles.h"

extern const CHBTraceInfo traceDeckState __asm__("d_09ce1a2c");
extern const char sPlaying[] __asm__("s_0958f1e0");
extern const char sStopped[] __asm__("s_0958f1f8");
extern const char sPaused[] __asm__("s_0958f210");
extern const char sLoading[] __asm__("s_0958f228");
extern const char sUnload[] __asm__("s_0958f23c");
extern const char sForward[] __asm__("s_0958f250");
extern const char sBackward[] __asm__("s_0958f264");
extern const char sFastForward[] __asm__("s_0958f278");
extern const char sFastBackward[] __asm__("s_0958f28c");
extern const char sEmpty[] __asm__("s_0958f2a0");
extern const char sSlowForward[] __asm__("s_0958f2b4");
extern const char sSlowBackward[] __asm__("s_0958f2cc");
extern const char sFilePlaying[] __asm__("s_0958f2e4");
extern const char sRetract[] __asm__("s_0958f300");
extern const char sStepByStep[] __asm__("s_0958f330");
extern const char sPreStop[] __asm__("s_0958f360");
extern const char sRewindToBegin[] __asm__("s_0958f390");
extern const char sForwardToEnd[] __asm__("s_0958f3cc");
extern const char sSearchNextTitle[] __asm__("s_0958f404");
extern const char sSearchLastTitle[] __asm__("s_0958f448");
extern const char sFileTransfer[] __asm__("s_0958f48c");
extern const char sUnexpected[] __asm__("s_0958f4c0");
extern const char sClearLists[] __asm__("s_0958f4d8");

enum {
    DECK_PLAYING = 0,
    DECK_STOPPED = 1,
    DECK_PAUSED = 2,
    DECK_LOADING = 3,
    DECK_UNLOAD = 4,
    DECK_FORWARD = 5,
    DECK_BACKWARD = 6,
    DECK_FAST_FORWARD = 7,
    DECK_FAST_BACKWARD = 8,
    DECK_EMPTY = 9,
    DECK_RETRACT = 10,
    DECK_SLOW_FORWARD = 32,
    DECK_SLOW_BACKWARD = 33,
    DECK_STEP_BY_STEP = 34,
    DECK_PRE_STOP = 35,
    DECK_REWIND_TO_BEGIN = 48,
    DECK_FORWARD_TO_END = 49,
    DECK_SEARCH_NEXT_TITLE = 50,
    DECK_SEARCH_LAST_TITLE = 51,
    DECK_FILE_PLAYING = 64,
    DECK_FILE_TRANSFER = 65
};

enum { LOADER_LOADING = 3, MEDIUM_TYPE_DATA = 3 };

void CGAudioManagementDevCtrl::updateDeckState()
{
    CHBTrace trace(&traceDeckState);
    if (m_player != 0) {
        int oldLoaderState = m_loaderState;
        int oldPlaybackState = m_playbackState;
        m_oldMediaState = m_mediaState;
        switch (m_player->deckInfo()->state()) {
        case DECK_PLAYING:
            trace.info(sPlaying);
            m_playbackState = 1;
            m_loaderState = 1;
            m_mediaState = 2;
            break;
        case DECK_STOPPED:
            if (m_isDisconnected == 0 && m_312 == 1) {
                stopDeck();
                return;
            }
            trace.info(sStopped);
            m_playbackState = 3;
            m_loaderState = 1;
            m_mediaState = 3;
            break;
        case DECK_PAUSED:
            trace.info(sPaused);
            m_playbackState = 2;
            m_loaderState = 1;
            m_mediaState = 4;
            break;
        case DECK_LOADING:
            trace.info(sLoading);
            m_playbackState = 3;
            m_loaderState = 3;
            m_mediaState = 5;
            break;
        case DECK_UNLOAD:
            trace.info(sUnload);
            m_playbackState = 3;
            m_loaderState = 2;
            m_mediaState = 6;
            break;
        case DECK_FORWARD:
            trace.info(sForward);
            m_playbackState = 4;
            m_loaderState = 1;
            m_mediaState = 7;
            break;
        case DECK_BACKWARD:
            trace.info(sBackward);
            m_playbackState = 5;
            m_loaderState = 1;
            m_mediaState = 8;
            break;
        case DECK_FAST_FORWARD:
            trace.info(sFastForward);
            m_playbackState = 4;
            m_loaderState = 1;
            m_mediaState = 9;
            break;
        case DECK_FAST_BACKWARD:
            trace.info(sFastBackward);
            m_playbackState = 5;
            m_loaderState = 1;
            m_mediaState = 10;
            break;
        case DECK_EMPTY:
            trace.info(sEmpty);
            m_playbackState = 0;
            m_loaderState = 1;
            m_mediaState = 1;
            break;
        case DECK_SLOW_FORWARD:
            trace.info(sSlowForward);
            m_playbackState = 4;
            m_loaderState = 1;
            m_mediaState = 11;
            break;
        case DECK_SLOW_BACKWARD:
            trace.info(sSlowBackward);
            m_playbackState = 5;
            m_loaderState = 1;
            m_mediaState = 12;
            break;
        case DECK_FILE_PLAYING:
            trace.info(sFilePlaying);
            m_playbackState = 1;
            m_loaderState = 1;
            m_mediaState = 13;
            break;
        case DECK_RETRACT:
            trace.info(sRetract);
            m_playbackState = 0;
            m_loaderState = 1;
            m_mediaState = 14;
            break;
        case DECK_STEP_BY_STEP:
            trace.info(sStepByStep);
            m_playbackState = 0;
            m_loaderState = 1;
            m_mediaState = 15;
            break;
        case DECK_PRE_STOP:
            trace.info(sPreStop);
            m_playbackState = 0;
            m_loaderState = 1;
            m_mediaState = 16;
            break;
        case DECK_REWIND_TO_BEGIN:
            trace.info(sRewindToBegin);
            m_playbackState = 0;
            m_loaderState = 1;
            m_mediaState = 17;
            break;
        case DECK_FORWARD_TO_END:
            trace.info(sForwardToEnd);
            m_playbackState = 0;
            m_loaderState = 1;
            m_mediaState = 18;
            break;
        case DECK_SEARCH_NEXT_TITLE:
            trace.info(sSearchNextTitle);
            m_playbackState = 0;
            m_loaderState = 1;
            m_mediaState = 19;
            break;
        case DECK_SEARCH_LAST_TITLE:
            trace.info(sSearchLastTitle);
            m_playbackState = 0;
            m_loaderState = 1;
            m_mediaState = 20;
            break;
        case DECK_FILE_TRANSFER:
            trace.info(sFileTransfer);
            m_playbackState = 0;
            m_loaderState = 1;
            m_mediaState = 21;
            break;
        default:
            trace.info(sUnexpected);
            break;
        }
        if (m_isDisconnected != 0 && m_player->deckInfo()->state() != DECK_STOPPED)
            m_isDisconnected = 0;
        if (m_oldMediaState != m_mediaState)
            requestLoaderInfo();
        if (oldPlaybackState != m_playbackState)
            playbackStateChanged();
        if (m_player->deckInfo()->state() == DECK_LOADING || m_player->deckInfo()->state() == DECK_UNLOAD
            || m_player->deckInfo()->state() == DECK_EMPTY) {
            trace.info(sClearLists);
            m_countFiles = -1;
            m_countReceivedFiles = 0;
            m_playedId = 0;
            m_timePosition = 0;
            m_files.removeAll();
            m_folders.removeAll();
        }
        if (oldLoaderState == LOADER_LOADING && m_loaderState != LOADER_LOADING
            && ((m_countFiles == m_countReceivedFiles && m_countFiles != 0)
                || (m_media[m_activeMedium - 1].m_state == 4 && m_media[m_activeMedium - 1].m_type == MEDIUM_TYPE_DATA)
                || m_media[m_activeMedium - 1].m_state == 7 || m_media[m_activeMedium - 1].m_state == 0
                || m_media[m_activeMedium - 1].m_state == 6))
            allFilesReceived();
        if (m_loaderState != LOADER_LOADING)
            requestDeviceState();
    }
}
