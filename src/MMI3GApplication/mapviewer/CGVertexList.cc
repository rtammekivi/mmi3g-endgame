/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230  _Z10hbListCopyI8CGVertexEvPT_PKS1_i=0x08d10ad8 _ZdaPv=0x0807e79c _ZN7CHBListI8CGVertexE6insertEiiPKS0_=0x08d10f10 _ZN7CHBListI8CGVertexE6resizeEiRKS0_=0x08d10bf0 _ZN7CHBListI8CGVertexE7reserveEi=0x08d10b54 _ZN7CHBListI8CGVertexEC1Ei=0x08d109c4 _Znaj=0x0807e760 */
#include "CGBatchRenderer.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char s_09830668[] __asm__("s_09830668");

template <class T> void hbListCopy(T *target, const T *source, int count)
{
    if ((target == 0 || source == 0 || count < 0) != 0) {
        hbAssertFailed(51, s_09830668);
        return;
    }
    while (count-- > 0)
        target[count] = source[count];
}

template CHBList<CGVertex>::CHBList(int capacity);
template void CHBList<CGVertex>::reserve(int n);
template void CHBList<CGVertex>::resize(int n, const CGVertex &fill);
template void CHBList<CGVertex>::insert(int index, int n, const CGVertex *values);
