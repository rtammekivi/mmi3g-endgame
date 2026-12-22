/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEED1Ev=0x08d12eec _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEED1Ev=0x08d12ff8 _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEE6removeEii=0x08d136e8 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEE6removeEii=0x08d137cc _Z10hbListCopyI25CGSceneryContainerPointerI18CGSceneryContainerEEvPT_PKS3_i=0x08d138b0 _Z10hbListCopyI25CGSceneryContainerPointerI23CGSceneryImageContainerEEvPT_PKS3_i=0x08d13d28 _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEE7reserveEi=0x08d13994 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEE7reserveEi=0x08d13e0c _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEE6resizeEiRKS2_=0x08d13a90 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEE6resizeEiRKS2_=0x08d13f08 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEE7squeezeEv=0x08d141a0 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEEC1ERKS3_=0x08d14cd0 _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEE6insertEiiPKS2_=0x08d15b00 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEE6insertEiiPKS2_=0x08d1585c */
#include "CGSceneryContainerPointer.h"

template <class T> void hbListCopy(T *to, const T *from, int count)
{
    int isInvalid = to == 0 || from == 0 || count < 0;
    if (isInvalid) {
        hbAssertFailed(51, s_CGSceneryData_cpp);
        return;
    }
    while (count-- > 0)
        to[count] = from[count];
}

typedef CGSceneryContainerPointer<CGSceneryContainer> CGSceneryContainerRef;
typedef CGSceneryContainerPointer<CGSceneryImageContainer> CGSceneryImageContainerRef;

template CHBList<CGSceneryContainerRef>::~CHBList();
template void CHBList<CGSceneryContainerRef>::remove(int first, int last);
template void hbListCopy(CGSceneryContainerRef *to, const CGSceneryContainerRef *from, int count);
template void CHBList<CGSceneryContainerRef>::reserve(int capacity);
template void CHBList<CGSceneryContainerRef>::resize(int count, const CGSceneryContainerRef &value);
template CHBList<CGSceneryImageContainerRef>::~CHBList();
template void CHBList<CGSceneryImageContainerRef>::remove(int first, int last);
template void hbListCopy(CGSceneryImageContainerRef *to, const CGSceneryImageContainerRef *from, int count);
template void CHBList<CGSceneryImageContainerRef>::reserve(int capacity);
template void CHBList<CGSceneryImageContainerRef>::resize(int count, const CGSceneryImageContainerRef &value);
template void CHBList<CGSceneryImageContainerRef>::squeeze();
template CHBList<CGSceneryImageContainerRef>::CHBList(const CHBList &other);
template void CHBList<CGSceneryContainerRef>::insert(int index, int count, const CGSceneryContainerRef *values);
template void CHBList<CGSceneryImageContainerRef>::insert(int index, int count, const CGSceneryImageContainerRef *values);
