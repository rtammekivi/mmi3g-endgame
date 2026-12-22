/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPIPodPlayerPresCtrl.h"

extern const CHBTraceInfo traceSkipFolder __asm__("d_09cf8794");
extern const char sFolderTooShort[] __asm__("s_095f0d48");
extern const char sSongsFolderWait[] __asm__("s_095f0dd0");
extern const char sUnexpectedWait[] __asm__("s_095f0e64");
extern const char sSongsFolder[] __asm__("s_095f0eb8");
extern const char sPlaying[] __asm__("s_095f0f38");
extern const char sSearchAndWait[] __asm__("s_095f0f70");
extern const char sSearch[] __asm__("s_095f0fc8");

enum { STATE_READY = 1, STATE_BUFFERING = 2, STATE_PLAYING = 3, STATE_STOPPED = 4 };
enum { FOLDER_SKIP_SEARCH_WAIT = 1, FOLDER_SKIP_SEARCH = 2, FOLDER_SKIP_WAIT = 3 };

void CPIPodPlayerPresCtrl::skipFolder(int waitForStop, int previous)
{
    CHBTrace trace(&traceSkipFolder);
    CPFolderPath &folder = m_model->playbackFolder();
    if (waitForStop && playbackState() == STATE_STOPPED)
        waitForStop = 0;
    m_isSkipPending = 0;
    m_skipBuffer = 0;
    m_pendingOffset = -1;
    int depth = folder.count();
    if (depth <= 1) {
        trace.error(sFolderTooShort);
        return;
    }
    if (depth == 2) {
        m_model->vf7(STATE_BUFFERING);
        if (waitForStop) {
            if (trace.isEnabled(64))
                trace.debug(sSongsFolderWait, folder.last().m_name.c_str());
            m_nextFolder = m_playbackFolder;
            m_nextOffset = 0;
            m_nextEntryCount = m_entryCount;
            m_folderSkipState = FOLDER_SKIP_WAIT;
            if (previous)
                trace.warning(sUnexpectedWait);
        } else {
            if (trace.isEnabled(64))
                trace.debug(sSongsFolder, folder.last().m_name.c_str());
            m_model->vf7(STATE_BUFFERING);
            if (previous)
                m_player->setTrackPos(m_entryCount, 0, 0);
            else
                m_player->setTrackPos(1, 0, 0);
            if (playbackState() == STATE_PLAYING) {
                trace.info(sPlaying);
                m_model->vf7(STATE_PLAYING);
            } else {
                m_model->vf7(STATE_READY);
            }
        }
    } else {
        m_model->vf7(STATE_BUFFERING);
        if (waitForStop) {
            trace.info(sSearchAndWait);
            m_folderSkipState = FOLDER_SKIP_SEARCH_WAIT;
        } else {
            trace.info(sSearch);
            m_folderSkipState = FOLDER_SKIP_SEARCH;
        }
        m_folderSearch.start(m_model->mediumID(), searchListener(), folder, previous);
    }
}
