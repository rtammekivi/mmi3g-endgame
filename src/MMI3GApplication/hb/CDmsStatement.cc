/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN10CDmsSelectC1Ev=0x0831846c _ZN10CDmsSelectC1ERKS_=0x083184b4 _ZN10CDmsSelectD1Ev=0x08318428 _ZN10CDmsUpdateC1Ev=0x08332cf4 _ZN10CDmsUpdateC1ERKS_=0x08332da0 _ZN10CDmsUpdateD1Ev=0x08332d6c _ZN7CHBListI10CDmsSelectEC1ERKS1_=0x08309d88 _ZN7CHBListI10CDmsSelectED1Ev=0x083078fc _ZN7CHBListI10CDmsUpdateEC1ERKS1_=0x0830a830 _ZN7CHBListI10CDmsUpdateED1Ev=0x083079ac _Z10hbListCopyI10CDmsSelectEvPT_PKS1_i=0x08309d0c _Z10hbListCopyI10CDmsUpdateEvPT_PKS1_i=0x0830a7b4 _ZN7CHBListI10CDmsSelectEixEi=0x0830a77c */
#include "CHBDmsStatementInfo.h"
#include "CHBList.h"

extern const char sourceFileSqlService[] __asm__("s_09486cc4");

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileSqlService);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy<CDmsSelect>(CDmsSelect *dst, const CDmsSelect *src, int n);
template void hbListCopy<CDmsUpdate>(CDmsUpdate *dst, const CDmsUpdate *src, int n);
template CDmsSelect &CHBList<CDmsSelect>::operator[](int i);
template CHBList<CDmsSelect>::CHBList(const CHBList<CDmsSelect> &other);
template CHBList<CDmsSelect>::~CHBList();
template CHBList<CDmsUpdate>::CHBList(const CHBList<CDmsUpdate> &other);
template CHBList<CDmsUpdate>::~CHBList();
