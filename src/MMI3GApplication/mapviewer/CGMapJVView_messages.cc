/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CGArrayReaderC1EPKvj=0x08d2f8f0 _ZN20CGDistanceToManeuverC1ERKS_=0x08345560 _ZN20CGDistanceToManeuverD1Ev=0x0834557e _ZNK7CHBListI10CGLaneDataEixEi=0x080c1678 _ZN8CHBTimer4stopEv=0x08094a38 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGMapJVView.h"
#include "CGArrayReader.h"
#include "CGMapLaneRecommendation.h"
#include "CHBTrace.h"

struct CHBMessage {
    int m_0[7];
    const unsigned &id() const
    {
        return m_id;
    }
    unsigned m_id;
};

struct CGDistanceToManeuver {
    CGDistanceToManeuver(const CGDistanceToManeuver &other);
    ~CGDistanceToManeuver();

    int m_hasDistance;
    int m_distance;
    int m_isValid;
    int m_maneuver;
};

class CMostPayload {
public:
    const void *data() const __asm__("FUN_0807d964");
    int size() const
    {
        return m_size;
    }

private:
    int m_0[4];
    int m_size;
    int m_14;
};

struct CGNavigationState {
    enum { Valid = 2 };

    int m_0[104];
    CHBString m_currentStreet;
    int m_1a4[2];
    CGDistanceToManeuver m_distance;
    int m_1bc[9];
    CHBList<CGLaneData> m_lanes;
    CMostPayload m_maneuverAnnouncement;
    CMostPayload m_maneuverDescriptions;
    int m_250[36];
    CHBString m_turnToStreet;
    int m_2e4[1016];
    int m_currentStreetState;
    int m_turnToStreetState;
    int m_distanceState;
    int m_12d0[16];
    int m_lanesState;
    int m_1314[15];
    int m_maneuverAnnouncementState;
    int m_1354[32];
    int m_maneuverDescriptionsState;
    int m_13d8[23];
    int m_intersectionIdState;
    int m_intersectionDataState;
    int m_143c[172];
    unsigned short m_intersectionId;
    CMostPayload m_intersectionData;
};

template <> const CGLaneData &CHBList<CGLaneData>::operator[](int i) const;
void readSigns(CHBList<CGMapJVSign> *signs, const CMostPayload &payload) __asm__("FUN_08d30138");

static inline const CGNavigationState *navigationState(const CSGNavClientBaseBroker *navigation)
{
    return reinterpret_cast<const CGNavigationState *>(navigation);
}

extern CHBString plotFolder __asm__("d_09a6c614");
extern int isPlotEnabled __asm__("d_09a318f8");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09a6c6ac");
extern const char s_maneuver[] __asm__("s_093e14f4");
extern const char s_maneuverDescriptions[] __asm__("s_093e1614");
extern const char s_stateValid[] __asm__("s_093e1640");
extern const char s_currentStreet[] __asm__("s_093e164c");
extern const char s_text[] __asm__("s_093e1664");
extern const char s_laneRecommendation[] __asm__("s_093e1668");
extern const char s_lane[] __asm__("s_093e168c");
extern const char s_turnToStreet[] __asm__("s_093e16d0");
extern const char s_distanceToNextManeuver[] __asm__("s_093e16f0");
extern const char s_intersectionDescription[] __asm__("s_093e1718");
extern const char s_receivedIntersection[] __asm__("s_093e1758");
extern const char s_maneuverAnnouncement[] __asm__("s_093e1794");
extern const char s_maneuverType[] __asm__("s_093e17c4");
extern const char s_notHandled[] __asm__("s_093e17dc");

