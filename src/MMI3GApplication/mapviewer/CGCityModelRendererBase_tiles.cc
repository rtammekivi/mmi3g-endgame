/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEEixEi=0x08d13534 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEEixEi=0x08d13568 _ZNK7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEEixEi=0x09363040 _ZNK7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEEixEi=0x08d14708 _ZNK13CHBSortedListI13CGHydraTileId16CGCompareTileIdsE4findERKS0_=0x08d14500 _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEE6removeEii=0x08d136e8 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEE6removeEii=0x08d137cc _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEE6resizeEiRKS2_=0x08d13a90 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEE6resizeEiRKS2_=0x08d13f08 _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEE6insertEiiPKS2_=0x08d15b00 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEE6insertEiiPKS2_=0x08d1585c */
extern const char cityModelRendererFile[] __asm__("s_09a178e8");
#define CGSCENERYCONTAINER_FILE cityModelRendererFile
#include "CGGMemTracker.h"
#include "CGCityModelRendererBase.h"

extern CGGMemTracker memTracker __asm__("d_09d0b444");
extern const CHBString cityModelRendererName __asm__("d_09d8c34c");
extern const CHBTraceInfo traceProcessTiles __asm__("d_09d8c350");
extern const CHBTraceInfo traceSetTiles __asm__("d_09d8c3c8");
extern const char textCreated[] __asm__("s_09a17904");
extern const char textDeleting[] __asm__("s_09a17938");

template <> CGSceneryTilePointer &CHBList<CGSceneryTilePointer>::operator[](int index);
template <> const CGSceneryTilePointer &CHBList<CGSceneryTilePointer>::operator[](int index) const;
template <> void CHBList<CGSceneryTilePointer>::remove(int first, int last);
template <> void CHBList<CGSceneryTilePointer>::resize(int count, const CGSceneryTilePointer &value);
template <> void CHBList<CGSceneryTilePointer>::insert(int index, int count, const CGSceneryTilePointer *values);
template <> CGSceneryImagePointer &CHBList<CGSceneryImagePointer>::operator[](int index);
template <> const CGSceneryImagePointer &CHBList<CGSceneryImagePointer>::operator[](int index) const;
template <> void CHBList<CGSceneryImagePointer>::remove(int first, int last);
template <> void CHBList<CGSceneryImagePointer>::resize(int count, const CGSceneryImagePointer &value);
template <> void CHBList<CGSceneryImagePointer>::insert(int index, int count, const CGSceneryImagePointer *values);
template <> int CGHydraTileIdList::find(const CGHydraTileId &id) const;

class CGGMemConsumer {
public:
    CGGMemConsumer(const CHBString &consumer) { memTracker.pushConsumer(consumer); }
    ~CGGMemConsumer() { memTracker.popConsumer(); }
};

static inline void appendImage(CHBList<CGSceneryImagePointer> &list, const CGSceneryImagePointer &image)
{
    list.insert(list.count(), 1, &image);
}

int CGCityModelRendererBase::processTiles()
{
    int isProcessed = 0;
    CHBTrace trace(&traceProcessTiles);
    m_semaphore.wait(-1);
    while (isReady() && m_containers.count()) {
        isProcessed = 1;
        CGSceneryTilePointer container = m_containers[0];
        m_containers.remove(0, 0);
        m_containers.resize(m_containers.count() + 1, CGSceneryTilePointer());
        m_containers.resize(m_containers.count() - 1, CGSceneryTilePointer());
        m_semaphore.signal();
        newTile(container);
        trace.info(textCreated, container.m_container->id().m_tile, container.m_container->id().m_layer);
        m_semaphore.wait(-1);
    }
    m_semaphore.signal();
    while (m_textures.processImages())
        isProcessed = 1;
    return isProcessed;
}

void CGCityModelRendererBase::setTiles(const CHBList<CGSceneryTilePointer> &tiles,
                                       const CHBList<CGSceneryImagePointer> &images, const CGHydraTileIdList &tileIds,
                                       const CGHydraTileIdList &imageIds)
{
    CHBTrace trace(&traceSetTiles);
    CGGMemConsumer consumer(cityModelRendererName);
    {
        CGCityModelLock lock(&m_semaphore);
        for (int i = m_containers.count() - 1; i >= 0; i--) {
            if (tileIds.find(m_containers[i].m_container->id()) < 0) {
                m_containers.remove(i, i);
                m_containers.resize(m_containers.count() + 1, CGSceneryTilePointer());
                m_containers.resize(m_containers.count() - 1, CGSceneryTilePointer());
            }
        }
        for (int i = 0; i < tileCount(); i++) {
            if (tileIds.find(tileId(i)) < 0) {
                trace.info(textDeleting, tileId(i).m_tile, tileId(i).m_layer);
                removeTile(i);
                i--;
            }
        }
    }
    if (tiles.count()) {
        CGCityModelLock lock(&m_semaphore);
        m_containers.insert(m_containers.count(), tiles.count(), &tiles[0]);
    }
    if (m_textures.releaseUnused(imageIds))
        m_isTextureSpaceLeft = 1;
    {
        CGCityModelLock lock(&m_semaphore);
        for (int i = m_imageContainers.count() - 1; i >= 0; i--) {
            if (imageIds.find(m_imageContainers[i].m_container->id()) < 0) {
                m_imageContainers.remove(i, i);
                m_imageContainers.resize(m_imageContainers.count() + 1, CGSceneryImagePointer());
                m_imageContainers.resize(m_imageContainers.count() - 1, CGSceneryImagePointer());
            }
        }
        int isFull = m_isTextureSpaceLeft ^ 1;
        for (int i = 0; i < images.count(); i++) {
            if (isFull || !addImage(images[i])) {
                appendImage(m_imageContainers, images[i]);
                isFull = 1;
            }
        }
        if (!isFull) {
            for (int i = m_imageContainers.count() - 1; i >= 0; i--) {
                if (!addImage(m_imageContainers[i]))
                    break;
                m_imageContainers.remove(i, i);
                m_imageContainers.resize(m_imageContainers.count() + 1, CGSceneryImagePointer());
                m_imageContainers.resize(m_imageContainers.count() - 1, CGSceneryImagePointer());
            }
        }
    }
}
