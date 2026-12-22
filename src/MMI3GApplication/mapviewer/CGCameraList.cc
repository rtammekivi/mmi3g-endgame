/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230  _Z10hbListCopyI13CGCameraEntryEvPT_PKS1_i=0x08d1242c _ZdaPv=0x0807e79c _ZN18CGCameraParametersC1Ev=0x08d314ec _ZN7CHBListI13CGCameraEntryE6insertEiiPKS0_=0x08d124c4 _ZN7CHBListI13CGCameraEntryE6removeEii=0x08d12714 _Znaj=0x0807e760 */
#include "CGCameraConfiguration.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char s_098309a0[] __asm__("s_098309a0");

template <class T> void hbListCopy(T *target, const T *source, int count)
{
    if ((target == 0 || source == 0 || count < 0) != 0) {
        hbAssertFailed(51, s_098309a0);
        return;
    }
    while (count-- > 0)
        target[count] = source[count];
}

template void CHBList<CGCameraEntry>::insert(int index, int n, const CGCameraEntry *values);
template void CHBList<CGCameraEntry>::remove(int first, int last);
