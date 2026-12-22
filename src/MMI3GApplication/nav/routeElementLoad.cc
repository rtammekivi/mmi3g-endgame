/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "CRGRouteList.h"
#include "rgTrace.h"
#include "segmentPosition.h"

extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" int abs(int value) __asm__("FUN_0804cdac");

struct SSegmentAttributes {
    unsigned int m_class : 3;
    unsigned int m_oneway : 2;
    unsigned int m_form : 3;
    unsigned int m_restriction : 2;
    unsigned int m_10 : 22;
};

struct SWayDescription {
    char m_0[128];
    unsigned short m_count;
    char m_130[2];
};

struct SEndPosition : public SSegmentPosition {
    int m_68[2];
};

struct SGuidanceOptions {
    char m_0[8];
    int m_country;
};

typedef int (*TargetTest)(int context, int twid, int direction);

enum {
    COUNTRY_JAPAN = 2,
    MAX_TARGET_DISTANCE = 5,
    ROAD_STREET = 0,
    ROAD_CONNECTION = 1,
    ROAD_RAMP = 2,
    ROAD_MOTORWAY = 3,
    TYPE_CONNECTION = 5
};

enum { ERROR_LENGTH = -2, ERROR_CACHE = -3 };

extern SGuidanceOptions *guidanceOptions __asm__("d_09874968");

extern const char s_readFailed[] __asm__("s_0945c538");
extern const char s_remaining[] __asm__("s_0945c560");
extern const char s_targetCleared[] __asm__("s_0945c580");
extern const char s_target[] __asm__("s_0945c5b0");
extern const char s_cacheFailed[] __asm__("s_0945c5d4");
extern const char s_endCleared[] __asm__("s_0945c604");
extern const char s_end[] __asm__("s_0945c634");

void clearElement(SRouteElement *element) __asm__("FUN_082cc500");
void traceElement(SRouteElement *element, const SCrossing *crossing, int current) __asm__("FUN_082cc558");
int readCrossing(int twid, int current, int isFirst, SCrossing *crossing) __asm__("FUN_0829be48");
void setWayOffset(int way, int offset) __asm__("FUN_08ecd358");
int remainingLength(int way) __asm__("FUN_08ecf904");
int wayHandle(int way) __asm__("FUN_08ecd4dc");
int readWay(int handle, SWayDescription *description) __asm__("FUN_08ecd8e0");
int mapVersion() __asm__("FUN_08ed5fd8");
int initCache(SWayDescription *description, int number) __asm__("FUN_08ecbdc8");
int isInCache(SWayDescription *description, unsigned int twid) __asm__("FUN_08ecbe2c");
int roadType(unsigned int attributes) __asm__("FUN_08296f6c");
void calculateEnd(CRGRouteList *list, const SSegmentPosition *position, int length) __asm__("FUN_08297828");
int setElement(CRGRouteList *list, int twid, int index, int current) __asm__("FUN_08297a04");

static inline int roadType(const SSegmentPart &part)
{
    SRouteAttributes attributes;
    memcpy(&attributes, &part.m_attributes, sizeof(attributes));
    return roadType(*(const unsigned int *)&attributes);
}

static inline const SSegmentAttributes &attributesOf(const SSegmentPart &part)
{
    return *(const SSegmentAttributes *)&part.m_attributes;
}

