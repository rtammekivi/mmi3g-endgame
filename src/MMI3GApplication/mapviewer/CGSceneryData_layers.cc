/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 atexit=0x0804bfac __tcf_0=0x08d12e40 _ZN13CGSceneryData7hasRoomEi=0x08d13424 _ZGVZNK13CGSceneryData9layerAreaEjE9emptyArea=0x09d0cd40 _ZN11CHBMapEntryIj7CHBListI12CScreenPointEEC1ERKjRKS2_=0x08d149a0 _ZN11CHBMapEntryIj7CHBListI12CScreenPointEED1Ev=0x08d131f8 _ZN11CScreenRectC1ERKS_=0x08121ba0 _ZN13CGSceneryData10layerFlagsEPK20CGSceneryLayerSource=0x08d12b24 _ZN13CGSceneryData10setEnabledEi=0x08d182b0 _ZN13CGSceneryData12requestAreasEv=0x08d17fac _ZN13CGSceneryData12requestImageERK13CGHydraTileIdP13CHBSortedListI25CGSceneryContainerPointerI23CGSceneryImageContainerE26CGCompareContainerPointersE=0x08d16fa8 _ZN13CGSceneryData13queueRequestsERK7CHBListI16CGSceneryRequestE=0x08d16698 _ZN13CGSceneryData15postAreaRequestEv=0x08d17874 _ZN13CGSceneryData18requestLayerImagesEPK20CGSceneryLayerSourceP13CHBSortedListI25CGSceneryContainerPointerI23CGSceneryImageContainerE26CGCompareContainerPointersE=0x08d175a4 _ZN13CGSceneryData19requestSourceImagesEP20CGSceneryImageSourceP13CHBSortedListI25CGSceneryContainerPointerI23CGSceneryImageContainerE26CGCompareContainerPointersEP7CHBListI16CGSceneryRequestE=0x08d173b4 _ZN7CHBListI12CScreenPointEC1Ev=0x08d12aa8 _ZN7CHBListI12CScreenPointED1Ev=0x08d12e04 _ZN7CHBListI16CGSceneryRequestE6insertEiiPKS0_=0x08d16504 _ZN7CHBListI16CGSceneryRequestEC1Ev=0x08d12c58 _ZN7CHBListI16CGSceneryRequestED1Ev=0x08d12dc8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK13CGSceneryData9layerAreaEj=0x08d187d8 _ZNK13CHBSortedListI11CHBMapEntryIj7CHBListI12CScreenPointEE17CHBCompareEntriesIS4_14CHBCompareKeysIjEEE4findERKS4_=0x08d18774 _ZNK7CHBListI11CHBMapEntryIjS_I12CScreenPointEEEixEi=0x08d14610 _Znwj=0x0807e738 _ZZNK13CGSceneryData9layerAreaEjE9emptyArea=0x09d0cd48 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN25CGSceneryAreaRequestEventC1EP13CGSceneryData=0x08d17850 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGSceneryData.h"

extern const CHBTraceInfo d_requestSourceImages __asm__("d_09d0cce0");
extern const CHBTraceInfo d_requestLayerImages __asm__("d_09d0ccf8");
extern const char s_imageRectangle[] __asm__("s_09830eac");

class CGSceneryAreaRequestEvent {
public:
    CGSceneryAreaRequestEvent(CGSceneryData *data) __asm__("FUN_08d17850");
    virtual ~CGSceneryAreaRequestEvent();
    virtual void discard();
    virtual void send();

private:
    int m_event[4];
    CGSceneryData *m_data;
};

bool isTileIdGreater(const CGSceneryContainerBase &a, const CGSceneryContainerBase &b)
{
    const CGHydraTileId &first = a.id();
    const CGHydraTileId &second = b.id();
    bool isGreater = false;
    if (first.m_layer > second.m_layer || (first.m_layer == second.m_layer && first.m_tile > second.m_tile))
        isGreater = true;
    return isGreater;
}

int CGSceneryData::layerFlags(const CGSceneryLayerSource *source)
{
    int flags = 0;
    if (!source) {
        hbAssertFailed(1198, s_CGSceneryData_cpp);
    } else if (!m_client) {
        hbAssertFailed(1198, s_CGSceneryData_cpp);
    } else {
        unsigned count = source->groupCount();
        for (unsigned i = 0; i < count; i++) {
            CGSceneryGroupInfo info;
            source->groupInfo(i, &info);
            flags |= info.m_flags;
        }
    }
    return flags;
}

void CGSceneryData::requestSourceImages(CGSceneryImageSource *source, CGSceneryImageContainerSet *const images,
                                        CHBList<CGSceneryRequest> *requests)
{
    CHBTrace trace(&d_requestSourceImages);
    if (!source) {
        hbAssertFailed(1273, s_CGSceneryData_cpp);
    } else {
        CGScenerySourcePoint position;
        source->centre(&position);
        CGSceneryCorners corners;
        source->corners(&corners);
        CScreenPoint centre(position.m_x, position.m_y);
        CScreenRect bounds(CScreenPoint(corners.m_left, corners.m_top),
                           CScreenSize(corners.m_right - corners.m_left, corners.m_bottom - corners.m_top));
        CGSceneryLevelInfo level;
        while (source->nextLevel(&level)) {
            if ((level.m_flags >> 1) & 1) {
                CGScenerySourceTile tile;
                while (source->nextTile(&tile)) {
                    CGHydraTileId id(tile.m_layer, tile.m_tile);
                    if (requestImage(id, images)) {
                        CGSceneryRequest request(id, 1, centre, bounds);
                        requests->insert(requests->count(), 1, &request);
                        if (trace.isEnabled(64))
                            trace.debug(s_imageRectangle, corners.m_left / 100, corners.m_top / 100, corners.m_right / 100,
                                        corners.m_bottom / 100, id.m_layer, id.m_tile);
                    }
                }
            }
        }
    }
}

void CGSceneryData::requestLayerImages(const CGSceneryLayerSource *source, CGSceneryImageContainerSet *images)
{
    CHBTrace trace(&d_requestLayerImages);
    if (!source) {
        hbAssertFailed(1215, s_CGSceneryData_cpp);
    } else if (!m_client) {
        hbAssertFailed(1215, s_CGSceneryData_cpp);
    } else {
        CHBList<CGSceneryRequest> requests;
        unsigned count = source->groupCount();
        for (unsigned i = 0; i < count; i++) {
            CGSceneryGroupInfo info;
            source->groupInfo(i, &info);
            if (info.m_flags & 56) {
                unsigned imageCount = source->imageCount(i);
                for (unsigned j = 0; j < imageCount; j++) {
                    CGSceneryImageSource *image;
                    if (source->image(i, j, 0, &image)) {
                        requestSourceImages(image, images, &requests);
                        image->release();
                    }
                }
            }
        }
        queueRequests(requests);
    }
}

void CGSceneryData::setEnabled(int isEnabled)
{
    bool isChanged = m_isEnabled != isEnabled;
    m_isEnabled = isEnabled;
    if (isEnabled && isChanged) {
        m_isUpdated = 0;
        requestAreas();
    }
    if (isChanged)
        postStatus(1);
}

void CGSceneryData::postAreaRequest()
{
    CGSceneryAreaRequestEvent *event = new CGSceneryAreaRequestEvent(this);
    event->send();
}

const CGSceneryArea &CGSceneryData::layerArea(unsigned layer) const
{
    static const CGSceneryArea emptyArea;
    int index = m_layerAreas.find(CGSceneryAreaEntry(layer, CGSceneryArea()));
    if (index < 0)
        return emptyArea;
    return m_layerAreas.at(index).m_value;
}
