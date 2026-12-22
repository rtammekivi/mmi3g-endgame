/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CFlagListD1Ev=0x08111c58 _ZN10CRouteListD1Ev=0x0855e1c4 _ZN10CPOIFilterC1Ev=0x08111bec _ZN10CPOIFilterD1Ev=0x08111b94 _ZN14CPOIFilterItemC1ERKiS1_=0x08110bcc _ZN14CPOIFilterItemD1Ev=0x08110be2 */
#include "MapPresCtrl.h"

struct InfoEntry {
    int m_type;
    int m_4[2];
    CLocationDescription m_location;
    char m_24[108];
    CHBString m_text;
};

struct InfoList {
    const InfoEntry &operator[](int index) const __asm__("FUN_085645a0");

    int m_count;
};

struct LocationListEntry {
    CHBString toString() const __asm__("FUN_0856009c");
};

struct LocationList {
    const LocationListEntry &operator[](int index) const __asm__("FUN_085646f0");

    int m_count;
};

struct RangeEntry {
    int m_0;
    int m_4;
};

class CRangeList {
public:
    void remove(int first, int last) __asm__("FUN_08564834");

private:
    int isValidRange(int first, int last, int line) const __asm__("FUN_08084924");

    int m_count;
    int m_capacity;
    RangeEntry *m_entries;
};

struct MapPOI {
    unsigned int m_type;
    int m_visible;
};

struct MapPOIList {
    int count() const { return m_count; }
    const MapPOI &operator[](int index) const __asm__("FUN_08563c2c");

    int m_count;
};

struct NavRoute {
    int m_state;
};

struct NavRouteList {
    const NavRoute &first() const __asm__("FUN_085638c8");

    int m_count;
};

class CRouteList {
public:
    CRouteList(const CRouteList &other);
    ~CRouteList();

private:
    int m_0[9];
};

CRouteList toRouteList(const NavRouteList &routes) __asm__("FUN_0855eac0");

extern const CHBTraceInfo traceSetLocation __asm__("d_09ce0650");
extern const CHBTraceInfo traceAvailableRoutes __asm__("d_09ce0464");
extern const CHBTraceInfo traceVisiblePOIs __asm__("d_09ce05fc");
extern const char sMapPresCtrlRequestSetLocationUnknownLocationD[] __asm__("s_0955f22c");
extern const char sMapPresCtrlSettingMapPositionToDestinationFlagDD[] __asm__("s_0955f264");
extern const char sMapPresCtrlSettingMapPositionToStopOverDDD[] __asm__("s_0955f2a4");
extern const char sMapPresCtrlUnknownStopoverRequested[] __asm__("s_0955f2e0");
extern const char sMapPresCtrlSettingMapPositionToRouteEndOfRoute[] __asm__("s_0955f308");
extern const char sTypeD[] __asm__("s_0955f3ec");
extern const char sInfoTxt[] __asm__("s_0955f3f8");
extern const char s[] __asm__("d_0955f404");
extern const char s2[] __asm__("d_0955f408");
extern const char sS[] __asm__("s_0955f40c");
extern const char sMapPresCtrlUpdateAvailableRoutesNumD[] __asm__("s_0955f688");
extern const char sMapPresCtrlRequestConfigureVisiblePOIsPoiTypeListSizeDS[] __asm__("s_0955f6b4");

void MapPresCtrl::requestSetLocation(const int &location, const unsigned char &index)
{
    CHBTrace trace(&traceSetLocation);
    int target;
    switch (location) {
    case 0:
        target = 0;
        break;
    case 1:
        target = 1;
        break;
    case 3:
        target = 3;
        break;
    case 2:
        target = 2;
        break;
    default:
        trace.warning(sMapPresCtrlRequestSetLocationUnknownLocationD, location);
        target = 0;
        break;
    }
    if ((location == 1 || location == 2) && m_locations.hasDestinations()) {
        CFlagList flags = m_locations.destinationFlags();
        if (location == 1) {
            if (trace.isEnabled(64))
                trace.debug(sMapPresCtrlSettingMapPositionToDestinationFlagDD,
                            flags.first().m_position.longitude(), flags.first().m_position.latitude());
            setPosition(flags.first().m_position);
        } else if (index < flags.count()) {
            if (trace.isEnabled(64)) {
                int longitude = flags[index].m_position.longitude();
                int latitude = flags[index].m_position.latitude();
                trace.debug(sMapPresCtrlSettingMapPositionToStopOverDDD, index, longitude, latitude);
            }
            const SGPosition &position = flags[index].m_position;
            setPosition(position);
        } else {
            trace.warning(sMapPresCtrlUnknownStopoverRequested);
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(sMapPresCtrlSettingMapPositionToRouteEndOfRoute,
                        index - (m_locations.waypointCount() - m_locations.remainingWaypoints()));
        setRoutePosition(target, index - (m_locations.waypointCount() - m_locations.remainingWaypoints()), 1, -1, -1);
    }
}

CHBString MapPresCtrl::toString(const InfoList &list)
{
    CHBString item;
    CHBString text;
    for (int i = 0; i < list.m_count; i++) {
        item.format(sTypeD, list[i].m_type);
        text.append(item);
        text.append(sInfoTxt);
        text.append(list[i].m_text);
        text.append(s);
        text.append(list[i].m_location.toString());
        text.append(s2);
    }
    return text;
}

CHBString MapPresCtrl::toString(const LocationList &list)
{
    CHBString item;
    CHBString text;
    for (int i = 0; i < list.m_count; i++) {
        item.format(sS, list[i].toString().c_str());
        text.append(item);
    }
    return text;
}

void CRangeList::remove(int first, int last)
{
    if (isValidRange(first, last, 779)) {
        int i = last + 1;
        int target = first;
        while (i < m_count)
            m_entries[target++] = m_entries[i++];
        m_count += first - last - 1;
    }
}

void MapPresCtrl::onAvailableRoutes(const NavRouteList &routes)
{
    CHBTrace trace(&traceAvailableRoutes);
    trace.info(sMapPresCtrlUpdateAvailableRoutesNumD, routes.m_count);
    if (m_mode == 9 && routes.m_count > m_routeCount && routes.first().m_state == 1)
        requestSetLocation(2, m_locations.waypointCount());
    updateAvailableRoutes(toRouteList(routes));
    highlightRoute();
}

void MapPresCtrl::requestConfigureVisiblePOIs(const MapPOIList &list)
{
    CHBTrace trace(&traceVisiblePOIs);
    if (trace.isEnabled(64))
        trace.debug(sMapPresCtrlRequestConfigureVisiblePOIsPoiTypeListSizeDS, list.count(),
                    toString(list).c_str());
    CPOIFilter filter;
    for (int i = 0; i < list.m_count; i++) {
        int type = list[i].m_type;
        const int &visible = list[i].m_visible;
        filter.append(CPOIFilterItem(type, visible));
    }
    showPOIs(filter);
}
