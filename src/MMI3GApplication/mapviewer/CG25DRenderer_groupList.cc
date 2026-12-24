/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Z10hbListCopyI18SG25DInstanceGroupEvPT_PKS1_i=0x0931143c _ZN7CHBListI18SG25DInstanceGroupE7reserveEi=0x093114c4 _ZN7CHBListI18SG25DInstanceGroupE6resizeEiRKS0_=0x0931157c _ZN7CHBListI18SG25DInstanceGroupE6insertEiiPKS0_=0x0931169c _ZN7CHBListI18SG25DInstanceGroupE6removeEii=0x0930fb04 */
#include "CG25DRenderer.h"

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, fileCG25DRenderer);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy<SG25DInstanceGroup>(SG25DInstanceGroup *dst, const SG25DInstanceGroup *src, int n);
template void CHBList<SG25DInstanceGroup>::reserve(int n);
template void CHBList<SG25DInstanceGroup>::insert(int index, int n, const SG25DInstanceGroup *values);
template void CHBList<SG25DInstanceGroup>::remove(int first, int last);

template <> void CHBList<SG25DInstanceGroup>::resize(int n, const SG25DInstanceGroup &fill)
{
    if (!hbListCheckResize(this, n, 816))
        return;
    if (m_count < n) {
        if (m_capacity < n)
            reserve(hbListGrow(this, n));
        for (int i = m_count; i < n; i++)
            m_data[i] = fill;
    }
    m_count = n;
}
