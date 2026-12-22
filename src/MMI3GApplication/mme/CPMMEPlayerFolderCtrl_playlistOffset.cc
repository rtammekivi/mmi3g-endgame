/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 */
#include "CPMMEPlayerFolderCtrl.h"

extern const CHBTraceInfo tracePlaylistOffset __asm__("d_09cf9e08");
extern const char sqlPlaylistOffset[] __asm__("s_09611a68");
extern const FolderQueryHandler playlistOffsetHandler __asm__("d_09611a88");

void CPMMEPlayerFolderCtrl::requestPlaylistOffset(const long long &playlistID, const long long &trackID)
{
    CHBTrace trace(&tracePlaylistOffset);
    CHBString sql(sqlPlaylistOffset);
    CHBVariantListBuilder builder(6, 1);
    builder.append(CHBVariant64(playlistID));
    builder.append(CHBVariant64(m_medium.m_0[2]));
    builder.append(CHBVariant64(playlistID));
    builder.append(CHBVariant64(trackID));
    builder.append(CHBVariant64(playlistID));
    builder.append(CHBVariant64(trackID));
    CHBVariant64 arguments(builder.list());
    m_modeCtrl.cancel(m_modeCtrl.m_offsetQuery);
    m_modeCtrl.m_offsetQuery = m_modeCtrl.select(playlistOffsetHandler, 7, -1, sql, 0, -1, 0, 0, &arguments, -1);
}