int setElement(CRGRouteList *list, int twid, int index, int current)
{
    SCrossing crossing;
    const SSegmentPosition &position = crossing;
    bool isStreet = false;
    SRouteElement *element = list->element(index);
    clearElement(element);
    if (index > 0 && index <= list->m_first)
        isStreet = list->element(index - 1)->m_state.m_isStreet;
    int error = readCrossing(twid, current, index == 0, &crossing);
    if (error) {
        rgTrace(&traceWarning, s_readFailed, twid & 0xffff7ffe, twid & 1, index);
        return error;
    }
    bool isForward = crossing.m_part.m_direction == 1;
    element->m_id = crossing.m_part.m_twid | isForward;
    memcpy(&element->m_attributes, &crossing.m_part.m_attributes, 4);
    memcpy(&element->m_12, &crossing.m_part.m_restrictions, 4);
    int length = crossing.m_part.m_length;
    setWayOffset(list->m_14048, 0);
    element->m_distance = remainingLength(list->m_14048);
    if (element->m_distance < 0) {
        rgTrace(&traceWarning, s_remaining, twid, element->m_distance);
        return ERROR_LENGTH;
    }
    element->m_state.m_direction = *(const unsigned int *)&crossing.m_part.m_24[4] >> 8;
    element->m_state.m_heading = crossing.m_part.m_heading;
    element->m_state.m_isAgainstOneway =
        crossing.m_part.m_direction + attributesOf(crossing.m_part).m_oneway == 2;
    if (list->m_14050)
        element->m_state.m_isTarget =
            ((TargetTest)list->m_14050)(list->m_1404c, crossing.m_part.m_twid, crossing.m_part.m_direction);
    if (element->m_state.m_isTarget) {
        SWayDescription way;
        readWay(wayHandle(list->m_14048), &way);
        if (abs(way.m_count - index) > MAX_TARGET_DISTANCE) {
            rgTrace(&traceInfo, s_targetCleared, index, way.m_count);
            element->m_state.m_isTarget = 0;
        } else {
            rgTrace(&traceInfo, s_target, index, way.m_count);
        }
        if (element->m_state.m_isTarget) {
            list->m_complete = 1;
            element->m_state.m_isTargetWay = 1;
            if (mapVersion() != -1) {
                if (initCache(&way, -2) < 0) {
                    rgTrace(&traceWarning, s_cacheFailed);
                    return ERROR_CACHE;
                }
                for (int i = index; i; i--) {
                    if (isInCache(&way, list->element(i)->m_id) <= 0)
                        break;
                    list->element(i)->m_state.m_isTargetWay = 1;
                }
                SEndPosition end;
                end.m_start = crossing.m_start;
                end.m_part = crossing.m_part;
                calculateEnd(list, &end, length);
            }
        }
    }
    traceElement(element, &crossing, current);
    bool isChecked = false;
    switch (roadType(crossing.m_part)) {
    default:
        isStreet = false;
        break;
    case ROAD_CONNECTION:
        bool isInside = index > 0;
        if ((isInside & isStreet) && list->element(index - 1)->m_attributeBits.m_type == TYPE_CONNECTION &&
            !list->element(index - 1)->m_state.m_isAgainstOneway)
            isChecked = true;
        break;
    case ROAD_RAMP:
        isStreet = true;
        if (guidanceOptions->m_country != COUNTRY_JAPAN || attributesOf(crossing.m_part).m_form > 3)
            isChecked = true;
        break;
    case ROAD_MOTORWAY:
        isStreet = true;
        break;
    }
    if (isChecked) {
        const SSegmentPart *part = crossing.m_parts;
        for (short i = crossing.m_count - 1; i >= 0; i--, part++) {
            if (part->m_twid == crossing.m_part.m_twid)
                continue;
            if (roadType(*part) == ROAD_STREET && !(part->m_restrictions & 0x22000) && attributesOf(*part).m_class <= 5) {
                isStreet = false;
                break;
            }
        }
    }
    if (isStreet && (attributesOf(position.m_part).m_restriction || (position.m_part.m_restrictions & 0x1400000)))
        isStreet = false;
    element->m_state.m_isStreet = isStreet;
    if (list->m_14050 &&
        ((TargetTest)list->m_14050)(list->m_1404c, crossing.m_part.m_twid, crossing.m_part.m_direction))
        list->m_complete = 1;
    if (list->m_complete) {
        SWayDescription way;
        readWay(wayHandle(list->m_14048), &way);
        if (abs(way.m_count - index) > MAX_TARGET_DISTANCE) {
            rgTrace(&traceInfo, s_endCleared, index, way.m_count);
            list->m_complete = 0;
        } else {
            rgTrace(&traceInfo, s_end, index, way.m_count);
        }
    }
    return 0;
}
