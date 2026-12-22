/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CGSceneryData12processEventERK12CGHydraEvent=0x08d1b610 _ZN13CGSceneryData19discardSceneryTilesEv=0x08d1ad0c _ZN13CGSceneryData23processContainersInAreaEv=0x08d1a8d0 _ZN13CGSceneryData22processContainerUpdateEv=0x08d1b134 __movstrSI12_i4=0x0804d180 _ZN11CHBMapEntryI13CGHydraTileId19CGSceneryTileImagesEC1ERKS0_RKS1_=0x08d14d80 _ZN11CHBMapEntryI13CGHydraTileId19CGSceneryTileImagesED1Ev=0x08d132c0 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN11CScreenRectC1ERKS_=0x08121ba0 _ZN13CGSceneryData10layerFlagsEPK20CGSceneryLayerSource=0x08d12b24 _ZN13CGSceneryData11requestNextEv=0x08d17b70 _ZN13CGSceneryData12removeImagesEi=0x08d1a7f4 _ZN13CGSceneryData12requestAreasEv=0x08d17fac _ZN13CGSceneryData12updateLayersEv=0x08d18ca0 _ZN13CGSceneryData13discardImagesEv=0x08d179b4 _ZN13CGSceneryData13dropInvisibleEv=0x08d16a4c _ZN13CGSceneryData13queueRequestsERK7CHBListI16CGSceneryRequestE=0x08d16698 _ZN13CGSceneryData14freeContainersEv=0x08d14ee8 _ZN13CGSceneryData15cancelInvisibleEPK13CHBSortedListI13CGHydraTileId16CGCompareTileIdsE=0x08d18580 _ZN13CGSceneryData18requestLayerImagesEPK20CGSceneryLayerSourceP13CHBSortedListI25CGSceneryContainerPointerI23CGSceneryImageContainerE26CGCompareContainerPointersE=0x08d175a4 _ZN13CGSceneryData18takeCurrentRequestEP19CGSceneryTileImages=0x08d14bbc _ZN13CGSceneryData21discardCurrentRequestEv=0x08d17f28 _ZN13CHBSortedListI11CHBMapEntryI13CGHydraTileId19CGSceneryTileImagesE17CHBCompareEntriesIS3_16CGCompareTileIdsEE12insertSortedERKS3_=0x08d1b070 _ZN13CHBSortedListI13CGHydraTileId16CGCompareTileIdsE12insertSortedERKS0_=0x08d15e38 _ZN19CGSceneryTileImagesC1Ev=0x08d13128 _ZN19CGSceneryTileImagesD1Ev=0x08d130f8 _ZN7CHBListI16CGSceneryRequestE6insertEiiPKS0_=0x08d16504 _ZN7CHBListI16CGSceneryRequestEC1Ev=0x08d12c58 _ZN7CHBListI16CGSceneryRequestED1Ev=0x08d12dc8 _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEE6insertEiiPKS2_=0x08d15b00 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEE6insertEiiPKS2_=0x08d1585c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK13CHBSortedListI11CHBMapEntryI13CGHydraTileId19CGSceneryTileImagesE17CHBCompareEntriesIS3_16CGCompareTileIdsEE4findERKS3_=0x08d169ac _ZNK13CHBSortedListI13CGHydraTileId16CGCompareTileIdsE4findERKS0_=0x08d14500 _ZNK7CHBListI11CHBMapEntryI13CGHydraTileId19CGSceneryTileImagesEEixEi=0x08d14420 _ZNK7CHBListI11CHBMapEntryIjS_I12CScreenPointEEEixEi=0x08d14610 _ZNK7CHBListI12CScreenPointEixEi=0x08d133ec _Znwj=0x0807e738 _ZN13CHBSortedListI13CGHydraTileId16CGCompareTileIdsEC1Ei=0x08d13284 _ZN13CHBSortedListI13CGHydraTileId16CGCompareTileIdsED1Ev=0x08d132a8 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGSceneryData.h"

