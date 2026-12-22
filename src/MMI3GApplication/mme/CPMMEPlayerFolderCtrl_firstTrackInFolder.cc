/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64D1Ev=0x08305d40 */
#include "CPMMEPlayerFolderCtrl.h"

extern const CHBTraceInfo traceFirstTrackInFolder __asm__("d_09cf9f94");
extern const char sFirstTrackInFolder[] __asm__("s_09610238");
extern const char sNoTracksInFirstFolder[] __asm__("s_09610268");
extern const char sNotFirstTrackInFolder[] __asm__("s_09610290");

void CPMMEPlayerFolderCtrl::vcGetFirstTrackInFolder(CMediaResultSet *result)
{
    CHBTrace trace(&traceFirstTrackInFolder);
    if ((result == m_firstTrackInFolderQuery) & (result != 0)) {
        if (result->rowCount() != 0) {
            CMediaRow row;
            CHBVariant64 value;
            result->row(0, row);
            value = row.get(0);
            long long trackID = value.toInt64();
            trace.info(sFirstTrackInFolder, trackID);
            m_responses->updateFirstTrack(trackID, 0);
            stopQuery(&m_firstTrackInFolderQuery);
        } else {
            trace.error(sNoTracksInFirstFolder);
        }
    } else {
        trace.error(sNotFirstTrackInFolder);
    }
}
