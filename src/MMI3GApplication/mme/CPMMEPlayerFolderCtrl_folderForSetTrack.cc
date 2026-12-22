/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN18CPlaylistEntryListC1Ei=0x08777400 _ZN18CPlaylistEntryListD1Ev=0x08776d68 */
#include "CPMMEPlayerFolderCtrl.h"

extern const CHBTraceInfo traceFolderForSetTrack __asm__("d_09cf9fdc");
extern const char sSelectFolderForSetTrack[] __asm__("s_09610920");
extern const char sSetTrackEmpty[] __asm__("s_0960fe54");
extern const char sNoFolderForSetTrack[] __asm__("s_09610948");
extern const char sNotFolderForSetTrack[] __asm__("s_09610978");

void CPMMEPlayerFolderCtrl::vcFolderForSetTrack(CMediaResultSet *result)
{
    CHBTrace trace(&traceFolderForSetTrack);
    if ((result == m_nextFolderQuery) & (result != 0)) {
        trace.info(sSelectFolderForSetTrack);
        int count = m_nextFolderQuery->rowCount();
        unsigned long long playlistID = 0;
        long long entryID = 0;
        CHBString playlistName(sSetTrackEmpty);
        long long parentID = 0;
        if (count != 0) {
            CMediaRow row;
            CHBVariant64 value;
            m_nextFolderQuery->row(0, row);
            value = row.get(0);
            playlistID = value.toUInt64();
            value = row.get(1);
            entryID = value.toUInt64();
            value = row.get(2);
            playlistName = value.toString();
            value = row.get(3);
            parentID = value.toUInt64();
            m_skipFolderID = playlistID;
        } else {
            trace.warning(sNoFolderForSetTrack);
        }
        m_responses->updateNextFolder(entryID, playlistID, playlistName, CFolderPath(0), parentID);
    } else {
        trace.error(sNotFolderForSetTrack);
    }
    stopQuery(&m_nextFolderQuery);
}
