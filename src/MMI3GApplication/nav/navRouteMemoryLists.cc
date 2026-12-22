/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN25CGNavRouteMemoryContainerC1Ev=0x08158788 _ZN25CGNavRouteMemoryContainerC1ERKS_=0x08158928 _ZN25CGNavRouteMemoryContainerD1Ev=0x08153c24 _Z10hbListCopyI25CGNavRouteMemoryContainerEvPT_PKS1_i=0x08155220 _ZN7CHBListI25CGNavRouteMemoryContainerEC1ERKS1_=0x08159954 _ZN7CHBListI25CGNavRouteMemoryContainerE6removeEii=0x0815b6b4 _ZN7CHBListI25CGNavRouteMemoryContainerED1Ev=0x08153f00 _ZN7CHBListI25CGNavRouteMemoryContainerE7reserveEi=0x08155298 _ZN7CHBListI25CGNavRouteMemoryContainerE6insertEiiPKS0_=0x0815c6c4 */
#include "CGNavRouteMemory.h"
#include "CHBList.h"

template CHBList<CGNavRouteMemoryContainer>::~CHBList();
template void CHBList<CGNavRouteMemoryContainer>::reserve(int n);
template void CHBList<CGNavRouteMemoryContainer>::remove(int first, int last);
template void CHBList<CGNavRouteMemoryContainer>::insert(int index, int n, const CGNavRouteMemoryContainer *values);

int lowerBound(const CGNavRouteMemoryContainer *containers, int count, const CGNavRouteMemoryContainer &value, const CGNavRouteMemoryComparator &comparator) __asm__("FUN_0815c080");

int lowerBound(const CGNavRouteMemoryContainer *containers, int count, const CGNavRouteMemoryContainer &value, const CGNavRouteMemoryComparator &comparator)
{
    int first = 0;
    while (count > 0) {
        int next = count / 2;
        if (comparator.compare(containers[first + next], value) > 0) {
            next++;
            count -= next;
            first += next;
            next = count;
        }
        count = next;
    }
    return first;
}
