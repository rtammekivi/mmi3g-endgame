/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64D1Ev=0x08305d40 */
#include "CPMMEPlayerFolderCtrl.h"

extern const CHBTraceInfo traceDropTemp __asm__("d_09cfa024");
extern const char sqlDropTemp[] __asm__("s_096107e4");
extern const char sDropTempNoFacade[] __asm__("s_096104e4");

void CPMMEPlayerFolderCtrl::dropTemp()
{
    CHBTrace trace(&traceDropTemp);
    if (m_dmsFacade) {
        CHBVariant64 table;
        CHBString sql(sqlDropTemp);
        table.set(m_tempTables.folderTempTable(), 0);
        m_dmsFacade->execute(this, sql, 0, &table, 1);
        table.set(m_tempTables.trackTempTable(), 0);
        m_dmsFacade->execute(this, sql, 0, &table, 1);
        m_createTrackTemp = 0;
        m_trackTempStamp = 0;
    } else {
        trace.error(sDropTempNoFacade);
    }
}
