/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Z10hbListCopyI11TGReferenceI6CGTileEEvPT_PKS3_i=0x0926480c _Z10hbListCopyI18SGContainerElementEvPT_PKS1_i=0x08c87f28 _ZN7CHBListI11TGReferenceI6CGTileEEC1ERKS3_=0x09264cb0 _ZN7CHBListI11TGReferenceI6CGTileEE7squeezeEv=0x092648a4 _ZN7CHBListI11TGReferenceI6CGTileEE7reserveEi=0x09265060 _ZN7CHBListI11TGReferenceI6CGTileEE6resizeEiRKS2_=0x09265118 _ZN7CHBListI11TGReferenceI6CGTileEE6insertEiiPKS2_=0x09265748 _ZN7CHBListI11TGReferenceI6CGTileEE6removeEii=0x092661f0 _ZN7CHBListI18SGContainerElementE7squeezeEv=0x09264fd8 */
#include "CGCollector.h"
#include "CGHydraInterface.h"

extern const char s_CGLayer_cpp[] __asm__("s_099f9c4c");

template <> void hbListCopy(SGContainerElement *target, const SGContainerElement *source, int count);
template <> void hbListCopy(CGTilePointer *target, const CGTilePointer *source, int count)
{
    int isInvalid = target == 0 || source == 0 || count < 0;
    if (isInvalid) {
        hbAssertFailed(51, s_CGLayer_cpp);
        return;
    }
    while (count-- > 0)
        target[count] = source[count];
}

int indexOf(const CGTileList &tiles, const CGTilePointer &tile) __asm__("FUN_092647dc");
int indexOf(const CGTileList &tiles, const CGTilePointer &tile)
{
    int count = tiles.count();
    int index = -1;
    if (count > 0) {
        index = count;
        while (--index != -1 && !(tile == tiles.m_data[index]))
            ;
    }
    return index;
}

template CGTileList::CHBList(const CHBList &other);
template void CGTileList::squeeze();
template void CGTileList::reserve(int capacity);
template void CGTileList::resize(int count, const CGTilePointer &fill);
template void CGTileList::insert(int index, int count, const CGTilePointer *values);
template void CGTileList::remove(int first, int last);
template void CHBList<SGContainerElement>::squeeze();
