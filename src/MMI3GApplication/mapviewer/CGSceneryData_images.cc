/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN13CHBSortedListI11CHBMapEntryIj7CHBListI17CGSceneryMapPointEE17CHBCompareEntriesIS4_14CHBCompareKeysIjEEED1Ev=0x08d15180 _ZN13CHBSortedListI11CHBMapEntryIjjE17CHBCompareEntriesIS1_14CHBCompareKeysIjEEED1Ev=0x08052f5c _ZdlPv=0x0807e414 _ZN11CScreenRectC1ERKS_=0x08121ba0 _ZN11CScreenRectC1Ev=0x080bbd60 _ZN13CGSceneryData11imageNeededERK25CGSceneryImageNeededEvent=0x08d171fc _ZN13CGSceneryData12requestImageERK13CGHydraTileIdP13CHBSortedListI25CGSceneryContainerPointerI23CGSceneryImageContainerE26CGCompareContainerPointersE=0x08d16fa8 _ZN13CGSceneryData13dropInvisibleEv=0x08d16a4c _ZN13CGSceneryData13queueRequestsERK7CHBListI16CGSceneryRequestE=0x08d16698 _ZN13CHBSortedListI25CGSceneryContainerPointerI23CGSceneryImageContainerE26CGCompareContainerPointersE12insertSortedERKS2_=0x08d15a54 _ZN13CHBSortedListI25CGSceneryContainerPointerI23CGSceneryImageContainerE26CGCompareContainerPointersEC1ERKS4_=0x08d14d58 _ZN13CHBSortedListIP23CGSceneryImageContainer21CGCompareContainerIdsE12insertSortedERKS1_=0x08d16ed8 _ZN19CGSceneryTileImagesC1Ev=0x08d13128 _ZN7CHBListI16CGSceneryRequestE6insertEiiPKS0_=0x08d16504 _ZN7CHBListI16CGSceneryRequestED1Ev=0x08d12dc8 _ZN7CHBListI16CGSceneryRequestEixEi=0x08d1359c _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEE6removeEii=0x08d136e8 _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEE6resizeEiRKS2_=0x08d13a90 _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEEixEi=0x08d13534 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEE6removeEii=0x08d137cc _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEE6resizeEiRKS2_=0x08d13f08 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEEixEi=0x08d13568 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK13CHBSortedListI11CHBMapEntryI13CGHydraTileId19CGSceneryTileImagesE17CHBCompareEntriesIS3_16CGCompareTileIdsEE4findERKS3_=0x08d169ac _ZNK13CHBSortedListIP23CGSceneryImageContainer21CGCompareContainerIdsE4findERKS1_=0x08d14820 _ZNK20CGSceneryRequestList4findERK16CGSceneryRequest=0x08d12bd8 _ZNK7CHBListI11CHBMapEntryI13CGHydraTileId19CGSceneryTileImagesEEixEi=0x08d14420 _ZNK7CHBListI16CGSceneryRequestEixEi=0x08d135d4 _ZNK7CHBListIP23CGSceneryImageContainerEixEi=0x08d133b8 _Znwj=0x0807e738 _ZThn28_N13CGSceneryData11imageNeededERK25CGSceneryImageNeededEvent=0x08d171f0 _ZN13CHBSortedListI25CGSceneryContainerPointerI23CGSceneryImageContainerE26CGCompareContainerPointersED1Ev=0x08d130bc _ZN11CHBMapEntryI13CGHydraTileId19CGSceneryTileImagesEC1ERKS0_RKS1_=0x08d14d80 _ZN11CHBMapEntryI13CGHydraTileId19CGSceneryTileImagesED1Ev=0x08d132c0 _ZN19CGSceneryTileImagesD1Ev=0x08d130f8 _ZN7CHBListI16CGSceneryRequestEC1Ev=0x08d12c58 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGSceneryData.h"

extern const CHBTraceInfo d_queueRequests __asm__("d_09d0cc2c");
extern const CHBTraceInfo d_requestImage __asm__("d_09d0ccec");
extern const CHBTraceInfo d_dropInvisible __asm__("d_09d0cbf0");
extern const CHBTraceInfo d_imageNeeded __asm__("d_09d0cbfc");
extern const char s_queuing[] __asm__("s_09830d20");
extern const char s_addRequest[] __asm__("s_09830d34");
extern const char s_updateRequest[] __asm__("s_09830d78");
extern const char s_willBeRequested[] __asm__("s_09830e10");
extern const char s_alreadyRequested[] __asm__("s_09830e40");
extern const char s_tileNotVisible[] __asm__("s_09830dbc");
extern const char s_imageNotVisible[] __asm__("s_09830de8");
extern const char s_imageNeeded[] __asm__("s_09830e70");

