/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN15CGrammarNodeRefC1EP12CGrammarWord=0x08e5b9fc _ZN15CGrammarNodeRefD1Ev=0x08e5ba18 _Z10hbListCopyI15CGrammarNodeRefEvPT_PKS1_i=0x08e5c768 _ZN7CHBListI15CGrammarNodeRefE6insertEiiPKS0_=0x08e5c7e8 */
#include "CGrammarConverter.h"

inline int isEitherNull(const void *first, const void *second)
{
    return first == 0 | second == 0;
}

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if (isEitherNull(dst, src) || n < 0) {
        hbAssertFailed(51, converterFile);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy(CGrammarNodeRef *dst, const CGrammarNodeRef *src, int n);
template void CHBList<CGrammarNodeRef>::insert(int index, int n, const CGrammarNodeRef *values);
