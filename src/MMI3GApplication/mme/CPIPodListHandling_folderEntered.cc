/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN14SIPodListEntryC1Ev=0x08787e3c _ZN14SIPodListEntryD1Ev=0x08787e5c */
#include "CPIPodListHandling.h"

extern const CHBTraceInfo traceFolderEntered __asm__("d_09cf8980");
extern const char msgFolderChanged[] __asm__("s_095f3ee4");
extern const char msgAlreadyEstablished[] __asm__("s_095f3f30");

void CPIPodFolderList::onFolderEntered()
{
    CHBTrace trace(&traceFolderEntered);
    int entryCount = m_explorer->entryCount();
    if (trace.isEnabled(64))
        trace.debug(msgFolderChanged, m_folderState, m_listState, ((const CPFolderPath &)m_requestedPath).last().m_id,
                    ((const CPFolderPath &)m_requestedPath).last().m_title.c_str(), entryCount);
    if (m_folderState == FOLDER_STATE_ESTABLISHED)
        trace.error(msgAlreadyEstablished);
    m_data->m_sequence.sequenceNumber(((const CPFolderPath &)m_requestedPath).last().m_id);
    m_folderState = FOLDER_STATE_ESTABLISHED;
    setBrowsePath(m_requestedPath, entryCount);
    m_requestedPath.clear();
    m_responses->responseFolderPath((const CPlaylist &)m_browsePath);
    if (isPlaybackFolder())
        publishEntryCount(m_playbackCount);
    else
        publishEntryCount(m_browseCount);
}
