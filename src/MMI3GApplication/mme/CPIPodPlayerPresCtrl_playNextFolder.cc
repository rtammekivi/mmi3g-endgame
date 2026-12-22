/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTraceMacros.h"
#include "CPIPodPlayerPresCtrl.h"

extern const CHBTraceInfo tracePlayNextFolder __asm__("d_09cf8788");
extern const char sSeparator[] __asm__("s_095f0584");
extern const char sNoFolderName[] __asm__("s_095f060c");
extern const char sPlaying[] __asm__("s_095f0f38");
extern const char sValid[] __asm__("s_095f1538");
extern const char sInvalid[] __asm__("s_095f1540");
extern const char sCannotSwitch[] __asm__("s_095f1548");
extern const char sLastEntry[] __asm__("s_095f1598");
extern const char sFirstEntry[] __asm__("s_095f15c4");
extern const char sChangeToEntry[] __asm__("s_095f15f0");
extern const char sReady[] __asm__("s_095f1634");

void getFolderPathName(const CPFolderPath &path, CHBString &name) __asm__("FUN_087882e4");
void getEntryFileName(const unsigned long long &entryID, CHBString &name) __asm__("FUN_0878bdc0");

enum { STATE_READY = 1, STATE_BUFFERING = 2, STATE_PLAYING = 3 };

void CPIPodPlayerPresCtrl::playNextFolder()
{
    CHBTrace trace(&tracePlayNextFolder);
    if (m_model->m_20c != 2 || m_model->folderPath().count() <= 0 || m_nextFolder.count() <= 0) {
        TRACE_ERROR(trace, sCannotSwitch, m_model->folderState() == 2 ? sValid : sInvalid, m_model->folderPath().count(),
                    m_nextFolder.count());
        return;
    }
    if (playbackState() != STATE_PLAYING)
        m_model->vf7(STATE_BUFFERING);
    unsigned long long entryID = 0;
    int kind;
    int folder;
    int index;
    m_iPod.mapper().split(static_cast<const CPFolderPath &>(m_nextFolder).last().m_id, kind, folder, index);
    if (m_nextOffset)
        m_iPod.mapper().makeEntryID(entryID, m_nextOffset, index, sLastEntry);
    else
        m_iPod.mapper().makeEntryID(entryID, m_nextOffset, index, sFirstEntry);
    if (static_cast<const CPFolderPath &>(m_nextFolder).last().m_id !=
        static_cast<const CPFolderPath &>(m_model->m_folderPath).last().m_id) {
        m_4b0 = 0;
        m_isShufflePending = 1;
        setPlaybackFolder(m_nextFolder, m_nextEntryCount);
    }
    if (m_entryID != entryID)
        m_isSkipping = 1;
    m_entryID = entryID;
    m_position = 0;
    getFolderPathName(m_nextFolder, m_fileName);
    CHBString name;
    getEntryFileName(entryID, name);
    m_fileName.append(sSeparator);
    m_fileName.append(name);
    m_folderName = sNoFolderName;
    if (trace.isEnabled(64))
        trace.debug(sChangeToEntry, m_fileName.c_str());
    m_player->setFilePos(m_model->mediumID(), m_fileName, 0, 0);
    if (playbackState() == STATE_PLAYING) {
        trace.info(sPlaying);
        m_model->vf7(STATE_PLAYING);
    } else {
        trace.info(sReady);
        m_model->vf7(STATE_READY);
    }
}
