/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 */
#include "CPMMEPlayerFolderCtrl.h"

extern const CHBTraceInfo traceMaxTimestamp __asm__("d_09cf9e2c");
extern const char sMaxTimestamp[] __asm__("s_09611544");
extern const char sqlUpdateTimestamp[] __asm__("s_0961156c");

int CPMMEPlayerFolderCtrl::updateMaxTimestamp(const unsigned long long &timestamp)
{
    CHBTrace trace(&traceMaxTimestamp);
    int updated = 0;
    if (m_syncState.m_maxTimestamp < timestamp) {
        updated = 1;
        m_syncState.m_maxTimestamp = timestamp;
        if (m_filterQuery.m_timestampObserver) {
            m_filterQuery.m_timestampObserver->updateMaxTimestamp(m_syncState.m_maxTimestamp);
        }
        trace.info(sMaxTimestamp, m_syncState.m_maxTimestamp);
        CHBString sql(sqlUpdateTimestamp);
        CHBVariantListBuilder builder(2, 1);
        builder.append(CHBVariant64((long long)timestamp));
        builder.append(CHBVariant64((unsigned)(m_tempTables.m_kind == 1 ? 2 : 1)));
        CHBVariant64 arguments(builder.list());
        if (m_dmsFacade) {
            m_timestampUpdate = m_dmsFacade->execute(this, sql, 0, &arguments, 1);
        }
    }
    return updated;
}
