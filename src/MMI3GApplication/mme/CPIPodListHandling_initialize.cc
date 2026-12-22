/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN14SIPodListEntryC1Ev=0x08787e3c _ZN14SIPodListEntryD1Ev=0x08787e5c */
#include "CPIPodListHandling.h"

extern const CHBTraceInfo traceInitialize __asm__("d_09cf8974");
extern const char msgInitialFolder[] __asm__("s_095f3fec");
extern const char msgEmptyFolder[] __asm__("s_095f403c");

void CPIPodFolderList::initialize(CPFolderPath &path, int entryCount, const long long &entryID, const CHBString &name)
{
    CHBTrace trace(&traceInitialize);
    if (path.count() > 0) {
        CHBString pathName;
        getFolderPathName(path, pathName);
        if (trace.isEnabled(64))
            trace.debug(msgInitialFolder, pathName.c_str(), path.last().m_name.c_str(), path.last().m_id, entryCount);
        m_folderState = FOLDER_STATE_ESTABLISHED;
        SIPodListEntry entry;
        entry.m_fileName = name;
        entry.m_entry.m_id = entryID;
        entry.m_entry.m_name = name;
        m_entries.clear();
        m_entries.append(entry);
        m_playbackCount = entryCount;
        setPlaybackPath(path);
        setBrowsePath(path, entryCount);
        m_responses->responseFolderPath((const CPlaylist &)path);
        publishEntryCount(entryCount);
        m_isUninitialized = 0;
    } else {
        trace.error(msgEmptyFolder);
    }
}
