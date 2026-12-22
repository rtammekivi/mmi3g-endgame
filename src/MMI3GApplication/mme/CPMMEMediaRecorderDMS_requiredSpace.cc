/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 */
#include "CPMMEMediaRecorderDMS.h"

extern const CHBTraceInfo traceRequiredSpace __asm__("d_09cf96a8");
extern const char sViewSize[] __asm__("s_09603fb8");
extern const char sRequiredSpace[] __asm__("s_09603fdc");
extern const char sEmptyResult[] __asm__("s_09604018");

void CPMMEMediaRecorderDMS::onRequiredSpace()
{
    CHBTrace trace(&traceRequiredSpace);
    int size = m_spaceQuery->rowCount();
    trace.info(sViewSize, size);
    if (size) {
        CMediaRow row;
        m_spaceQuery->row(0, row);
        long long bytes = row.get(0).toInt64();
        long long tracks = row.get(1).toInt64();
        long long waste = tracks * 512;
        long long total = bytes + waste;
        trace.info(sRequiredSpace, bytes, waste, total, tracks);
        m_presCtrl->requestCapacity(total, tracks);
    } else {
        trace.warning(sEmptyResult);
    }
    m_spaceQuery->release();
    m_spaceQuery = 0;
}
