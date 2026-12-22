/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN11CHBMapEntryIjjEC1ERKjS2_=0x08073f18 _ZN11CHBMapEntryIjjED1Ev=0x08052edc _ZN13CGSceneryData11requestNextEv=0x08d17b70 _ZN13CGSceneryData12requestAreasEv=0x08d17fac _ZN13CGSceneryData15cancelInvisibleEPK13CHBSortedListI13CGHydraTileId16CGCompareTileIdsE=0x08d18580 _ZN7CHBListI16CGSceneryRequestE6removeEii=0x08d14a5c _ZN7CHBListI16CGSceneryRequestEixEi=0x08d1359c _ZN7CHBListI17CGSceneryMapPointE6insertEiiPKS0_=0x08d176d8 _ZN7CHBListI17CGSceneryMapPointEC1Ev=0x08c8b564 _ZN7CHBListI17CGSceneryMapPointED1Ev=0x08c89970 _ZN7CHBListI17CGSceneryMapPointEixEi=0x08c8fbb0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK13CHBSortedListI11CHBMapEntryIjjE17CHBCompareEntriesIS1_14CHBCompareKeysIjEEE4findERKS1_=0x08074bc4 _ZNK13CHBSortedListI13CGHydraTileId16CGCompareTileIdsE4findERKS0_=0x08d14500 _ZNK13CHBSortedListIP23CGSceneryImageContainer21CGCompareContainerIdsE4findERKS1_=0x08d14820 _ZNK7CHBListI11CHBMapEntryIjjEEixEi=0x08073fb4 _ZNK7CHBListI11CHBMapEntryIjS_I17CGSceneryMapPointEEEixEi=0x08d14610 _ZNK7CHBListI13CGHydraTileIdEixEi=0x08d1360c _ZNK7CHBListI17CGSceneryMapPointEixEi=0x08d133ec _ZN13CGSceneryData7hasRoomEi=0x08d13424 __fpscr_values=0x09a61230 __sdivsi3_i4=0x08048e3c _ZNK7CHBListI11CHBMapEntryIjS_I12CScreenPointEEEixEi=0x08d14610 _ZNK7CHBListI12CScreenPointEixEi=0x08d133ec */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGSceneryData.h"

extern const CHBTraceInfo d_requestNext __asm__("d_09d0cc50");
extern const CHBTraceInfo d_requestAreas __asm__("d_09d0ccb0");
extern const CHBTraceInfo d_cancelInvisible __asm__("d_09d0cc20");
extern const char s_tilesToRequest[] __asm__("s_09830efc");
extern const char s_tileDistance[] __asm__("s_09830f14");
extern const char s_stillPending[] __asm__("s_09830f30");
extern const char s_tileInvisible[] __asm__("s_09830f4c");
extern const char s_requestingTile[] __asm__("s_09830f88");
extern const char s_noTile[] __asm__("s_09830fb0");
extern const char s_requestingArea[] __asm__("s_09830fc4");
extern const char s_areaLine[] __asm__("s_09830ff0");
extern const char s_areaPending[] __asm__("s_09831010");
extern const char s_cancellingRequest[] __asm__("s_09831028");
extern const float g_maximumCoordinate __asm__("d_09d0d208");

float CGSceneryOffset::length() const
{
    return squareRoot(m_x * m_x + m_y * m_y);
}