void CGMapJVView::onMessage(CHBMessage *message)
{
    CHBTrace trace(&traceProcessEvent);
    switch (message->id()) {
    case 0xc0000045:
        trace.info(s_maneuverDescriptions);
        if (m_navigation) {
            const int state = navigationState(m_navigation)->m_maneuverDescriptionsState;
            const CMostPayload &descriptions = navigationState(m_navigation)->m_maneuverDescriptions;
            if (state == CGNavigationState::Valid) {
                trace.info(s_stateValid);
                readSigns(&m_signs, descriptions);
                selectSign(m_maneuver);
                createJunctions();
            }
        }
        break;
    case 0xc0000001:
        trace.info(s_currentStreet);
        if (m_renderer && m_navigation &&
            navigationState(m_navigation)->m_currentStreetState == CGNavigationState::Valid) {
            const CHBString &street = navigationState(m_navigation)->m_currentStreet;
            trace.info(s_text, street.c_str());
            m_renderer->setStyleName(street);
        }
        break;
    case 0xc0000014:
        trace.info(s_laneRecommendation);
        if (m_navigation && navigationState(m_navigation)->m_lanesState == CGNavigationState::Valid) {
            const CHBList<CGLaneData> &lanes = navigationState(m_navigation)->m_lanes;
            for (int i = 0; i < lanes.count(); i++) {
                const CGLaneData &lane = lanes[i];
                trace.info(s_lane, i, lane.m_type, lane.m_direction1, lane.m_highlight, lane.m_shape);
            }
            if (m_renderer)
                m_renderer->setLanes(lanes);
        }
        break;
    case 0xc0000002:
        trace.info(s_turnToStreet);
        if (m_navigation && navigationState(m_navigation)->m_turnToStreetState == CGNavigationState::Valid) {
            const CHBString &street = navigationState(m_navigation)->m_turnToStreet;
            trace.info(s_text, street.c_str());
            if (m_renderer)
                m_renderer->setOverlayName(street);
        }
        break;
    case 0xc0000003:
        trace.info(s_distanceToNextManeuver);
        if (m_navigation && navigationState(m_navigation)->m_distanceState == CGNavigationState::Valid) {
            CGDistanceToManeuver distance(navigationState(m_navigation)->m_distance);
            if (m_renderer)
                m_renderer->setManeuver(distance.m_maneuver, distance.m_isValid, distance.m_distance,
                                        distance.m_hasDistance);
        }
        break;
    case 0x80000011:
        trace.info(s_intersectionDescription);
        if (m_navigation) {
            const int state = navigationState(m_navigation)->m_intersectionIdState;
            const unsigned short maneuver = navigationState(m_navigation)->m_intersectionId;
            if ((state == CGNavigationState::Valid && maneuver != 0) != 0) {
                m_timer.stop();
                trace.info(s_maneuver, maneuver);
                const int dataState = navigationState(m_navigation)->m_intersectionDataState;
                const CMostPayload &payload = navigationState(m_navigation)->m_intersectionData;
                if (dataState == CGNavigationState::Valid) {
                    CGArrayReader data(payload.data(), payload.size());
                    const CGManeuver *description = m_requests.find(maneuver);
                    if (description) {
                        int tile;
                        for (tile = TileAmount;;) {
                            if (--tile < 0)
                                break;
                            if (!m_tiles[tile].m_isLoaded)
                                break;
                        }
                        if (tile >= 0) {
                            CGManeuverTile &loaded = m_tiles[tile];
                            loaded.load(data, description, m_combination, 0);
                            if (loaded.m_isLoaded) {
                                trace.info(s_receivedIntersection, maneuver, m_combination);
                                if (isPlotEnabled)
                                    write(maneuver, (const CGTileData *)&payload, plotFolder, 1, 0, 0);
                                if (loaded.hasHighway())
                                    createJunctions();
                            }
                        }
                    }
                    if (isPlotEnabled)
                        write(maneuver, (const CGTileData *)&payload, plotFolder, 1, 0, 0);
                }
            }
            requestNextIntersection(&m_timer);
        }
        break;
    case 0xc0000024:
        trace.info(s_maneuverAnnouncement);
        if (m_navigation) {
            const CMostPayload &announcement = navigationState(m_navigation)->m_maneuverAnnouncement;
            if (navigationState(m_navigation)->m_maneuverAnnouncementState == CGNavigationState::Valid) {
                m_requests.load(reinterpret_cast<const CHBByteArray &>(announcement));
                m_requests.select(m_tiles, TileAmount, 200, 2, 1, 0);
                int i;
                for (i = TileAmount - 1; i >= 0; i--) {
                    CGManeuverTile &tile = m_tiles[i];
                    if (tile.m_isLoaded && !m_requests.contains(tile.maneuver(0)) &&
                        (tile.m_maneuverAmount <= 1 || !m_requests.contains(tile.maneuver(1))))
                        m_tiles[i].clear();
                }
                unsigned char amount;
                for (i = SceneAmount - 1; i >= 0; i--) {
                    if (m_maneuver && m_scenes[i].hasManeuver(m_maneuver))
                        continue;
                    CG3dJVScene &scene = m_scenes[i];
                    if (m_scenes[i].m_maneuver)
                        amount = 1;
                    if ((!scene.m_maneuver || !m_requests.contains(scene.m_maneuver)) &&
                        (!scene.m_nextManeuver || !m_requests.contains(scene.m_nextManeuver)))
                        scene.clear();
                }
                amount = m_requests.count();
                for (unsigned char i = 0; i < amount; i++) {
                    trace.info(s_maneuverType, i, m_requests.id(i), m_requests.kind(i));
                }
                requestNextIntersection(&m_timer);
            }
        }
        break;
    default:
        trace.info(s_notHandled, message->id());
    }
}
