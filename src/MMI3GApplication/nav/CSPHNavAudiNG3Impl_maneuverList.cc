/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CRoadInfoListC1ERK13CRoadInfoData=0x083387bc _ZN13CRoadInfoListD1Ev=0x08336e20 _ZN18CGSignPostRoadInfoC1Ev=0x08336c28 _ZN18CGSignPostRoadInfoD1Ev=0x08336cb0 _ZN13CNavSignEntryC1Ev=0x085740c8 _ZN13CNavSignEntryD1Ev=0x085740f0 _ZN7CHBListI13CNavSignEntryEC1Ei=0x0857427c _ZN7CHBListI13CNavSignEntryED1Ev=0x08574144 _ZN13CNavManeuversC1Ev=0x08d2fbcc _ZN13CNavManeuversD1Ev=0x080c0930 _ZN16CNavManeuverPoisC1Ev=0x08574630 _ZN16CNavManeuverPoisD1Ev=0x08574650 sscanf=0x0804b4d8 atoi=0x0804c9d8 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CSPHNavAudiNG3Impl.h"
#include "CPNavStreetIconTest.h"
#include "CPNavStreetIcon.h"
#include "CGSignPostText.h"

extern "C" int sscanf(const char *text, const char *format, ...);
extern "C" int atoi(const char *text);

class CNavManeuverElements {
public:
    int count() const __asm__("FUN_0833fac0");
    const SNavSignIcon &at(int index) const __asm__("FUN_0833fbf4");

private:
    int m_0[6];
};

struct CNavManeuver {
    const CRoadInfoData &roads() const { return reinterpret_cast<const CRoadInfoData &>(m_roads); }

    CNavManeuverElements m_elements;
    char m_roads[24];
    int m_distance;
};

class CNavManeuvers {
public:
    CNavManeuvers();
    ~CNavManeuvers();
    void assign(const CNavManeuvers &other) __asm__("FUN_08d30138");
    int count() const { return m_count; }
    const CNavManeuver *at(int index) const __asm__("FUN_08574314");

private:
    int m_count;
    int m_4[16];
};

class CNavManeuverPois {
public:
    CNavManeuverPois();
    ~CNavManeuverPois();

private:
    int m_0[6];
};

extern const CHBTraceInfo traceManeuverList __asm__("d_09ce090c");
extern const char s_noText[] __asm__("d_09564c30");
extern const char s_slash[] __asm__("d_09566928");
extern const char s_space[] __asm__("d_0956692c");
extern const char s_open[] __asm__("d_09566930");
extern const char s_close[] __asm__("d_09566934");
extern const char s_zero[] __asm__("d_09566938");
extern const char s_textEmpty[] __asm__("s_0956693c");
extern const char s_integer[] __asm__("d_09566994");
extern const char s_addElement[] __asm__("s_09566998");
extern const char s_entry[] __asm__("s_095669f8");
extern const char s_suppressUpdate[] __asm__("s_09566a60");
extern const char s_disablePois[] __asm__("s_09566ab8");
extern const char s_enablePois[] __asm__("s_09566b04");

enum { SPET_ROUNDABOUT = 0x3004, ListType_Poi = 4 };

