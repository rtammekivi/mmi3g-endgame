/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI11TGReferenceI11IGTileLayerEED1Ev=0x0925b2b0 _ZN7CHBListI11TGReferenceI11IGTileLayerEEC1Ei=0x0925bbdc _ZN7CHBListI11TGReferenceI11IGTileLayerEE7squeezeEv=0x0925bd9c _ZN7CHBListI11TGReferenceI11IGTileLayerEE6removeEii=0x0925c974 _ZN7CHBListI11TGReferenceI11IGTileLayerEE6insertEiiPKS2_=0x0925cb5c _ZN7CHBListI11TGReferenceI11IGTileLayerEE7reserveEi=0x0925d5b8 _ZN7CHBListI11TGReferenceI11IGTileLayerEE6resizeEiRKS2_=0x0925d670 _ZN7CHBListI11TGReferenceI6CGTileEED1Ev=0x0925d724 _ZN7CHBListI12CScreenPointE7reserveEi=0x0925c7b0 _ZN7CHBListI12CScreenPointE6resizeEiRKS0_=0x0925c85c _Z10hbListCopyI12CScreenPointEvPT_PKS1_i=0x08d148c4 */
#include "CGCollector.h"

static inline int isInvalidCopy(const void *target, const void *source, int count)
{
    return target == 0 || source == 0 || count < 0;
}

template <> void hbListCopy(CScreenPoint *target, const CScreenPoint *source, int count);
template <> void hbListCopy(CGTileLayerPointer *target, const CGTileLayerPointer *source, int count) __asm__("FUN_0925bd04");
template <> void hbListCopy(CGTileLayerPointer *target, const CGTileLayerPointer *source, int count)
{
    if (isInvalidCopy(target, source, count)) {
        hbAssertFailed(51, s_CGCollector_cpp);
        return;
    }
    while (count-- > 0)
        target[count] = source[count];
}

int indexOf(const CGTileLayerList &layers, const CGTileLayerPointer &layer) __asm__("FUN_0925bcd4");
int indexOf(const CGTileLayerList &layers, const CGTileLayerPointer &layer)
{
    int count = layers.count();
    int index = -1;
    if (count > 0) {
        index = count;
        while (--index != -1 && !(layer == layers.m_data[index]))
            ;
    }
    return index;
}

template CGTileLayerList::~CHBList();
template CGTileLayerList::CHBList(int capacity);
template void CGTileLayerList::squeeze();
template void CGTileLayerList::remove(int first, int last);
template void CGTileLayerList::insert(int index, int count, const CGTileLayerPointer *values);
template void CGTileLayerList::reserve(int capacity);
template void CGTileLayerList::resize(int count, const CGTileLayerPointer &fill);
template CGTileList::~CHBList();
template void CHBList<CScreenPoint>::reserve(int capacity);
template void CHBList<CScreenPoint>::resize(int count, const CScreenPoint &fill);
