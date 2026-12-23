/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 __fpscr_values=0x09a61230 _ZN7CHBListI17CGMapPlacedTargetEixEi=0x09281ff0 _ZN7CHBListI17CGMapPlacedTargetEaSERKS1_=0x092854d4 _ZN7CHBListI17CGMapPlacedTargetE6removeEii=0x09285650 _ZN7CHBListI17CGMapPlacedTargetE6insertEiiPKS0_=0x092856d8 _ZN17CGMapPlacedTargetC1ERK20SGMapTargetReference=0x092a31ac _ZN17CGMapPlacedTargetD1Ev=0x092a322c _ZN7CHBListI20SGMapTargetReferenceEC1Ei=0x09281754 _ZN7CHBListI20SGMapTargetReferenceE6insertEiiPKS0_=0x081246ac _ZN7CHBListI20SGMapTargetReferenceED1Ev=0x08123058 _ZNK7CHBListI20SGMapTargetReferenceEixEi=0x08d35840 _ZN7CHBListI14SGMapNamePlaceEixEi=0x09281efc _ZNK7CHBListI14SGMapNamePlaceEixEi=0x09273c6c _ZN7CHBListI14SGMapNamePlaceEaSERKS1_=0x092846c0 _ZN7CHBListI15SGMapNameMarkerEixEi=0x09283a68 _ZNK7CHBListI13SGMapNameSpotEixEi=0x0928436c _ZN7CHBListI15SGMapNameMarkerE6removeEii=0x09284860 _ZN7CHBListI15SGMapNameMarkerE6insertEiiPKS0_=0x09284944 _ZN7CHBListI18CGMapPlacedTmcSignEixEi=0x09282134 _ZN7CHBListI14SGMapTargetPoiEixEi=0x09283298 _ZN7CHBListIP27CGMapNameCollectionListenerEixEi=0x0805f3e4 _ZN19CGMapNameCollection9isMarkedEytt=0x0927f640 _ZN19CGMapNameCollection7indexOfEytt=0x092811f4 _ZN19CGMapNameCollection8isMarkedEyti=0x0927f640 _ZN19CGMapNameCollection4tileEy=0x0927e1c0 _ZN19CGMapNameCollection11isAvailableEy=0x0927f198 _ZN19CGMapNameCollection8globalIdEytRiS0_=0x0928129c _ZN19CGNamingTileDataPtrC1Ev=0x0925a5d0 _ZN13CGMapNameRectC1Ev=0x080bbd60 */
#define MAPNAME_FILE "s_099fddbc"
#include "CGMapNameCollection.h"

class CGMapStyleHandler {
public:
    CGMapStyleTopTarget *vcardTarget(unsigned type) __asm__("FUN_0926db34");
    CGMapStyleTopTarget *alertPoint(unsigned type) __asm__("FUN_0926dbbc");
    CGMapStyleTopTarget *target(int type, unsigned number) __asm__("FUN_0926de0c");
    CGMapStylePOI *eventPoint(unsigned event) __asm__("FUN_0926dd00");
};

extern const CHBTraceInfo traceSetTargets __asm__("d_09d859ac");
extern const CHBTraceInfo traceSetManeuverPoints __asm__("d_09d859b8");
extern const CHBTraceInfo traceSetMarkers __asm__("d_09d85994");
extern const char s_099fe1c8[] __asm__("s_099fe1c8");
extern const char s_099fe064[] __asm__("s_099fe064");
extern const char s_099fe090[] __asm__("s_099fe090");
extern const char s_099fe0a0[] __asm__("s_099fe0a0");
extern const char s_099fe0b0[] __asm__("s_099fe0b0");

int CGMapNameCollection::isMarked(unsigned long long tile, unsigned short element, int type)
{
    int result = 1;
    unsigned index = m_tiles->indexOf(tile);
    if (index < m_tiles->m_count) {
        switch (type) {
        case 4:
        case 6:
        case 11:
        case 12:
            result = m_tiles->isMarked(index, element, type);
            break;
        default:
            hbAssertFailed(1160, mapNameFile);
        }
    }
    return result;
}

CGNamingTileDataPtr CGMapNameCollection::tile(unsigned long long tile)
{
    CGNamingTileDataPtr data;
    unsigned index = m_tiles->indexOf(tile);
    if (index < m_tiles->m_count)
        data = m_tiles->m_data[index];
    return data;
}

