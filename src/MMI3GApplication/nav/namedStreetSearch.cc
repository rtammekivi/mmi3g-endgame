/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11CStreetSpotC1Ev=0x082866dc */
#include "CRGRouteList.h"
#include "CRGSegInfo.h"

class CStreetSpot {
public:
    CStreetSpot();

    int m_street;
    int m_index;
};

enum { MAX_PASSED = 30, MAX_JUNCTIONS = 60, ROAD_RAMP = 5, FIRST_MOTORWAY = 1, LAST_MOTORWAY = 4, COUNTRY_JAPAN = 2 };

struct SGuidanceOptions {
    char m_0[8];
    int m_country;
};

extern SGuidanceOptions *guidanceOptions __asm__("d_09874968");
extern char isMotorwayStartUsed __asm__("d_098749ad");

int isBlocked(CRGRouteList *list, int index) __asm__("FUN_0829756c");
int isJunction(CRGRouteList *list, int index) __asm__("FUN_0829857c");
int isPassable(CRGRouteList *list, int index) __asm__("FUN_082985bc");
int roadClass(CRGRouteList *list, int index) __asm__("FUN_08298804");
int wayType(CRGRouteList *list, int index) __asm__("FUN_08298714");
int readRecord(int street, SSegmentRecord *record) __asm__("FUN_08296278");
int isReadable(int id) __asm__("FUN_08edb8b8");
int findNamedStreet(void *unused, CRGRouteList *list, SSegmentRecord *record, CStreetSpot *end, int index,
                    int unused2, short isJoinedOnly, CStreetSpot *start) __asm__("FUN_08296ad4");

int findNamedStreet(void *unused, CRGRouteList *list, SSegmentRecord *record, CStreetSpot *end, int index,
                    int unused2, short isJoinedOnly, CStreetSpot *const start)
{
    bool isRamp = false;
    bool hasMotorway = false;
    short passed = 0;
    short junctions = 0;
    short wasJoined = 0;
    *start = CStreetSpot();
    *end = CStreetSpot();
    if (!record)
        return -1;
    clearRecord(record);
    record->m_0 = 1;
    CStreetSpot spot;
    CStreetSpot first;
    CStreetSpot second;
    int wasJunction = isJunction(list, index);
    int isJoined = 0;
    int changes = -1;
    for (int i = index; !list->isEnd(i); i++) {
        if (isJunction(list, i)) {
            if (++junctions > MAX_JUNCTIONS)
                break;
        } else {
            if (passed++ > MAX_PASSED)
                break;
        }
        if (isBlocked(list, i))
            break;
        spot.m_street = list->streetId(i);
        spot.m_index = i;
        if (isPassable(list, i)) {
            if (changes < 0) {
                isJoined = list->isJoined(i) != 0;
                changes = 0;
            } else if (isJoined != (list->isJoined(i) != 0)) {
                isJoined = list->isJoined(i) != 0;
                if (isJoined) {
                    changes++;
                    if (!first.m_street)
                        first = spot;
                }
            }
        }
        if ((!isPassable(list, i) && !isJunction(list, i)) ||
            (!wasJunction && isJunction(list, i) && junctions > 1)) {
            if (!isMotorwayStartUsed) {
                unsigned short type = roadClass(list, i);
                bool isOnMotorway = first.m_street && type;
                if (isOnMotorway && type <= LAST_MOTORWAY)
                    spot = first;
            }
            if (readRecord(spot.m_street, record) < 0) {
                clearRecord(record);
                record->m_0 = 1;
                *end = CStreetSpot();
                return -1;
            }
            if (isRamp && hasMotorway) {
                int before = index;
                if (roadClass(list, before) == ROAD_RAMP) {
                    *start = first;
                    if (!first.m_street)
                        *start = second;
                }
                if (guidanceOptions->m_country != COUNTRY_JAPAN) {
                    do {
                        before--;
                    } while (before > 0 && wayType(list, before));
                    if (before >= 0 && roadClass(list, before) == ROAD_RAMP) {
                        *start = first;
                        spot = first;
                    }
                }
            } else if (changes > 1) {
                *start = first;
            }
            *end = spot;
            break;
        }
        wasJunction = isJunction(list, i);
        if (isJoinedOnly) {
            if (list->isJoined(i))
                wasJoined = 1;
            else if (wasJoined)
                break;
        }
        unsigned short type = roadClass(list, i);
        if (type == ROAD_RAMP && hasMotorway)
            isRamp = true;
        if (type >= FIRST_MOTORWAY && type <= LAST_MOTORWAY) {
            hasMotorway = true;
            if (!first.m_street && wayType(list, i) == 0)
                first = spot;
            if (!second.m_street && wayType(list, i) == 1)
                second = spot;
        }
    }
    return isReadable(record->m_0) ? 0 : -1;
}
