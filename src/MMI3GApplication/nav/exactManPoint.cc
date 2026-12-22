/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 _ZN12CSegmentKindC1EPKi=0x082c2ecc _ZN13CSegmentRangeC1Ev=0x0829130c _ZN13CSegmentRangeD1Ev=0x08290834 _ZN9CManPointC1Ev=0x08295bc0 _ZN9CManPointC1ERK9SNavPointii=0x08295be4 _ZN9CManPointD1Ev=0x08295c28 _ZN9CNavPointC1Ev=0x082c30d4 _ZN14CTurnPredicateC1Ev=0x0828f836 _ZN14CTurnPredicateD1Ev=0x0828f848 _ZN12CTurnElementC1ERK13CSegmentRangei=0x08295a64 _ZN12CTurnElementD1Ev=0x08295a76 _ZN14CSideCrossingsC1Ev=0x0828f856 _ZN14CSideCrossingsD1Ev=0x0828f868 _ZN12CSideElementC1ERK13CSegmentRangePK9SManeuver=0x082950e8 _ZN12CSideElementD1Ev=0x08294658 */
#include "CRGRouteList.h"
#include "rgTrace.h"
#include "segmentPosition.h"

extern "C" void *memcpy(void *d, const void *s, unsigned int n);

class CSegmentKind {
public:
    CSegmentKind(const int *attributes);

    int twid() const { return m_part->m_twid | (m_part->m_direction == 1); }

    const SSegmentPart *m_part;
};

class CSegmentRange {
public:
    CSegmentRange();
    ~CSegmentRange();

    int m_0[33];
};

class CManPoint {
public:
    CManPoint();
    CManPoint(const SNavPoint &point, int index, int kind);
    ~CManPoint();

    int distance() const __asm__("FUN_0828c400");

    SNavPoint m_point;
    int m_index;
    int m_kind;
};

struct SManeuver {
    CManPoint m_point;
    int m_20[371];
    int m_kind;
    int m_1508[435];
    int m_first;
    int m_cb4[3];
    SSegmentPart m_from;
    int m_distance;
    int m_cfc;
    int m_last;
    SSegmentPart m_to;
    int m_d3c[2];
    int m_minimum;
};

class CTurnPredicate {
public:
    CTurnPredicate();
    ~CTurnPredicate();

    int m_0;
};

class CTurnElement {
public:
    CTurnElement(const CSegmentRange &range, int first);
    ~CTurnElement();

    int m_0[2];
};

class CSideCrossings {
public:
    CSideCrossings();
    ~CSideCrossings();

    int m_0[3];
};

class CSideElement {
public:
    CSideElement(const CSegmentRange &range, const SManeuver *maneuver);
    ~CSideElement();

    int m_0[139];
};

struct SCountrySettings {
    int m_0[8];
    int m_maneuverMode;
};

struct SWorkStates;

extern SCountrySettings countrySettings __asm__("d_09a5b274");
extern const char s_calculate[] __asm__("s_0945bfdc");

int pointKind(const SManeuver *maneuver) __asm__("FUN_0828b6ec");
SWorkStates *maneuverNames() __asm__("FUN_0829b4a0");
const char *maneuverName(SWorkStates *names, int kind) __asm__("FUN_0829b5fc");
int findTurn(const CTurnPredicate *predicate, const CTurnElement *element, CManPoint *point) __asm__("FUN_08290b60");
int findSide(const CSideCrossings *crossings, const CSideElement *element, CManPoint *point) __asm__("FUN_08290ba4");
CRGRouteList *routeList() __asm__("FUN_0829908c");

struct SRouteRange {
    CRGRouteList *m_list;

    int calculate(SManeuver *maneuver) const __asm__("FUN_08291338");
};

int SRouteRange::calculate(SManeuver *maneuver) const
{
    int isExact = 0;
    if (!maneuver)
        return 0;
    if (countrySettings.m_maneuverMode != 1) {
        int kind = pointKind(maneuver);
        if (!kind)
            return 0;
        CSegmentKind entry(&maneuver->m_from.m_twid);
        CSegmentKind exit(&maneuver->m_to.m_twid);
        rgTrace(&traceInfo, s_calculate, maneuverName(maneuverNames(), maneuver->m_kind), entry.twid(), exit.twid());
        CManPoint point;
        CSegmentRange range;
        m_list->copyIds(maneuver->m_first, maneuver->m_last, &range);
        switch (kind) {
        case 1: {
            CTurnPredicate predicate;
            CTurnElement element(range, maneuver->m_first);
            isExact = findTurn(&predicate, &element, &point);
            break;
        }
        case 2: {
            CSideCrossings crossings;
            CSideElement element(range, maneuver);
            isExact = findSide(&crossings, &element, &point);
            break;
        }
        case 3: {
            CNavPoint position;
            routeList()->readPosition(&position);
            {
                CManPoint end(position, -1, 0);
                memcpy(&point, &end, sizeof(point));
            }
            isExact = 1;
            break;
        }
        }
        if (isExact) {
            memcpy(&maneuver->m_point, &point, sizeof(point));
            if (maneuver->m_distance - point.distance() >= maneuver->m_minimum)
                maneuver->m_distance -= point.distance();
        }
    }
    return isExact;
}
