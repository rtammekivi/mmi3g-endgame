/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZN21CGSceneryLoadedImagesC1Ev=0x09367b48 _ZN21CGSceneryQueuedImagesD1Ev=0x09367eb4 _ZN21CGSceneryQueuedImagesaSERKS_=0x0936875c _ZN7CHBListI21CGSceneryTextureImageEC1Ei=0x09367dc0 _Z10hbListCopyI21CGSceneryTextureImageEvPT_PKS1_i=0x09368384 _ZN7CHBListI21CGSceneryTextureImageEC1ERKS1_=0x09368400 _ZN7CHBListI21CGSceneryTextureImageE6insertEiiPKS0_=0x09368d90 _ZN7CHBListI13CGHydraTileIdEC1Ei=0x09367fa0 _ZN11CHBMapEntryI17CGSceneryImageKeyjEC1Ev=0x093681a0 _Z16hbListLowerBoundI11CHBMapEntryI17CGSceneryImageKeyjE17CHBCompareEntriesIS2_18CGCompareImageKeysEEiPKT_iRS7_T0_=0x093682bc _ZNK13CHBSortedListI11CHBMapEntryI17CGSceneryImageKeyjE17CHBCompareEntriesIS2_18CGCompareImageKeysEE4findERKS2_=0x093691e0 _ZN13CHBSortedListI11CHBMapEntryI17CGSceneryImageKeyjE17CHBCompareEntriesIS2_18CGCompareImageKeysEE12insertSortedERKS2_=0x09369a98 _ZN7CHBListI11CHBMapEntryI17CGSceneryImageKeyjEE6insertEiiPKS2_=0x0936992c _ZN7CHBListI11CHBMapEntryI17CGSceneryImageKeyjEEixEi=0x09368168 _ZN7CHBListI21CGSceneryTextureImageEC1Ev=0x09367af8 _ZN7CHBListI21CGSceneryTextureImageED1Ev=0x09367b20 _ZN7CHBListI21CGSceneryTextureImageEaSERKS1_=0x093684a8 _ZNK7CHBListI11CHBMapEntryI17CGSceneryImageKeyjEEixEi=0x09368088 _ZdaPv=0x0807e79c */
#define CGSCENERYCONTAINER_FILE imageManagerFile
extern const char imageManagerFile[] __asm__("s_09a17fc0");
#include "CGSceneryImageManager.h"

template <class T> void hbListCopy(T *to, const T *from, int count)
{
    int isInvalid = to == 0 || from == 0 || count < 0;
    if (isInvalid) {
        hbAssertFailed(51, imageManagerFile);
        return;
    }
    while (count-- > 0)
        to[count] = from[count];
}

template <> CGSceneryTextureImageList &CGSceneryTextureImageList::operator=(const CHBList &other);
template <> CGSceneryImageTexture &CHBList<CGSceneryImageTexture>::operator[](int index);
template <> void CHBList<CGSceneryImageTexture>::insert(int index, int count, const CGSceneryImageTexture *values);
template <> int hbListLowerBound(const CGSceneryImageTexture *values, int count, const CGSceneryImageTexture &value,
                              CHBCompareEntries<CGSceneryImageTexture, CGCompareImageKeys> compare);

CGSceneryLoadedImages::CGSceneryLoadedImages()
{
}

CGSceneryQueuedImages::~CGSceneryQueuedImages()
{
}

CGSceneryQueuedImages &CGSceneryQueuedImages::operator=(const CGSceneryQueuedImages &other)
{
    if (this != &other) {
        m_container = other.m_container;
        m_images = other.m_images;
    }
    return *this;
}

template <> CGSceneryImageTexture::CHBMapEntry() : m_value(0)
{
}

template CGSceneryTextureImageList::CHBList(int capacity);
template void hbListCopy(CGSceneryTextureImage *to, const CGSceneryTextureImage *from, int count);
template void CGSceneryTextureImageList::insert(int index, int count, const CGSceneryTextureImage *values);
template CHBList<CGHydraTileId>::CHBList(int capacity);
template int CGSceneryImageTextureMap::find(const CGSceneryImageTexture &value) const;
template int CGSceneryImageTextureMap::insertSorted(const CGSceneryImageTexture &value);