int CGMapNameCollection::isAvailable(unsigned long long tile)
{
    return m_tiles->indexOf(tile) != CGMapNamingTileCollection::NotFound;
}

void CGMapNameCollection::globalId(unsigned long long tile, unsigned short element, int &low, int &high)
{
    low = 0;
    high = 0;
    for (unsigned i = 0; i < m_tiles->m_count; i++) {
        if (m_tiles->isPoi(i) && tile == m_tiles->m_tiles[(unsigned short)i].m_id) {
            high = m_tiles->geometry((unsigned short)i)->property(element, 5);
            low = m_tiles->geometry((unsigned short)i)->property(element, 6);
            return;
        }
    }
}

static inline int isOneOf(int type, int first, int second)
{
    int isFirst = type == first;
    int isSecond = type == second;
    return isFirst | isSecond;
}

void CGMapNameCollection::clearMarks(int type)
{
    int i;
    for (i = 0; i < m_places.count(); i++)
        m_places[i].m_isPlaced = 0;
    if (isOneOf(type, TypeAll, 9)) {
        for (i = 0; i < m_targets.count(); i++)
            m_targets[i].m_isPlaced = 0;
    }
    if (isOneOf(type, TypeAll, 0)) {
        for (i = 0; i < m_routeTmcSigns.count(); i++)
            m_routeTmcSigns[i].m_isPlaced = 0;
    }
    if (isOneOf(type, TypeAll, 1)) {
        for (int i = 0; i < m_tmcSigns.count(); i++)
            m_tmcSigns[i].m_isPlaced = 0;
    }
    for (unsigned i = 0; i < m_tiles->m_count; i++) {
        if (isOneOf(type, TypeAll, 4))
            m_tiles->clearMarks((unsigned short)i, 4);
        if (isOneOf(type, TypeAll, 6))
            m_tiles->clearMarks((unsigned short)i, 6);
    }
    for (i = m_listeners.count() - 1; i >= 0; i--) {
        CGMapNameCollectionListener *listener = m_listeners[i];
        if (listener)
            listener->marksCleared(0, this);
    }
    if (isOneOf(type, TypeAll, 6)) {
        for (i = m_pois.count() - 1; i >= 0; i--)
            m_pois[i].m_isPlaced = 0;
    }
}

void CGMapNameCollection::beginTargets(int type)
{
    applyTargets();
    m_targetIndex = 0;
}

CGMapPlacedTarget *CGMapNameCollection::findTarget(const SGMapNamePoint &position, int type, int number)
{
    applyTargets();
    CGMapPlacedTarget *target;
    int i = m_targets.count();
    do {
        i--;
    } while (i >= 0
             && (m_targets[i].m_target.m_x != position.x() || m_targets[i].m_target.m_y != position.y()
                 || m_targets[i].m_target.m_number != number || m_targets[i].m_target.m_type != type));
    if (i >= 0)
        target = &m_targets[i];
    else
        target = 0;
    return target;
}

int CGMapNameCollection::setTargets(const CHBList<SGMapTargetReference> &targets)
{
    CHBTrace trace(&traceSetTargets);
    if (trace.isEnabled(8))
        trace.info(s_099fe1c8, targets.count());
    return setTargets(targets, 67);
}

int CGMapNameCollection::setManeuverPoints(const CHBList<SGMapNamePlace> &places)
{
    m_mutex.lock();
    CHBTrace trace(&traceSetManeuverPoints);
    if (trace.isEnabled(8)) {
        trace.info(s_099fe064, places.count());
        for (int i = places.count() - 1; i >= 0; i--)
            trace.info(s_099fe090, i, places[i].x(), places[i].y());
    }
    int isChanged = m_newPlaces == places;
    isChanged ^= 1;
    if (isChanged) {
        m_newPlaces = places;
        m_arePlacesChanged = 1;
    }
    m_mutex.unlock();
    trace.info(s_099fe0a0, isChanged);
    return isChanged;
}

