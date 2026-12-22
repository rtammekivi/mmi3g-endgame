/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN18CPlaylistEntryListD1Ev=0x08776d68 */
#include "CPMMEPlayerFolderCtrl.h"

extern const CHBTraceInfo tracePlaylistOffsetResult __asm__("d_09cf9e14");
extern const char sPlaylistFileFormat[] __asm__("s_09611088");
extern const char sPlaylistFolderName[] __asm__("s_09610910");
extern const char sPlaylistOffsetNotThree[] __asm__("s_09611098");
extern const unsigned syncOptionPlaylists __asm__("d_09933954");

void CPMMEPlayerFolderCtrl::vcGetOffsetFromPlaylistTrack(int id, CMediaResultSet *result)
{
    CHBTrace trace(&tracePlaylistOffsetResult);
    if (result->rowCount() == 3) {
        CHBString file;
        CMediaRow row;
        result->row(0, row);
        long long folderID = row.get(0).toInt64();
        result->row(1, row);
        long long fileID = row.get(0).toInt64();
        result->row(2, row);
        CHBString name = row.get(0).toString();
        file.format(sPlaylistFileFormat, folderID, fileID, name.c_str());
        CPlaylistEntry entry;
        CPlaylistEntryList path;
        path.append(rootEntry());
        entry.setPlaylists();
        path.append(entry);
        if (trace.isEnabled(64)) {
            trace.debug(sPlaylistFolderName, playlistName());
        }
        entry.id = m_playlistID;
        entry.name = m_playlistName;
        entry.displayName = m_playlistName;
        entry.flags = 0;
        entry.type = 5;
        path.append(entry);
        m_responses->updatePlaylistPath(path, file, 0, 0, 0);
    } else {
        trace.error(sPlaylistOffsetNotThree);
        if ((m_syncOptions & syncOptionPlaylists) >= syncOptionPlaylists) {
            m_responses->requestTracksession((unsigned)m_medium.m_0[2], 1);
        }
    }
}
