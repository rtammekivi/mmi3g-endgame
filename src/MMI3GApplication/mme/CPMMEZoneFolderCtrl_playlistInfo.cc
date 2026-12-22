/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN14CPlaylistEntryC1ExRK9CHBStringS2_iii=0x09077a68 _ZN14CPlaylistEntryD1Ev=0x087743ec */
#include "CPMMEZoneFolderCtrl.h"

extern const CHBTraceInfo tracePlaylistInfo __asm__("d_09cfa264");
extern const char sFolderID[] __asm__("s_09613d54");
extern const char sName[] __asm__("s_09613d6c");
extern const char sPlaylistID[] __asm__("s_09613d88");
extern const char sNoFile[] __asm__("s_09613b84");

void CPMMEZoneFolderCtrl::vcPlaylistInfo(CMediaResultSet *result)
{
    CHBTrace trace(&tracePlaylistInfo);
    if (result->rowCount() != 0) {
        CMediaRow row;
        result->row(0, row);
        m_folderID = rowInt64(row, 0);
        CHBString name = rowString(row, 1);
        long long id = rowInt64(row, 2);
        m_file = rowString(row, 3);
        m_entryID = rowInt64(row, 4);
        trace.info(sFolderID, m_folderID);
        if (trace.isEnabled(64)) {
            trace.debug(sName, name.c_str());
        }
        trace.info(sPlaylistID, id);
        if (trace.isEnabled(64)) {
            trace.debug(sName, m_file.c_str());
        }
        m_entries.clear();
        CPlaylistEntry entry(id, name, CHBString(sNoFile), 4, 0, 0);
        m_entries.append(entry);
        m_responses->updatePlaylistPath(m_entries, m_file, m_entryID, (long long)m_folderID, 0);
    }
    m_firstCallback.fire();
}