void CGSceneryData::queueRequests(const CHBList<CGSceneryRequest> &requests)
{
    CHBTrace trace(&d_queueRequests);
    if (requests.count() != 0) {
        trace.info(s_queuing, requests.count(), m_requests.count());
        for (int i = 0; i < requests.count(); i++) {
            const CGSceneryRequest &request = requests[i];
            int index = m_requests.find(request);
            if (index < 0) {
                trace.info(s_addRequest, request.id().m_layer, request.id().m_tile, request.centre().x(),
                           request.centre().y(), request.bounds().x(), request.bounds().y(),
                           request.right(), request.bottom(), request.type());
                m_requests.insert(m_requests.count(), 1, &request);
            } else {
                m_requests[index].m_bounds.unite(request.m_bounds);
                trace.info(s_updateRequest, m_requests[index].id().m_layer, m_requests[index].id().m_tile,
                           m_requests[index].centre().x(), m_requests[index].centre().y(),
                           m_requests[index].bounds().x(), m_requests[index].bounds().y(),
                           m_requests[index].right(), m_requests[index].bottom(),
                           m_requests[index].type());
            }
        }
    }
}

int CGSceneryData::requestImage(const CGHydraTileId &id, CGSceneryImageContainerSet *images)
{
    CHBTrace trace(&d_requestImage);
    int isRequested = 0;
    CGSceneryImageContainer key(id);
    int index = m_imageIndex.find(&key);
    if (index < 0) {
        CGSceneryImageContainer *container = new CGSceneryImageContainer(id);
        if (m_imageIndex.insertSorted(container)) {
            trace.info(s_willBeRequested, id.m_layer, id.m_tile);
            images->insertSorted(CGSceneryImageContainerRef(container));
            isRequested = 1;
        } else {
            hbAssertFailed(1322, s_CGSceneryData_cpp);
            delete container;
        }
    } else {
        trace.info(s_alreadyRequested, id.m_layer, id.m_tile);
        images->insertSorted(CGSceneryImageContainerRef(m_imageIndex.at(index)));
    }
    return isRequested;
}

void CGSceneryData::dropInvisible()
{
    CHBTrace trace(&d_dropInvisible);
    int count = m_newContainers.count();
    for (int i = count - 1; i >= 0; i--) {
        if (m_images.find(CGSceneryImagesEntry(m_newContainers[i].m_container->id(), CGSceneryTileImages())) < 0) {
            trace.info(s_tileNotVisible, m_newContainers[i].m_container->id().m_layer,
                       m_newContainers[i].m_container->id().m_tile);
            m_newContainers.remove(i, i);
        }
    }
    int remaining = m_newContainers.count();
    m_newContainers.resize(count, CGSceneryContainerRef());
    m_newContainers.resize(remaining, CGSceneryContainerRef());
    int imageCount = m_newImages.count();
    for (int i = imageCount - 1; i >= 0; i--) {
        bool isVisible = false;
        CGSceneryImageContainer key(m_newImages[i].m_container->id());
        if (m_imageIndex.find(&key) >= 0)
            isVisible = true;
        if (!isVisible) {
            trace.info(s_imageNotVisible, m_newImages[i].m_container->id().m_layer,
                       m_newImages[i].m_container->id().m_tile);
            m_newImages.remove(i, i);
        }
    }
    remaining = m_newImages.count();
    m_newImages.resize(imageCount, CGSceneryImageContainerRef());
    m_newImages.resize(remaining, CGSceneryImageContainerRef());
}

void CGSceneryData::imageNeeded(const CGSceneryImageNeededEvent &event)
{
    CHBTrace trace(&d_imageNeeded);
    CGSceneryLock lock(&m_mutex);
    CHBList<CGSceneryRequest> requests;
    trace.info(s_imageNeeded, event.image().m_layer, event.image().m_tile, event.m_bounds.x(), event.m_bounds.y(),
               event.m_bounds.right(), event.m_bounds.bottom());
    CScreenPoint centre(event.m_bounds.x() / 2 + event.m_bounds.right() / 2,
                        event.m_bounds.y() / 2 + event.m_bounds.bottom() / 2);
    CGSceneryRequest request(event.image(), 1, centre, event.m_bounds);
    requests.insert(requests.count(), 1, &request);
    int index = m_images.find(hbMapEntry(event.m_tile, CGSceneryTileImages()));
    if (index >= 0)
        requestImage(event.image(), &imagesAt(index));
    queueRequests(requests);
}
