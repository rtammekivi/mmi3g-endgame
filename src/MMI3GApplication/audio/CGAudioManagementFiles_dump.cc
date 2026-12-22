/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CMediaFolderGroupC1ERKS_=0x085d761c _ZN17CMediaFolderGroupD1Ev=0x085d48f0 _ZN15CMediaFileGroupC1ERKS_=0x085d60e8 _ZN15CMediaFileGroupD1Ev=0x085d4960 */
#include "CGAudioManagementFiles.h"

extern const CHBTraceInfo traceDumpStatus __asm__("d_09ce1a8c");
extern const char sConnected[] __asm__("s_0958e470");
extern const char sNotConnected[] __asm__("s_0958e47c");
extern const char sFileCounts[] __asm__("s_0958e48c");
extern const char sTrue[] __asm__("s_0958e4c8");
extern const char sFalse[] __asm__("s_0958e4d0");
extern const char sSource[] __asm__("s_0958e4d8");
extern const char sStatus[] __asm__("s_0958e4fc");
extern const char sError[] __asm__("s_0958e50c");
extern const char sPlayed[] __asm__("s_0958e51c");
extern const char sFolderListSize[] __asm__("s_0958e558");
extern const char sFolder[] __asm__("s_0958e570");
extern const char sTrackListSize[] __asm__("s_0958e5b8");
extern const char sFile[] __asm__("s_0958e5cc");

void CGAudioManagementDevCtrl::dumpStatus()
{
    CHBTrace trace(&traceDumpStatus);
    if (m_player != 0) {
        trace.info(m_player->isConnected() ? sConnected : sNotConnected);
        trace.info(sFileCounts, m_countFiles, m_countReceivedFiles);
        if (trace.isEnabled(64))
            trace.debug(sSource, m_sourceName.c_str(), m_oldStyleFBlock ? sTrue : sFalse);
        trace.info(sStatus, m_status);
        trace.info(sError, m_error);
        if (trace.isEnabled(64))
            trace.debug(sPlayed, m_playedId >> 16, m_playedId & 0xffff, m_playedId, m_timePosition);
        if (trace.isEnabled(64))
            trace.debug(sFolderListSize, m_folders.count());
        for (int i = 0; i < m_folders.count(); i++) {
            CMediaFolderGroup group = m_folders[i];
            for (int j = 0; j < group.m_folders.count(); j++) {
                if (trace.isEnabled(64)) {
                    unsigned parentId = (unsigned)group.m_folderId >> 16;
                    const int &entry = group.m_folders.at(j).m_id;
                    unsigned entryId = (unsigned)group.m_folders.at(j).m_id >> 16;
                    const char *name = group.m_folders.at(j).m_name.c_str();
                    trace.debug(sFolder, group.m_folderId, parentId, entry, entryId, name);
                }
            }
        }
        if (trace.isEnabled(64))
            trace.debug(sTrackListSize, m_files.count());
        for (int i = 0; i < m_files.count(); i++) {
            CMediaFileGroup group = m_files[i];
            for (int j = 0; j < group.m_files.count(); j++) {
                if (trace.isEnabled(64)) {
                    unsigned parentId = (unsigned)group.m_folderId >> 16;
                    const int &entry = group.m_files.at(j).m_id;
                    unsigned short entryId = group.m_files.at(j).m_id;
                    const int &length = group.m_files.at(j).m_length;
                    const char *name = group.m_files.at(j).m_name.c_str();
                    const char *title = group.m_files.at(j).m_title.c_str();
                    trace.debug(sFile, group.m_folderId, parentId, entry, entryId, length, name, title);
                }
            }
        }
    }
}
