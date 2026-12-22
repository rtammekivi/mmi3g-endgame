/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec */
#include "CPMMEPlayerFolderCtrl.h"

int folderTypeFromFtype(int ftype) __asm__("FUN_0879ce60");

extern const CHBTraceInfo traceInfoFromFolder __asm__("d_09cfa0fc");
extern const char sGetInfoFromFolder[] __asm__("s_0961119c");
extern const char sWrongMediaID[] __asm__("s_096111bc");
extern const char sInfoFromFolderEmpty[] __asm__("s_096111e0");
extern const char sNotInfoFromFolder[] __asm__("s_0961120c");

static inline bool isQuery(CMediaResultSet *query, CMediaResultSet *result)
{
    return result == query;
}

void CPMMEPlayerFolderCtrl::vcGetInfoFromFolder(CMediaResultSet *result)
{
    CHBTrace trace(&traceInfoFromFolder);
    if (isQuery(m_secondQuery, result) && result != 0) {
        trace.info(sGetInfoFromFolder);
        if (m_secondQuery->rowCount() != 0) {
            CMediaRow row;
            CHBVariant64 value;
            long long parentID = 0;
            CPlaylistEntry entry;
            m_secondQuery->row(0, row);
            value = row.get(3);
            long long mediumID = value.toInt64();
            if ((unsigned)m_medium.m_0[2] == mediumID) {
                value = row.get(0);
                entry.id = value.toInt64();
                value = row.get(1);
                parentID = value.toInt64();
                value = row.get(2);
                entry.name = value.toString();
                entry.type = 4;
                stopQuery(&m_secondQuery);
                if (parentID != 0) {
                    m_counters.m_path.insert(0, 1, entry);
                    selectInfoFromFolder(parentID);
                } else {
                    if (m_responses->contentFilter() != 0) {
                        entry.type = folderTypeFromFtype(m_counters.m_ftype);
                        m_counters.m_path.insert(0, 1, entry);
                        m_counters.m_path.insert(0, 1, rootEntry());
                    } else {
                        m_counters.m_path.insert(0, 1, entry);
                    }
                    m_responses->updatePlaylistPath(m_counters.m_path, m_counters.m_file, m_counters.m_entryID, 0, 0);
                    stopQuery(&m_firstQuery);
                }
            } else {
                trace.warning(sWrongMediaID);
                stopQuery(&m_firstQuery);
            }
        } else {
            trace.warning(sInfoFromFolderEmpty);
            stopQuery(&m_firstQuery);
        }
    } else {
        trace.error(sNotInfoFromFolder);
    }
}
