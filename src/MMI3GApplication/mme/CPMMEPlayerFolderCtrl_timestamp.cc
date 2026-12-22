/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN12CHBVariant64D1Ev=0x08305d40 */
#include "CPMMEPlayerFolderCtrl.h"

extern const CHBTraceInfo traceTimestamp __asm__("d_09cf9dd8");
extern const char sTimestampGreater[] __asm__("s_09610320");
extern const char sNoTimestamp[] __asm__("s_09610374");

void CPMMEPlayerFolderCtrl::onTimestamp(int id, CMediaResultSet *result)
{
    CHBTrace trace(&traceTimestamp);
    if (result->rowCount() != 0) {
        CMediaRow row;
        unsigned long long known = m_syncState.m_globalTimestamp < m_syncState.m_maxTimestamp ? m_syncState.m_maxTimestamp : m_syncState.m_globalTimestamp;
        result->row(0, row);
        unsigned long long stamp = row.get(0).toInt64();
        if (!(known >= stamp)) {
            trace.warning(sTimestampGreater);
        }
        m_syncState.m_globalTimestamp = stamp < m_syncState.m_globalTimestamp ? m_syncState.m_globalTimestamp : stamp;
    } else {
        trace.error(sNoTimestamp);
    }
}