extern const CHBTraceInfo d_processEvent __asm__("d_09d0cc5c");
extern const CHBTraceInfo d_discardSceneryTile __asm__("d_09d0cc74");
extern const CHBTraceInfo d_processContainersInArea __asm__("d_09d0ccc8");
extern const CHBTraceInfo d_processContainerUpdate __asm__("d_09d0ccd4");
extern const char s_containerNeeded[] __asm__("s_09831250");
extern const char s_containerReceived[] __asm__("s_09831270");
extern const char s_wgsRectangle[] __asm__("s_09831294");
extern const char s_containerNotInArea[] __asm__("s_098312b4");
extern const char s_discardingTile[] __asm__("s_098312d8");
extern const char s_gotScenery[] __asm__("s_09831324");
extern const char s_gotImage[] __asm__("s_09831348");
extern const char s_unknownAccessor[] __asm__("s_0983136c");
extern const char s_accessorInIdleState[] __asm__("s_09831388");
extern const char s_nullAccessor[] __asm__("s_098313a8");
extern const char s_unknownEvent[] __asm__("s_098313bc");
extern const char s_invalidContainerResult[] __asm__("s_098313e8");
extern const char s_unknownEventType[] __asm__("s_09831420");

enum { LayersChanged = 0xc0000000, AreaReceived = 0x80000003, ContainerReceived = 0x80000001 };

template <class T> static inline void appendTo(CHBList<T> &list, const T &value)
{
    list.insert(list.count(), 1, &value);
}

void CGSceneryData::processContainersInArea()
{
    CHBTrace trace(&d_processContainersInArea);
    int updateState = m_isUpdated;
    m_isUpdated = 0;
    int hasTiles = 0;
    if (!m_client) {
        hbAssertFailed(976, s_CGSceneryData_cpp);
    } else {
        const CGHydraTileInfoList *tiles = m_client->tiles();
        if (tiles && tiles->count() > 0) {
            hasTiles = 1;
            CGHydraTileIdList received;
            CHBList<CGSceneryRequest> requests;
            unsigned layer = (*tiles)[0].m_id.m_layer;
            for (int i = 0; i < tiles->count(); i++) {
                const CGHydraTileInfo &tile = (*tiles)[i];
                CGHydraTileId id(tile.m_id.m_layer, tile.m_id.m_tile);
                int index = m_images.find(CGSceneryImagesEntry(id, CGSceneryTileImages()));
                if (index < 0) {
                    trace.info(s_containerNeeded, id.m_layer, id.m_tile);
                    CScreenPoint centre(tile.m_bounds.m_left / 2 + tile.m_bounds.m_right / 2,
                                        tile.m_bounds.m_top / 2 + tile.m_bounds.m_bottom / 2);
                    CScreenRect bounds(CScreenPoint(tile.m_bounds.m_left, tile.m_bounds.m_top),
                                       CScreenSize(tile.m_bounds.m_right - tile.m_bounds.m_left,
                                                   tile.m_bounds.m_bottom - tile.m_bounds.m_top));
                    CGSceneryRequest request(id, 0, centre, bounds);
                    requests.insert(requests.count(), 1, &request);
                } else {
                    trace.info(s_containerReceived, id.m_layer, id.m_tile);
                }
                if (trace.isEnabled(8)) {
                    const CGHydraTileBounds &bounds = tile.m_bounds;
                    trace.info(s_wgsRectangle, bounds.m_left / 100, bounds.m_bottom / 100, bounds.m_right / 100,
                               bounds.m_top / 100, index < 0 ? 255 : 0);
                }
                received.insertSorted(id);
            }
            if (requests.count()) {
                for (int i = 0; i < m_images.count(); i++) {
                    if (m_images.at(i).key().m_layer == layer && received.find(m_images.at(i).key()) < 0) {
                        trace.info(s_containerNotInArea, m_images.at(i).key().m_layer, m_images.at(i).key().m_tile);
                        removeImages(i);
                        i--;
                    }
                }
                discardImages();
            }
            cancelInvisible(&received);
            queueRequests(requests);
            if (!requests.count() && !m_requests.count() && m_owner)
                postStatus(3);
        }
        dropInvisible();
        if (!m_isRequesting)
            requestNext();
        if (updateState == 2)
            requestAreas();
    }
    if (!hasTiles && m_owner)
        postAreaStatus();
}

