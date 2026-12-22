/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 */
#include "CPMMEPlayerFolderCtrl.h"

extern const CHBTraceInfo traceFirstTracks __asm__("d_09cf9e98");
extern const char sqlFirstTrackContentFilter[] __asm__("s_09611a48");
extern const FolderQueryHandler firstTrackHandler __asm__("d_09611a1c");

void CPMMEPlayerFolderCtrl::requestFirstTracks()
{
    CHBTrace trace(&traceFirstTracks);
    CHBString sql(sqlFirstTrackContentFilter);
    if (m_syncState.contentFilters().find(1) != -1) {
        CHBVariantListBuilder builder(2, 1);
        builder.append(CHBVariant64(m_medium.m_0[2]));
        builder.append(CHBVariant64(1u));
        CHBVariant64 arguments(builder.list());
        m_modeCtrl.cancel(m_modeCtrl.m_firstAudioQuery);
        m_modeCtrl.m_firstAudioQuery = m_modeCtrl.select(firstTrackHandler, 2, -1, sql, 0, -1, 0, 0, &arguments, -1);
    }
    if (m_syncState.contentFilters().find(2) != -1) {
        CHBVariantListBuilder builder(2, 1);
        builder.append(CHBVariant64(m_medium.m_0[2]));
        builder.append(CHBVariant64(2u));
        CHBVariant64 arguments(builder.list());
        m_modeCtrl.cancel(m_modeCtrl.m_firstVideoQuery);
        m_modeCtrl.m_firstVideoQuery = m_modeCtrl.select(firstTrackHandler, 3, -1, sql, 0, -1, 0, 0, &arguments, -1);
    }
}
