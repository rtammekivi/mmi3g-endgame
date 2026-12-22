/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN16CASWDLSvmHistoryC1Ev=0x086c5ddc */
#include "CASWDownloadCtrlDataContainer.h"


void CASWDownloadCtrlDataContainer::saveSvmVersion(const CSwdlString &version)
{
    if (!m_svmHistory)
        m_svmHistory = new CASWDLSvmHistory;
    m_svmHistory->add(version);
    m_svmHistory->save();
}

int CASWDownloadCtrlDataContainer::isEqualIgnoringCase(const char *a, const char *b, unsigned size)
{
    if ((!a || !b) != 0)
        return 0;
    for (unsigned i = 0; i < size; i++) {
        char c = a[i];
        if (c >= 'A' && c <= 'Z') {
            if (c + 32 != b[i])
                return 0;
        } else if (c != b[i]) {
            return 0;
        }
    }
    return 1;
}