SGMapNamePlace *CGMapNameCollection::nextManeuver(int isUnplaced, const CGMapNameRect &area)
{
    SGMapNamePlace *place = 0;
    while (m_placeIndex < m_places.count()
           && ((isUnplaced && m_places[m_placeIndex].m_isPlaced == 1) || m_places[m_placeIndex].m_isHidden == 1
               || !area.contains(SGMapNamePoint(m_places[m_placeIndex].m_x, m_places[m_placeIndex].m_y))))
        m_placeIndex++;
    if (m_placeIndex < m_places.count())
        place = &m_places[m_placeIndex];
    m_placeIndex++;
    return place;
}

inline CGMapPlacedTarget *CGMapNameCollection::findNextTarget(const CGMapNameRect &area)
{
    CGMapPlacedTarget *found = 0;
    while (m_targetIndex < m_targets.count()) {
        CGMapPlacedTarget *target = &m_targets[m_targetIndex];
        if (target && area.contains(SGMapNamePoint(target->m_target.m_x, target->m_target.m_y))) {
            switch (target->m_target.m_type) {
            case 3:
                target->m_style = m_styles->vcardTarget(target->m_target.m_number);
                break;
            case 5:
                target->m_style = m_styles->alertPoint(target->m_target.m_number);
                break;
            default:
                target->m_style = m_styles->target(target->m_target.m_type, target->m_target.m_number);
            }
            if (target->m_style) {
                m_targetIndex++;
                found = target;
                break;
            }
        }
        m_targetIndex++;
    }
    return found;
}

CGMapPlacedTarget *CGMapNameCollection::nextTarget(CGMapNameContext *view, int isUnplaced, const CGMapNameRect &area)
{
    CGMapPlacedTarget *target;
    for (;;) {
        target = findNextTarget(area);
        if (!target)
            break;
        if (!isUnplaced)
            break;
        if (!target->m_isPlaced)
            break;
    }
    return target;
}

inline CGMapPlacedTmcSign *CGMapNameCollection::findNextTmcSign(CHBList<CGMapPlacedTmcSign> &signs, const CGMapNameRect &area)
{
    CGMapPlacedTmcSign *found = 0;
    while (m_signIndex < signs.count()) {
        CGMapPlacedTmcSign *sign = &signs[m_signIndex];
        if (sign && area.contains(sign->m_sign.m_position)) {
            sign->m_style = m_styles->eventPoint(sign->m_sign.m_eventCode);
            if (sign->m_style && sign->m_style->isVisible()) {
                m_signIndex++;
                found = sign;
                break;
            }
        }
        m_signIndex++;
    }
    return found;
}

CGMapPlacedTmcSign *CGMapNameCollection::nextTmcSign(CGMapNameContext *view, int type, int isUnplaced, const CGMapNameRect &area)
{
    CHBList<CGMapPlacedTmcSign> &signs = !type ? m_routeTmcSigns : m_tmcSigns;
    CGMapPlacedTmcSign *sign;
    for (;;) {
        sign = findNextTmcSign(signs, area);
        if (!sign)
            break;
        if (!isUnplaced)
            break;
        if (!sign->m_isPlaced)
            break;
    }
    return sign;
}

int CGMapNameCollection::setMarkers(const CHBList<SGMapNameSpot> &markers)
{
    CHBTrace trace(&traceSetMarkers);
    if (trace.isEnabled(8)) {
        for (int i = 0; i < markers.count(); i++)
            trace.info(s_099fe0b0, i, markers[i].x(), markers[i].y(), markers[i].id());
    }
    int isChanged = 0;
    int i;
    for (i = m_markers.count() - 1; i >= 0; i--) {
        int j = markers.count() - 1;
        for (; j >= 0; j--) {
            if (markers[j] == m_markers[i].m_spot)
                break;
        }
        if (j < 0) {
            isChanged = 1;
            m_markers.remove(i, i);
        }
    }
    int next;
    for (i = 0, next = 0; i < markers.count(); i++) {
        int j = m_markers.count() - 1;
        for (; j >= 0; j--) {
            if (markers[i] == m_markers[j].m_spot)
                break;
        }
        if (j < 0) {
            SGMapNameMarker marker;
            isChanged = 1;
            marker.m_spot = markers[i];
            m_markers.insert(next, 1, &marker);
            next++;
        } else {
            next = j + 1;
        }
    }
    return isChanged;
}
