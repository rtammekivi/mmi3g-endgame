/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTraceMacros.h"
#include "CPIPodPlayerPresCtrl.h"

extern const CHBTraceInfo traceRequestSetEntry __asm__("d_09cf88cc");
extern const char sValid[] __asm__("s_095f1538");
extern const char sInvalid[] __asm__("s_095f1540");
extern const char sInvalidFolder[] __asm__("s_095f1f30");
extern const char sSeeking[] __asm__("s_095f1f98");
extern const char sFolderSearch[] __asm__("s_095f1fcc");
extern const char sIllegalEntry[] __asm__("s_095f200c");
extern const char sBuffered[] __asm__("s_095f20c8");
extern const char sIgnoreEntry[] __asm__("s_095f2104");
extern const char sIgnoreReselect[] __asm__("s_095f216c");
extern const char sStopped[] __asm__("s_095f21a8");
extern const char sPrefix[] __asm__("s_095f060c");
extern const char sTitleFailed[] __asm__("s_095f2200");
extern const char sReselect[] __asm__("s_095f224c");
extern const char sChangeTo[] __asm__("s_095f2258");
extern const char sSetEntry[] __asm__("s_095f2264");
extern const char sSetOffset[] __asm__("s_095f228c");

enum { TRACE_DEBUG = 64 };
enum { STATUS_VALID = 2 };
enum { STATE_PLAYING = 1, STATE_CHANGING, STATE_PAUSED, STATE_STOPPED };
enum { SKIP_RUNNING = 1 };

void CPIPodPlayerPresCtrl::requestSetEntry(const unsigned long long &entryID, const int &)
{
    CHBTrace trace(&traceRequestSetEntry);
    int isOffsetValid = 0;
    int isReselect = 0;
    if (!(m_model->m_20c == STATUS_VALID && m_model->m_210 == STATUS_VALID && m_model->folderPath().count() > 0 &&
          m_model->browsePath().count() > 0)) {
        const char *playbackFolder = m_model->folderState() == STATUS_VALID ? sValid : sInvalid;
        const char *browseFolder = m_model->browseState() == STATUS_VALID ? sValid : sInvalid;
        TRACE_ERROR(trace, sInvalidFolder, playbackFolder, browseFolder, m_model->folderPath().count(),
                    m_model->browsePath().count());
        return;
    }
    if (m_seekState->isSeeking == 1) {
        TRACE_ERROR(trace, sSeeking);
        return;
    }
    if (m_folderSkipState != 0) {
        TRACE_WARNING(trace, sFolderSearch);
        return;
    }
    if (m_model->browsePath().last().m_id != m_model->folderPath().last().m_id) {
        int browseFolder;
        int kind;
        int index;
        int entryFolder;
        m_iPod.mapper().split(m_model->browsePath().last().m_id, kind, index, browseFolder);
        m_iPod.mapper().split((const long long &)entryID, kind, entryFolder, index);
        if (browseFolder != entryFolder) {
            TRACE_ERROR(trace, sIllegalEntry, entryID, m_model->browsePath().last().m_id,
                        m_model->browsePath().last().m_name.c_str(), entryFolder, browseFolder);
            return;
        }
    }
    if (m_isSkipping == SKIP_RUNNING) {
        m_skipBuffer = 0;
        m_pendingOffset = entryOffset(entryID);
        TRACE_INFO(trace, sBuffered, m_pendingOffset);
        return;
    }
    if (entryID == m_entryID) {
        if (m_position == 0) {
            TRACE_WARNING(trace, sIgnoreEntry, entryID, m_isSkipping);
            return;
        }
        if (isMixedMode() == 1) {
            TRACE_WARNING(trace, sIgnoreReselect, entryID);
            return;
        }
        isReselect = 1;
    } else {
        if (isShuffleRestart() == 1) {
            isOffsetValid = 1;
            if (playbackState() == STATE_STOPPED) {
                TRACE_WARNING(trace, sStopped);
                isOffsetValid = 0;
            }
        } else {
            m_4b0 = 0;
            m_isShufflePending = 1;
        }
        m_isSkipping = SKIP_RUNNING;
    }
    m_folderSkipState = 0;
    m_folderSearch.reset();
    m_model->vf7(STATE_CHANGING);
    if (m_model->browsePath().last().m_id != m_model->folderPath().last().m_id)
        setPlaybackFolder(m_model->browsePath(), m_model->m_19c);
    m_entryID = entryID;
    m_position = 0;
    getFileName(entryID, sPrefix, m_fileName);
    CHBString title;
    if (!m_iPod.getTitleInfo(entryID, title, m_folderName))
        TRACE_ERROR(trace, sTitleFailed, entryID);
    if ((isOffsetValid ^ 1) | isReselect) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(sSetEntry, isReselect ? sReselect : sChangeTo, m_fileName.c_str(), entryID);
        m_isSkipping = SKIP_RUNNING;
        m_player->setFilePos(m_model->mediumID(), m_fileName, 0, 0);
    } else {
        int offset = entryOffset(entryID);
        TRACE_INFO(trace, sSetOffset, offset, entryID);
        m_player->setTrackPos(offset + 1, 0, 0);
    }
    if (playbackState() != STATE_PAUSED)
        m_model->vf7(STATE_PLAYING);
    else
        m_model->vf7(playbackState());
    setPlayPosition(entryID);
}
