/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN16CFolderMediumKeyC1Ev=0x091825b2 _ZN16CFolderMediumKeyD1Ev=0x091825ec */
#include "CPMMEPlayerFolderCtrl.h"

int ftypeFromId(const long long &id) __asm__("FUN_0879ce0c");
int folderTypeFromFtype(int ftype) __asm__("FUN_0879ce60");

extern const CHBTraceInfo traceFolderFromTrack __asm__("d_09cfa0f0");
extern const char sGetFolderFromTrack[] __asm__("s_09610ed4");
extern const char sMediaChanged[] __asm__("s_09610efc");
extern const char sWrongMediaPlaying[] __asm__("s_09610f34");
extern const char sFolderFromTrackEmpty[] __asm__("s_09610f88");
extern const char sNotFolderFromTrack[] __asm__("s_09610fbc");

static inline bool isQuery(CMediaResultSet *query, CMediaResultSet *result)
{
    return query == result;
}

void CPMMEPlayerFolderCtrl::vcGetFolderFromTrack(CMediaResultSet *result)
{
    CHBTrace trace(&traceFolderFromTrack);
    if (isQuery(m_firstQuery, result) && m_firstQuery != 0) {
        trace.info(sGetFolderFromTrack);
        if (m_firstQuery->rowCount() != 0) {
            CMediaRow row;
            CHBVariant64 value;
            CFolderMediumKey key;
            m_firstQuery->row(0, row);
            value = row.get(2);
            key.m_mediaID = value.toInt64();
            value = row.get(3);
            key.m_deviceID = value.toInt64();
            if (m_medium.m_mediaID != key.m_mediaID && m_medium.m_deviceID != key.m_deviceID)
                trace.info(sMediaChanged);
            if (m_medium.m_mediaID == key.m_mediaID && m_medium.m_deviceID == key.m_deviceID) {
                value = row.get(0);
                long long folderID = value.toInt64();
                value = row.get(1);
                m_counters.m_ftype = ftypeFromId(value.toInt64());
                value = row.get(4);
                m_counters.m_file = value.toString();
                value = row.get(5);
                m_counters.m_entryID = value.toInt64();
                bool complete = folderID == lastEntry(m_counters.m_path).id &&
                    (folderTypeFromFtype(m_counters.m_ftype) == entryFromEnd(m_counters.m_path, 1).type ||
                     m_responses->contentFilter() == 0);
                if (complete) {
                    m_responses->updatePlaylistPath(m_counters.m_path, m_counters.m_file, m_counters.m_entryID, 0, 0);
                    stopQuery(&m_firstQuery);
                } else {
                    m_counters.m_path.clear();
                    stopQuery(&m_secondQuery);
                    selectInfoFromFolder(folderID);
                }
            } else {
                trace.error(sWrongMediaPlaying);
                stopQuery(&m_firstQuery);
            }
        } else {
            trace.warning(sFolderFromTrackEmpty);
            stopQuery(&m_firstQuery);
        }
    } else {
        trace.error(sNotFolderFromTrack);
    }
}
