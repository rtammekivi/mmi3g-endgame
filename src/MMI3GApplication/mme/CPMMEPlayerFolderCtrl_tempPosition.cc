/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1ERK9CHBStringi=0x08328e10 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 */
#include "CPMMEPlayerFolderCtrl.h"

extern const CHBTraceInfo traceTrackPosition __asm__("d_09cfa09c");
extern const CHBTraceInfo traceFolderPosition __asm__("d_09cfa0a8");
extern const char sPositionID[] __asm__("s_0960ffac");
extern const char sqlPosFromTrackTemp[] __asm__("s_096117d8");
extern const char sqlPosFromFolderTemp[] __asm__("s_096117f8");
extern const char sPositionNoFacade[] __asm__("s_096104e4");

void CPMMEPlayerFolderCtrl::requestTrackPosition(const long long &trackID)
{
    CHBTrace trace(&traceTrackPosition);
    if (m_trackPositionQuery == 0) {
        CHBString id;
        CHBVariantListBuilder builder(2, 1);
        builder.append(CHBVariant64(m_tempTables.trackTempTable(), 0));
        id.format(sPositionID, trackID);
        builder.append(CHBVariant64(id, 0));
        CHBVariant64 arguments(builder.list());
        CHBString sql(sqlPosFromTrackTemp);
        if (m_dmsFacade) {
            m_trackPositionQuery = m_dmsFacade->selectQuery(this, sql, 0, -1, 0, 0, &arguments, -1);
        } else {
            trace.error(sPositionNoFacade);
        }
    }
}

void CPMMEPlayerFolderCtrl::requestFolderPosition(const long long &folderID)
{
    CHBTrace trace(&traceFolderPosition);
    if (m_folderPositionQuery == 0) {
        CHBString id;
        CHBVariantListBuilder builder(2, 1);
        builder.append(CHBVariant64(m_tempTables.folderTempTable(), 0));
        id.format(sPositionID, folderID);
        builder.append(CHBVariant64(id, 0));
        CHBVariant64 arguments(builder.list());
        CHBString sql(sqlPosFromFolderTemp);
        if (m_dmsFacade) {
            m_folderPositionQuery = m_dmsFacade->selectQuery(this, sql, 0, -1, 0, 0, &arguments, -1);
        } else {
            trace.error(sPositionNoFacade);
        }
    }
}
