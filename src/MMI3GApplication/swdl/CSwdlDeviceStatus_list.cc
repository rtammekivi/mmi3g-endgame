/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _Z10hbListCopyI17CSwdlModuleStatusEvPT_PKS1_i=0x086580b0 _ZN17CSwdlModuleStatusC1Ev=0x08657e50 _ZN7CHBListI17CSwdlModuleStatusEC1ERKS1_=0x08658150 _ZN9CHBStringC1ERKS_=0x08078b38 _Znaj=0x0807e760 */
#include "CASWDownloadCtrlDataContainer.h"

extern const char sCASWDLDeviceTableCpp[] __asm__("s_095b2f4c");
template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sCASWDLDeviceTableCpp);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy<CSwdlModuleStatus>(CSwdlModuleStatus *dst, const CSwdlModuleStatus *src, int n);
template CHBList<CSwdlModuleStatus>::CHBList(const CHBList<CSwdlModuleStatus> &other);
