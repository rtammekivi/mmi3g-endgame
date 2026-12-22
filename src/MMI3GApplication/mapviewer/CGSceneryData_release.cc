/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN12CHBMutexPairD1Ev=0x080847ec _ZN13CGSceneryData12removeImagesEi=0x08d1a7f4 _ZN13CGSceneryData13discardImagesEv=0x08d179b4 _ZN13CGSceneryData14freeContainersEv=0x08d14ee8 _ZN17CGSceneryStyleMapI14CGSceneryStyleED1Ev=0x08d15180 _ZN19CGSceneryStyleRulesD1Ev=0x08052f5c _ZN20CGSceneryRemovedTileC1ERK13CGHydraTileIdi=0x08d1298c _ZN22CGSceneryImageListenerD2Ev=0x08d12cb0 _ZN24CGSceneryReleaseListenerD2Ev=0x08d12c90 _ZN7CHBListI11CHBMapEntryI13CGHydraTileId19CGSceneryTileImagesEE6removeEii=0x08d1a77c _ZN7CHBListI11CHBMapEntryI13CGHydraTileId19CGSceneryTileImagesEEixEi=0x08d14dcc _ZN7CHBListI16CGSceneryRequestED2Ev=0x08d12dc8 _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEED1Ev=0x08d12eec _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEE6resizeEiRKS2_=0x08d13f08 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEE7squeezeEv=0x08d141a0 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEED1Ev=0x08d12ff8 _ZN7CHBListIP23CGSceneryImageContainerE6removeEii=0x08d14e88 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK7CHBListIP23CGSceneryImageContainerEixEi=0x08d133b8 _ZTV13CGSceneryData=0x098309ec _ZN13CGSceneryDataD0Ev=0x08d15374 _ZN13CGSceneryDataD1Ev=0x08d155f8 _ZThn12_N13CGSceneryDataD1Ev=0x08d155ec _ZThn12_N13CGSceneryDataD0Ev=0x08d15368 _ZThn28_N13CGSceneryDataD1Ev=0x08d155e0 _ZThn28_N13CGSceneryDataD0Ev=0x08d1535c _ZN13CHBSortedListI11CHBMapEntryI13CGHydraTileId19CGSceneryTileImagesE17CHBCompareEntriesIS3_16CGCompareTileIdsEED2Ev=0x08d13348 _ZN13CHBSortedListIP23CGSceneryImageContainer21CGCompareContainerIdsED1Ev=0x08d12e84 _ZN17CGPointerListBaseD2Ev=0x0805f374 _ZN7CHBListIiED2Ev=0x0804d504 _ZNK7CHBListI11CHBMapEntryI13CGHydraTileId19CGSceneryTileImagesEEixEi=0x08d14420 _ZN13CHBSortedListI11CHBMapEntryIj7CHBListI17CGSceneryMapPointEE17CHBCompareEntriesIS4_14CHBCompareKeysIjEEED1Ev=0x08d15180 _ZN13CHBSortedListI11CHBMapEntryIjjE17CHBCompareEntriesIS1_14CHBCompareKeysIjEEED2Ev=0x08052f5c _ZN13CHBSortedListI11CHBMapEntryIj7CHBListI12CScreenPointEE17CHBCompareEntriesIS4_14CHBCompareKeysIjEEED2Ev=0x08d15180 */
#include "CGSceneryData.h"

extern const CHBTraceInfo d_freeContainers __asm__("d_09d0cd1c");
extern const CHBTraceInfo d_discardImages __asm__("d_09d0cd28");
extern const char s_freeingScenery[] __asm__("s_09830c84");
extern const char s_freeingImage[] __asm__("s_09830ca8");
extern const char s_notInArea[] __asm__("s_09830ed4");

CGSceneryData::~CGSceneryData()
{
    if (m_client) {
        for (int i = 0; i < m_containers.count(); i++) {
            m_client->releaseAccessor(m_containers[i]->exchangeAccessor(0));
            delete m_containers[i];
        }
        m_containers.clear();
        for (int i = 0; i < m_imageContainers.count(); i++)
            releaseImageContainer(m_imageContainers[i]);
        m_imageContainers.clear();
        m_client->removeListener(0xc0000000, (CGHydraListener *)this);
        m_client = 0;
    }
}

void CGSceneryData::freeContainers()
{
    CHBTrace trace(&d_freeContainers);
    if (!m_client) {
        hbAssertFailed(1809, s_CGSceneryData_cpp);
    } else {
        for (int i = 0; i < m_containers.count(); i++) {
            CGSceneryContainer *container = m_containers[i];
            if (!container) {
                hbAssertFailed(1815, s_CGSceneryData_cpp);
            } else if (container->references() == 0) {
                trace.info(s_freeingScenery, container->id().m_layer, container->id().m_tile);
                m_client->releaseAccessor(container->exchangeAccessor(0));
                delete container;
                m_containers.remove(i, i);
                i--;
            }
        }
        for (int i = 0; i < m_imageContainers.count(); i++) {
            CGSceneryImageContainer *container = m_imageContainers[i];
            if (!container) {
                hbAssertFailed(1831, s_CGSceneryData_cpp);
            } else if (container->references() == 0) {
                trace.info(s_freeingImage, container->id().m_layer, container->id().m_tile);
                m_client->releaseAccessor(container->exchangeAccessor(0));
                delete container;
                m_imageContainers.remove(i, i);
                i--;
            }
        }
    }
}

void CGSceneryData::discardImages()
{
    CHBTrace trace(&d_discardImages);
    for (int i = 0; i < m_imageIndex.count(); i++) {
        CGSceneryImageContainer *container = m_imageIndex.at(i);
        if (!container) {
            hbAssertFailed(1776, s_CGSceneryData_cpp);
        } else if (container->references() == 0) {
            trace.info(s_notInArea, container->id().m_layer, container->id().m_tile);
            CGSceneryRemovedTile removed(container->id(), 1);
            postRemovedTile(removed);
            delete container;
            m_imageIndex.remove(i, i);
        }
    }
}

void CGSceneryData::removeImages(int index)
{
    postRemovedTile(CGSceneryRemovedTile(m_images.at(index).key(), 0));
    imagesAt(index).removeAll();
    imagesAt(index).squeeze();
    m_images.remove(index, index);
}
