/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN18CPlaylistEntryListD1Ev=0x08776d68 */
#include "CHBTrace.h"
#include "CPMMEPlayerFolderCtrl.h"

int ftypeFromId(const long long &id) __asm__("FUN_0879ce0c");

extern const CHBTraceInfo traceFolderRows __asm__("d_09cfa120");
extern const char sFoldersWhereZero[] __asm__("s_09611160");
extern const char sTracksWhereZero[] __asm__("s_09611180");

void CPMMEPlayerFolderCtrl::onFolderRows(CMediaResultSet *folders, CMediaResultSet *tracks)
{
    CHBTrace trace(&traceFolderRows);
    CPlaylistEntryList entries;
    unsigned count = 0;
    if (m_path.count <= 1 && m_filterQuery.m_cacheValid != 0 && m_counters.m_folderOffset <= 1) {
        CPlaylistEntryList *cached = m_countQuery.cachedEntries(2, count, count);
        if (cached != 0) {
            for (int i = 0; i < cached->count; i++) {
                entries.append((*cached)[i]);
            }
        }
    }
    if (folders != 0) {
        count = folders->rowCount();
        if (count != 0) {
            CMediaRow row;
            CHBVariant64 value;
            CPlaylistEntry entry;
            for (unsigned i = 0; i < count; i++) {
                folders->row(i, row);
                entry.id = rowUInt64(row, 0);
                entry.name = rowString(row, 1);
                int parentType = lastEntry(m_path).type;
                if (parentType == 6)
                    entry.type = 5;
                else
                    entry.type = 4;
                int flags = rowInt(row, 2);
                if (flags == 1)
                    flags = 0x20;
                else
                    flags = flags == 2 ? 0x40 : 0;
                entry.flags = flags;
                traceEntry(entry);
                entries.append(entry);
            }
        } else {
            trace.info(sFoldersWhereZero);
        }
    }
    if (tracks != 0) {
        count = tracks->rowCount();
        if (count != 0) {
            CMediaRow row;
            for (unsigned i = 0; i < count; i++) {
                CPlaylistEntry entry;
                tracks->row(i, row);
                entry.id = rowInt64(row, 0);
                entry.name = rowString(row, 1);
                long long fid = rowInt64(row, 2);
                CPlaylistEntry &track = entry;
                track.type = ftypeFromId(fid);
                track.m_20 = rowInt(row, 3);
                track.displayName = rowString(row, 4);
                track.flags = rowInt(row, 5) == 1 ? 0x20 : 0;
                if (rowInt(row, 6) <= 0)
                    track.flags |= 4;
                if (rowInt(row, 7) > 0)
                    track.flags |= 2;
                traceTrack(entry);
                entries.append(entry);
            }
        } else {
            trace.info(sTracksWhereZero);
        }
    }
    if (m_path.size() > 0) {
        if (m_entryCache.m_parentID == m_path.lastEntry().id && entries.size() == 0) {
            entries.append(m_entryCache.m_entry);
        }
    }
    onEntries(entries, m_counters.m_folderOffset, 1);
    m_queue.reset();
    stopQuery(&m_foldersInFolderQuery);
}
