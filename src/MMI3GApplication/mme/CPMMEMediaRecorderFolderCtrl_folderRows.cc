/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN18CPlaylistEntryListD1Ev=0x08776d68 */
#include "CHBTrace.h"
#include "CPMMEMediaRecorderFolderCtrl.h"

int ftypeFromId(const long long &id) __asm__("FUN_0879ce0c");
void stripExtension(CHBString &name) __asm__("FUN_0879cec8");

extern const CHBTraceInfo traceFolderRows __asm__("d_09cf95d8");
extern const char sFolderFlags[] __asm__("s_09603aac");
extern const char sFoldersWhereZero[] __asm__("s_09603adc");
extern const char sTracksWhereZero[] __asm__("s_09603aec");

void CPMMEMediaRecorderFolderCtrl::onFolderRows(CMediaResultSet *folders, CMediaResultSet *tracks)
{
    CHBTrace trace(&traceFolderRows);
    CPlaylistEntryList entries;
    unsigned count;
    if (folders != 0) {
        count = folders->rowCount();
        if (count != 0) {
            CMediaRow row;
            CHBVariant64 value;
            for (unsigned i = 0; i < count; i++) {
                CPlaylistEntry entry;
                folders->row(i, row);
                entry.id = rowUInt64(row, 0);
                entry.name = rowString(row, 1);
                int parentType = lastEntry(m_path).type;
                if (parentType == 6)
                    entry.type = 5;
                else
                    entry.type = 4;
                int allFlags = rowInt(row, 2);
                int flag = 0;
                m_dms->getSelectionFlag(allFlags, flag);
                trace.info(sFolderFlags, entry.id, allFlags, flag);
                if (flag == 1)
                    flag = 0x20;
                else if (flag == 2)
                    flag = 0x40;
                else
                    flag = 0;
                entry.flags = flag;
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
                int synced = rowInt(row, 6);
                int flags = track.flags;
                if (synced == 0)
                    flags |= 4;
                track.flags = flags;
                traceTrack(entry);
                stripExtension(entry.name);
                entries.append(entry);
            }
        } else {
            trace.info(sTracksWhereZero);
        }
    }
    m_responses->updateEntries(entries, m_counters.m_folderOffset);
    m_syncPending = 0;
    m_queue.reset();
    stopQuery(&m_foldersInFolderQuery);
}
