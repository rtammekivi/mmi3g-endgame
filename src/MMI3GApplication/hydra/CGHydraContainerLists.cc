/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN7CHBListI17SGSingleContainerE6removeEii=0x08c8e2ac _ZN7CHBListI18SGContainerElementE6removeEii=0x08c8f248 _ZN7CHBListI7SGPointE6removeEii=0x08c8f1e4 _ZN7CHBListI18SGContainerElementE6insertEiiPKS0_=0x08c8f5d4 _Z10hbListCopyI18SGContainerElementEvPT_PKS1_i=0x08c87f28 _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGHydraInterface.h"

template <class T> inline void removeElements(CHBList<T> &list, int first, int last)
{
    if (!hbListCheckRemove(&list, first, last, 779))
        return;
    int i = last + 1;
    int j = first;
    while (i < list.m_count)
        list.m_data[j++] = list.m_data[i++];
    list.m_count += first - last - 1;
}

template <> void CHBList<SGSingleContainer>::remove(int first, int last)
{
    removeElements(*this, first, last);
}

template <> void CHBList<SGContainerElement>::remove(int first, int last)
{
    removeElements(*this, first, last);
}

template <> void CHBList<SGPoint>::remove(int first, int last)
{
    removeElements(*this, first, last);
}

template void CHBList<SGContainerElement>::insert(int index, int n, const SGContainerElement *values);