void CGSceneryData::discardSceneryTiles()
{
    CHBTrace trace(&d_discardSceneryTile);
    CGSceneryLock lock(&m_mutex);
    for (int i = m_images.count() - 1; i >= 0; i--) {
        int isVisible = 0;
        const CGSceneryTileImages &images = m_images.at(i).value();
        for (int j = 0; j < m_viewAreas.count(); j++) {
            const CGSceneryArea &area = m_viewAreas.at(j).m_value;
            if (area.count() != 0 && (images.m_priority & m_viewAreas.at(j).key())
                && isIntersecting(area, images.m_bounds))
                isVisible = 1;
        }
        if (!isVisible) {
            if (trace.isEnabled(32))
                trace.alert(s_discardingTile, m_images.at(i).key().m_layer, m_images.at(i).key().m_tile,
                            images.m_bounds.x(), images.m_bounds.y(), images.m_bounds.right(),
                            images.m_bounds.bottom(), images.m_priority);
            removeImages(i);
        }
    }
    discardImages();
    dropInvisible();
}

void CGSceneryData::processContainerUpdate()
{
    CHBTrace trace(&d_processContainerUpdate);
    if (!m_client) {
        hbAssertFailed(1105, s_CGSceneryData_cpp);
    } else {
        CGHydraAccessor *accessor = m_client->takeAccessor();
        if (accessor) {
            int isUnrequested = hasNoRequest();
            if (isUnrequested) {
                m_client->releaseAccessor(accessor);
            } else {
                CGSceneryLayerSource *scenery = accessor->scenery();
                void *image = accessor->image();
                if (scenery) {
                    CGSceneryTileImages images;
                    CGHydraTileId id = takeCurrentRequest(&images);
                    trace.info(s_gotScenery, scenery, id.m_layer, id.m_tile);
                    m_containers.append(new CGSceneryContainer(id, scenery, this));
                    appendTo(m_newContainers, CGSceneryContainerRef(m_containers.last()));
                    postNewContainer(CGSceneryContainerRef(m_containers.last()));
                    images.m_priority = layerFlags(scenery);
                    m_images.insertSorted(CGSceneryImagesEntry(id, images));
                    int index = m_images.find(CGSceneryImagesEntry(id, CGSceneryTileImages()));
                    if (index < 0)
                        hbAssertFailed(1138, s_CGSceneryData_cpp);
                    else
                        requestLayerImages(scenery, &imagesAt(index));
                } else if (image) {
                    CGSceneryTileImages images;
                    CGHydraTileId id = takeCurrentRequest(&images);
                    trace.info(s_gotImage, image, id.m_layer, id.m_tile);
                    CGSceneryImageContainer *container =
                        new CGSceneryImageContainer(CGHydraTileId(id.m_layer, id.m_tile), image, this);
                    m_imageContainers.append(container);
                    appendTo(m_newImages, CGSceneryImageContainerRef(m_imageContainers.last()));
                    postNewImage(CGSceneryImageContainerRef(m_imageContainers.last()));
                } else {
                    trace.error(s_unknownAccessor);
                    m_client->releaseAccessor(accessor);
                }
            }
            postStatus(1);
            switch (m_isRequesting) {
            case 0:
                trace.error(s_accessorInIdleState);
            case 1:
                requestNext();
                break;
            }
        } else {
            trace.warning(s_nullAccessor);
            discardCurrentRequest();
        }    }
}

void CGSceneryData::processEvent(const CGHydraEvent &event)
{
    CHBTrace trace(&d_processEvent);
    CGSceneryLock lock(&m_mutex);
    freeContainers();
    switch (event.type()) {
    case CGHydraEvent::TileResult:
    case CGHydraEvent::AreaResult:
        switch (event.event()) {
        case LayersChanged:
            updateLayers();
            break;
        case AreaReceived:
            processContainersInArea();
            break;
        case ContainerReceived:
            processContainerUpdate();
            break;
        default:
            trace.error(s_unknownEvent, event.event());
        }
        break;
    case CGHydraEvent::RequestResult:
        switch (event.event()) {
        case ContainerReceived:
            trace.warning(s_invalidContainerResult);
            discardCurrentRequest();
            break;
        case AreaReceived:
            postAreaStatus();
            break;
        default:
            trace.error(s_unknownEventType, event.type(), event.event());
        }
        break;
    default:
        trace.error(s_unknownEventType, event.type(), event.event());
    }
}
