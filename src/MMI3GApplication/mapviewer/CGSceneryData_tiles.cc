/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CGSceneryData14collectTileIdsEP13CHBSortedListI13CGHydraTileId16CGCompareTileIdsES4_=0x08d15ef8 _ZN20CGSceneryRemovedTileC1ERK13CGHydraTileIdi=0x08d1298c _ZN7CHBListI13CGHydraTileIdE6removeEii=0x08d145a0 _ZN7CHBListI13CGHydraTileIdE6resizeEiRKS0_=0x08d143a4 _ZN7CHBListI13CGHydraTileIdE7reserveEi=0x08d1430c _ZN7CHBListI13CGHydraTileIdEixEi=0x08d13678 _ZN7CHBListI16CGSceneryRequestEixEi=0x08d1359c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK13CHBSortedListI13CGHydraTileId16CGCompareTileIdsE4findERKS0_=0x08d14500 _ZNK7CHBListI11CHBMapEntryI13CGHydraTileId19CGSceneryTileImagesEEixEi=0x08d14420 _ZNK7CHBListI13CGHydraTileIdEixEi=0x08d1360c _ZNK7CHBListIP23CGSceneryImageContainerEixEi=0x08d133b8 __movstrSI12_i4=0x0804d180 _ZN13CHBSortedListI13CGHydraTileId16CGCompareTileIdsE12insertSortedERKS0_=0x08d15e38 */
#include "CGSceneryData.h"

extern const CHBTraceInfo d_collectTileIds __asm__("d_09d0cc80");
extern const char s_sceneryTile[] __asm__("s_09830ccc");
extern const char s_imageTile[] __asm__("s_09830ce4");
extern const char s_discardingImage[] __asm__("s_09830cf8");

CGSceneryRemovedTile::CGSceneryRemovedTile(const CGHydraTileId &id, int isImage) : m_id(id), m_isImage(isImage)
{
}

void CGSceneryData::collectTileIds(CGHydraTileIdList *tiles, CGHydraTileIdList *images)
{
    CHBTrace trace(&d_collectTileIds);
    CGSceneryLock lock(&m_mutex);
    tiles->resize(0, CGHydraTileId());
    tiles->reserve(m_images.count());
    images->resize(0, CGHydraTileId());
    images->reserve(m_imageIndex.count());
    for (int i = 0; i < m_images.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_sceneryTile, m_images.at(i).key().m_layer, m_images.at(i).key().m_tile);
        tiles->insertSorted(m_images.at(i).key());
    }
    for (int i = 0; i < m_imageIndex.count(); i++) {
        CGSceneryImageContainer *container = m_imageIndex.at(i);
        if (container) {
            if (trace.isEnabled(64))
                trace.debug(s_imageTile, container->id().m_layer, container->id().m_tile);
            images->insertSorted(container->id());
        }
    }
    if (m_isDiscarding) {
        for (int i = 0; i < m_requests.count(); i++) {
            if (m_requests[i].m_type == 1) {
                int index = images->find(m_requests[i].m_id);
                if (index >= 0) {
                    trace.warning(s_discardingImage, images->at(index).m_layer, images->at(index).m_tile);
                    images->remove(index, index);
                }
            }
        }
    }
    m_isDiscarding = 0;
}
