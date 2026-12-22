/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 */
#include "CPMMEMediaRecorderDMS.h"

extern const char sqlMediumEntries[] __asm__("s_09604c10");

void CPMMEMediaRecorderDMS::requestMediumEntries()
{
    if (m_dmsFacade) {
        CHBVariantListBuilder builder(2, 1);
        builder.append(CHBVariant64(m_presCtrl->mediumID()));
        builder.append(CHBVariant64(m_presCtrl->mediumID()));
        CHBVariant64 arguments(builder.list());
        m_mediumQuery = m_dmsFacade->selectQuery((CMediaDMSListener *)this, CHBString(sqlMediumEntries), 0, -1, 0, 0,
                                                 &arguments, -1);
    }
}
