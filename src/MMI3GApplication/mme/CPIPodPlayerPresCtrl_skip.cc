/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPIPodPlayerPresCtrl.h"

extern const CHBTraceInfo traceRequestSkip __asm__("d_09cf88c0");
extern const char sFolderSkipActive[] __asm__("s_095f1004");
extern const char sStopped[] __asm__("s_095f1068");
extern const char sEntryPending[] __asm__("s_095f10c4");
extern const char sNoEntries[] __asm__("s_095f111c");
extern const char sReshuffle[] __asm__("s_095f115c");
extern const char sNextFolder[] __asm__("s_095f11a8");
extern const char sNextManual[] __asm__("s_095f1228");
extern const char sNextMixed[] __asm__("s_095f1268");
extern const char sNextOffset[] __asm__("s_095f12a0");
extern const char sNextBuffered[] __asm__("s_095f12cc");
extern const char sBeginOfSong[] __asm__("s_095f1300");
extern const char sPreviousFolder[] __asm__("s_095f132c");
extern const char sPreviousManual[] __asm__("s_095f1384");
extern const char sPreviousOffset[] __asm__("s_095f13c8");
extern const char sPreviousBuffered[] __asm__("s_095f13f8");
extern const char sNextFolderUnsupported[] __asm__("s_095f1430");
extern const char sPreviousFolderUnsupported[] __asm__("s_095f1464");
extern const char sUnknownMode[] __asm__("s_095f1498");

enum { SKIP_NEXT, SKIP_PREVIOUS, SKIP_PREVIOUS_ENTRY, SKIP_NEXT_FOLDER, SKIP_PREVIOUS_FOLDER };
enum { STATE_STOPPED = 4 };
enum { KEY_NEXT_TITLE = 15, KEY_BEGIN_OF_TITLE = 16 };
enum { BEGIN_OF_SONG_LIMIT = 9999 };

void CPIPodPlayerPresCtrl::requestSkip(const int &mode)
{
    CHBTrace trace(&traceRequestSkip);
    if (m_folderSkipState != 0) {
        trace.warning(sFolderSkipActive, mode, m_folderSkipState);
        return;
    }
    if (playbackState() == STATE_STOPPED) {
        trace.warning(sStopped);
        return;
    }
    if (m_pendingOffset != -1) {
        trace.warning(sEntryPending, m_pendingOffset);
        return;
    }
    if (m_entryCount <= 0) {
        trace.error(sNoEntries, m_entryCount);
        return;
    }
    int isNextTitle = 0;
    int offset = entryOffset(m_entryID);
    switch (mode) {
    case SKIP_NEXT: {
        m_position = 0;
        int step = 1;
        if (offset + m_skipBuffer + step >= m_entryCount) {
            if (isShuffleRestart()) {
                trace.info(sReshuffle);
                m_isShufflePending = 1;
            }
            if (m_model->playmode() == 0) {
                trace.info(sNextFolder, m_skipBuffer, offset, m_entryCount);
                skipFolder(0, 0);
                break;
            }
        }
        if (m_isSkipPending == 0) {
            m_isSkipPending = step;
            offset += step;
            if (offset >= m_entryCount) {
                offset = 0;
                if (isMixedMode())
                    isNextTitle = 1;
            }
            setPlaybackOffset(offset);
            m_isSkipping = 1;
            if (m_entryCount == 1) {
                trace.info(sNextManual, offset, m_fileName.c_str());
                m_player->setFilePos(m_model->mediumID(), m_fileName, 0, 0);
            } else if (isNextTitle) {
                trace.info(sNextMixed);
                m_dvd->sendKey(KEY_NEXT_TITLE);
            } else {
                trace.info(sNextOffset, offset);
                m_player->setTrackPos(offset + 1, 0, 0);
            }
        } else {
            m_skipBuffer++;
            trace.info(sNextBuffered, m_skipBuffer);
        }
        break;
    }
    case SKIP_PREVIOUS:
    case SKIP_PREVIOUS_ENTRY:
        if (m_position > BEGIN_OF_SONG_LIMIT && m_isSkipPending == 0) {
            trace.info(sBeginOfSong);
            m_position = 0;
            m_dvd->sendKey(KEY_BEGIN_OF_TITLE);
            return;
        }
        m_position = 0;
        if (m_model->playmode() == 0 && offset == 0) {
            trace.info(sPreviousFolder);
            skipFolder(0, 1);
        } else if (m_isSkipPending == 0) {
            m_isSkipPending = 1;
            offset--;
            if (offset < 0)
                offset = m_entryCount - 1;
            setPlaybackOffset(offset);
            m_isSkipping = 1;
            if (m_entryCount == 1) {
                trace.info(sPreviousManual, offset, m_fileName.c_str());
                m_player->setFilePos(m_model->mediumID(), m_fileName, 0, 0);
            } else {
                trace.info(sPreviousOffset, offset);
                m_player->setTrackPos(offset + 1, 0, 0);
            }
        } else {
            m_skipBuffer--;
            trace.info(sPreviousBuffered, m_skipBuffer);
        }
        break;
    case SKIP_NEXT_FOLDER:
        trace.error(sNextFolderUnsupported);
        break;
    case SKIP_PREVIOUS_FOLDER:
        trace.error(sPreviousFolderUnsupported);
        break;
    default:
        trace.warning(sUnknownMode);
        break;
    }
}