void CSPHNavAudiNG3Impl::sendManeuverList(const CNavManeuvers &maneuvers)
{
    CHBTrace trace(&traceManeuverList);
    CNavManeuvers list;
    list.assign(maneuvers);
    CHBList<CNavSignEntry> signs(4);
    for (int i = 0; i < list.count(); i++) {
        CNavSignEntry entry;
        const CNavManeuver *maneuver = list.at(i);
        if (!maneuver)
            continue;
        CRoadInfoList roads(maneuver->roads());
        roads.sort();
        CGSignPostRoadInfo info;
        CHBString text;
        getSignPostText(reinterpret_cast<const CGSignPostParser &>(roads), SPT_TurnTo, info, text, &CHBString(s_slash),
                        CHBString(s_space), CHBString(s_space), CHBString(s_open), CHBString(s_close));
        entry.m_text = s_noText;
        CHBString roadIcon;
        CHBString normalInfo;
        CHBString street;
        CHBString exitNumber;
        CHBString streetNumber;
        CHBString interstateExit;
        CHBString motorwayExit;
        CHBString stateRoute;
        CHBString localRoad;
        CHBString roundabout;
        int isRoundabout = 0;
        unsigned short j;
        for (j = 0; j < roads.count(); j++) {
            if (roads.at(j).itemType() == SPIT_StreetName) {
                if (roads.at(j).kind()) {
                    if (interstateExit.isEmpty() && roads.at(j).hasAttribute(SPET_INTERSTATEEXIT))
                        interstateExit = roads.at(j).number();
                    if (motorwayExit.isEmpty() && roads.at(j).hasAttribute(SPET_MOTORWAYEXIT))
                        motorwayExit = roads.at(j).number();
                    if (stateRoute.isEmpty() && roads.at(j).hasAttribute(SPET_STATEROUTE))
                        stateRoute = roads.at(j).number();
                    if (localRoad.isEmpty() && roads.at(j).hasAttribute(SPET_LOCALROAD))
                        localRoad = roads.at(j).number();
                    if (street.isEmpty())
                        street = roads.at(j).number();
                    if (roadIcon.isEmpty())
                        roadIcon = roads.at(j).name(SPET_ROADICON);
                    if (streetNumber.isEmpty())
                        streetNumber = roads.at(j).name(SPET_STREETNUMBER);
                    if (roundabout.isEmpty()) {
                        roundabout = roads.at(j).name(SPET_ROUNDABOUT);
                        if (roundabout == CHBString(s_zero))
                            isRoundabout = 1;
                    }
                }
            } else if (roads.at(j).itemType() == SPIT_NormalSignPostInfo) {
                if (normalInfo.isEmpty())
                    normalInfo = roads.at(j).name(SPET_NORMALINFO);
            } else if (roads.at(j).itemType() == SPIT_ExitSign) {
                if (exitNumber.isEmpty())
                    exitNumber = roads.at(j).name(SPET_EXITNUMBER);
            }
        }
        if (!interstateExit.isEmpty())
            street = interstateExit;
        else if (!motorwayExit.isEmpty())
            street = motorwayExit;
        else if (!stateRoute.isEmpty())
            street = stateRoute;
        else if (!localRoad.isEmpty())
            street = localRoad;
        entry.m_roadIcon = CPNavStreetIcon::calculateStreetIconId(street, info.m_country, roadIcon, info.m_roadType,
                                                                  atoi(streetNumber.c_str()), isRoundabout);
        if (!normalInfo.isEmpty() && normalInfo != street)
            street.append(CHBString(s_space) + normalInfo);
        entry.m_text = street;
        entry.m_road = roadIcon;
        entry.m_road.append(streetNumber);
        if (entry.m_road.length() == 0) {
            if (trace.isEnabled(64))
                trace.debug(s_textEmpty);
            entry.m_roadIcon = 0;
        }
        int exit;
        if (sscanf(exitNumber.c_str(), s_integer, &exit) == -1)
            entry.m_40 = -1;
        else
            entry.m_40 = exit;
        SNavSignIcon icon;
        int hasIcon = 0;
        for (j = 0; j < maneuver->m_elements.count(); j++) {
            hasIcon = 1;
            icon.m_kind = maneuver->m_elements.at(j).m_kind;
            icon.m_alpha = maneuver->m_elements.at(j).m_alpha;
            icon.m_flags = maneuver->m_elements.at(j).m_flags;
            if (trace.isEnabled(64))
                trace.debug(s_addElement, icon.m_kind, icon.m_alpha, icon.m_flags);
            if (maneuver->m_elements.at(j).m_flags & 1)
                break;
        }
        if (hasIcon)
            entry.m_icons.append(icon);
        entry.m_distance = maneuver->m_distance;
        entry.m_4 = 0;
        if (trace.isEnabled(64))
            trace.debug(s_entry, entry.m_distance, entry.m_4, entry.m_roadIcon, entry.m_text.c_str());
        signs.append(entry);
    }
    if (m_signCount == 1 && signs.count() == 0) {
        if (trace.isEnabled(64))
            trace.debug(s_suppressUpdate);
    } else {
        m_signCount = signs.count();
        updateSigns(signs);
        if (signs.count() == 0) {
            if (trace.isEnabled(64))
                trace.debug(s_disablePois);
            if (m_isPoiListEnabled) {
                m_device->setListOptions(ListType_Poi, 0, 4, 0, 0, 0, 1);
                m_isPoiListDisabled = 1;
                CNavManeuverPois pois;
                updateManeuverPois(pois);
            }
        } else if (m_isPoiListDisabled) {
            if (trace.isEnabled(64))
                trace.debug(s_enablePois);
            m_device->setListOptions(ListType_Poi, m_isPoiListEnabled, 4, 0, 0, 0, 1);
            m_isPoiListDisabled = 0;
        }
    }
}
