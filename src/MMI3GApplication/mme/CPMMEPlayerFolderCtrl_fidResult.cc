/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN21SFolderSelectionEntryC1Ev=0x087b8a6c */
#include "CPMMEPlayerFolderCtrl.h"

extern const CHBTraceInfo traceFidResult __asm__("d_09cf9fa0");
extern const char sLastModeFidNotFound[] __asm__("s_09611464");
extern const char sFidByPathNotFound[] __asm__("s_096114a4");
extern const unsigned syncOptionPlaylists __asm__("d_09933954");

void CPMMEPlayerFolderCtrl::onFidResult(int id, CMediaResultSet *result)
{
    CHBTrace trace(&traceFidResult);
    if (result->rowCount() != 0) {
        CMediaRow row;
        CHBVariant64 value;
        SFolderSelectionEntry entry;
        result->row(0, row);
        entry.folderID = row.get(0).toInt64();
        entry.parentID = row.get(1).toInt64();
        entry.name = row.get(2).toString();
        long long fid = row.get(3).toInt64();
        entry.position = row.get(4).toInt64();
        m_selection.set(fid, entry);
        selectionChanged();
    } else {
        switch (m_entryCache.m_state) {
        case 0:
            trace.error(sLastModeFidNotFound);
            syncFile((m_entryCache.m_state = 3, m_rowCache.m_source.file));
            break;
        case 3:
            trace.error(sFidByPathNotFound);
            m_responses->requestTracksession((unsigned)m_medium.m_0[2], 1);
            break;
        case 5:
            if ((m_syncOptions & syncOptionPlaylists) >= syncOptionPlaylists) {
                m_responses->requestTracksession((unsigned)m_medium.m_0[2], 1);
            }
            break;
        }
    }
}
