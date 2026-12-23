/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Z10hbListCopyI11CShortPointEvPT_PKS1_i=0x0926ac90 _ZN7CHBListI11CShortPointE7reserveEi=0x0926acec _ZN7CHBListI11CShortPointE6resizeEiRKS0_=0x0926ad94 _ZN7CHBListI11CShortPointE6insertEiiPKS0_=0x0926ae0c */
#include "CHBList.h"
#include "CShortPoint.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_CGMapStyleStreet_cpp[] __asm__("s_099fae30");

template <> void hbListCopy(CShortPoint *target, const CShortPoint *source, int count)
{
    int isInvalid = target == 0 || source == 0 || count < 0;
    if (isInvalid) {
        hbAssertFailed(51, s_CGMapStyleStreet_cpp);
        return;
    }
    while (count-- > 0)
        target[count] = source[count];
}

template void CHBList<CShortPoint>::reserve(int capacity);
template void CHBList<CShortPoint>::resize(int count, const CShortPoint &fill);
template void CHBList<CShortPoint>::insert(int index, int count, const CShortPoint *values);
