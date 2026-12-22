/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI13SGRouteChangeED1Ev=0x08c98fe0 _Z10hbListCopyI13SGRouteChangeEvPT_PKS1_i=0x08c9955c _ZN7CHBListI13SGRouteChangeE7reserveEi=0x08c995c8 _ZN7CHBListI13SGRouteChangeE6resizeEiRKS0_=0x08c99674 _ZN7CHBListI13SGRouteChangeE6removeEii=0x08c99700 _ZN7CHBListI13SGRouteChangeE6insertEiiPKS0_=0x08c9b4e4 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGGdbMostRouteProvider.h"

extern const char sourceFile[] __asm__("s_09810988");

template <class T> void hbListCopy(T *to, const T *from, int n)
{
    if ((to == 0 || from == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile);
        return;
    }
    while (n-- > 0)
        to[n] = from[n];
}

template <> void CHBList<SGRouteChange>::remove(int first, int last)
{
    if (!hbListCheckRemove(this, first, last, 779))
        return;
    int i = last + 1;
    int j = first;
    while (i < m_count)
        m_data[j++] = m_data[i++];
    m_count += first - last - 1;
}

template CHBList<SGRouteChange>::~CHBList();
template void hbListCopy(SGRouteChange *to, const SGRouteChange *from, int n);
template void CHBList<SGRouteChange>::reserve(int n);
template void CHBList<SGRouteChange>::resize(int n, const SGRouteChange &fill);
template void CHBList<SGRouteChange>::insert(int index, int n, const SGRouteChange *values);
