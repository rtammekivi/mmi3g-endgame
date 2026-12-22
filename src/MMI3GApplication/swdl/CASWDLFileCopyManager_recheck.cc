/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN7CHBListI9CHBStringEixEi=0x080643b4 _ZN7CHBListIS_I17CASWDLCheckResultEEixEi=0x08643804 _ZN7CHBListIS_I9CHBStringEEixEi=0x0858b3f0 */
#include "CASWDLFileCopyManager.h"

extern const char sSourceFile[] __asm__("s_095b09e4");

void CASWDLFileCopyManager::recheck()
{
    if (!m_infos)
        hbAssertFailed(1193, sSourceFile);
    m_selected.clear();
    for (int i = 0; i < m_infos->count(); i++)
        updateCheckMode((*m_infos)[i]);
    if (m_cachedDevices.count() != m_cachedVersions.count())
        hbAssertFailed(1202, sSourceFile);
    if (m_cachedDevices.count() != m_cachedResults.count())
        hbAssertFailed(1203, sSourceFile);
    for (int i = 0; i < m_cachedDevices.count(); i++) {
        const CHBString &device = m_cachedDevices[i];
        const CHBList<CHBString> &versions = m_cachedVersions[i];
        const CHBList<CASWDLCheckResult> &results = m_cachedResults[i];
        setCheckResult(device, versions, results, 0);
    }
}