void CGSceneryData::requestNext()
{
    CHBTrace trace(&d_requestNext);
    if (trace.isEnabled(8)) {
        trace.info(s_tilesToRequest, m_requests.count());
        for (int i = 0; i < m_requests.count(); i++)
            trace.info(s_tileDistance, m_requests[i].id().m_layer, m_requests[i].id().m_tile,
                       CGSceneryOffset(m_requests[i].centre().x() - m_centre.x(),
                                       m_requests[i].centre().y() - m_centre.y()).length());
    }
    if (isEnabled() && m_requests.count() != 0 && (m_client || hbCheckFailed(1426, s_CGSceneryData_cpp))) {
        {
            if (m_currentRequest >= 0)
                trace.error(s_stillPending, m_currentRequest);
            int rooms[2] = {0, 0};
            rooms[0] = hasRoom(0);
            rooms[1] = hasRoom(1);
            float nearest = g_maximumCoordinate;
            m_currentRequest = -1;
            for (int i = 0; i < m_requests.count(); i++) {
                const CGSceneryRequest &request = m_requests[i];
                if (rooms[request.m_type]) {
                    bool isVisible = false;
                    for (int j = 0; j < m_viewAreas.count(); j++) {
                        const CGSceneryArea &area = m_viewAreas.at(j).m_value;
                        if (area.count() != 0 && isIntersecting(area, request.m_bounds)) {
                            isVisible = true;
                            break;
                        }
                    }
                    if (isVisible) {
                        
                        float distance = (request.m_centre - m_centre).squaredLength();
                        if (distance < nearest) {
                            nearest = distance;
                            m_currentRequest = i;
                        }
                    } else {
                        trace.info(s_tileInvisible, request.id().m_layer, request.id().m_tile, request.bounds().x(),
                                   request.bounds().y(), request.right(), request.bottom());
                    }
                }
            }
            if (m_currentRequest >= 0) {
                const CGSceneryRequest &request = m_requests[m_currentRequest];
                trace.info(s_requestingTile, request.id().m_layer, request.id().m_tile, nearest);
                m_client->requestTile((CGHydraListener *)this, request.id().m_layer, request.id().m_tile);
                m_isRequesting = 1;
            } else {
                trace.info(s_noTile);
                m_isRequesting = 0;
                m_currentRequest = -1;
            }
        }
    } else {
        m_isRequesting = 0;
        m_currentRequest = -1;
    }
    if (!m_isUpdated && !m_isRequesting && m_requests.count() == 0 && m_owner)
        postStatus(3);
}

void CGSceneryData::requestAreas()
{
    CHBTrace trace(&d_requestAreas);
    if (isEnabled() && !m_isUpdated) {
        int isRequested = 0;
        if (m_client) {
            for (int i = 0; i < m_layerLods.count(); i++) {
                CHBList<CGSceneryMapPoint> points;
                for (int j = 0; j < m_layerAreas.count(); j++) {
                    if ((m_layerLods.at(i).m_value & m_layerAreas.at(j).key()) != 0
                        && m_layerAreas.at(j).m_value.count() != 0) {
                        const CGSceneryArea &area = m_layerAreas.at(j).m_value;
                        for (int k = 0; k < area.count(); k++) {
                            CGSceneryMapPoint point(area[k].m_x, area[k].m_y);
                            points.insert(points.count(), 1, &point);
                        }
                    }
                }
                if (points.count() != 0) {
                    trace.info(s_requestingArea, m_layerLods.at(i).key(), m_layerLods.at(i).m_value);
                    m_client->requestArea((CGHydraListener *)this, m_layerLods.at(i).key(), points);
                    isRequested = 1;
                    m_isUpdated = 1;
                    if (trace.isEnabled(8)) {
                        for (int k = 0; k < points.count(); k++)
                            trace.info(s_areaLine, points[k].longitude() / 100, points[k].latitude() / 100,
                                       points[(k + 1) % points.count()].longitude() / 100,
                                       points[(k + 1) % points.count()].latitude() / 100,
                                       m_layerLods.at(i).m_value * 4);
                    }
                }
            }
        }
        if (!isRequested && m_owner)
            postStatus(2);
    } else {
        trace.info(s_areaPending);
        m_isUpdated = 2;
    }
}

void CGSceneryData::cancelInvisible(const CGHydraTileIdList *tiles)
{
    CHBTrace trace(&d_cancelInvisible);
    if (tiles->count() > 0) {
        unsigned layer = tiles->at(0).m_layer;
        for (int i = 0; i < m_requests.count(); i++) {
            if (i != m_currentRequest) {
                bool isObsolete = false;
                const CGSceneryRequest &request = m_requests[i];
                CGSceneryImageContainer key(request.id());
                if (layer == m_requests[i].m_id.m_layer) {
                    if (tiles->find(request.m_id) < 0)
                        isObsolete = true;
                } else if (m_imageIndex.find(&key) < 0) {
                    isObsolete = true;
                    int index = m_layerLods.find(CGSceneryLayerEntry(request.m_id.m_layer, 0));
                    if (index >= 0) {
                        for (int j = 0; j < m_layerAreas.count(); j++) {
                            if (m_layerAreas.at(j).key() & m_layerLods.at(index).m_value)
                                isObsolete = false;
                        }
                    }
                }
                if (isObsolete) {
                    trace.info(s_cancellingRequest, request.id().m_layer, request.id().m_tile);
                    m_requests.remove(i, i);
                    if (i < m_currentRequest)
                        m_currentRequest--;
                    i--;
                }
            }
        }
    }
}
