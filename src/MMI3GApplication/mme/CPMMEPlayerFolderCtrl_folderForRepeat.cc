/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN18CPlaylistEntryListC1Ei=0x08777400 _ZN18CPlaylistEntryListD1Ev=0x08776d68 */
#include "CPMMEPlayerFolderCtrl.h"

extern const CHBTraceInfo traceFolderForRepeat __asm__("d_09cf9fe8");
extern const char sSelectFolderForRepeat[] __asm__("s_096109dc");
extern const char sRepeatEmpty[] __asm__("s_0960fe54");
extern const char sNoFolderForRepeat[] __asm__("s_09610948");
extern const char sNotFolderForRepeat[] __asm__("s_09610a00");

void CPMMEPlayerFolderCtrl::vcFolderForRepeat(CMediaResultSet *result)
{
    CHBTrace trace(&traceFolderForRepeat);
    if ((result == m_folderQuery) & (result != 0)) {
        trace.info(sSelectFolderForRepeat);
        int count = m_folderQuery->rowCount();
        unsigned long long playlistID = 0;
        long long entryID = 0;
        CHBString playlistName(sRepeatEmpty);
        long long parentID = 0;
        if (count != 0) {
            CMediaRow row;
            CHBVariant64 value;
            m_folderQuery->row(0, row);
            value = row.get(0);
            playlistID = value.toUInt64();
            value = row.get(1);
            entryID = value.toUInt64();
            value = row.get(2);
            playlistName = value.toString();
            value = row.get(3);
            parentID = value.toUInt64();
        } else {
            trace.warning(sNoFolderForRepeat);
        }
        m_responses->updateFolder(entryID, playlistID, playlistName, CFolderPath(0), parentID);
    } else {
        trace.error(sNotFolderForRepeat);
    }
    stopQuery(&m_folderQuery);
}
