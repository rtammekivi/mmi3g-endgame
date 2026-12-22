/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "CRGRouteList.h"
#include "segmentPosition.h"
#include "rgTrace.h"

extern const char s_target[] __asm__("s_0945c65c");
extern const char s_noTwid[] __asm__("s_0945c680");
extern const char s_seekFailed[] __asm__("s_0945c6b0");
extern const char s_retry[] __asm__("s_0945c6cc");
extern const char s_setFailed[] __asm__("s_0945c70c");
extern const char s_toEnd[] __asm__("s_0945c730");
extern const char s_endPoint[] __asm__("s_0945c75c");

int wayError(int way) __asm__("FUN_08eccf7c");
int wayTwid(int way) __asm__("FUN_08ecd2a8");
int seekWay(int way, int position) __asm__("FUN_08ecccf4");
int wayPosition(int way) __asm__("FUN_08eccd98");
int firstTwid(int way) __asm__("FUN_08ecd180");
int setElement(CRGRouteList *list, int twid, int index, int current) __asm__("FUN_08297a04");
void waitTicks(int ticks) __asm__("FUN_082ad030");
void calculateEnd(CRGRouteList *list, const SSegmentPosition *position, int length) __asm__("FUN_08297828");
void *currentTarget() __asm__("FUN_082cbf8c");
void setTargetTwid(void *target, int twid) __asm__("FUN_082cbfdc");
int loadElement(CRGRouteList *list) __asm__("FUN_08297ec0");
int loadElements(CRGRouteList *list, int index) __asm__("FUN_08297fe4");

int loadElement(CRGRouteList *list)
{
    if (wayError(list->m_14048)) {
        rgTrace(&traceDebug, s_target);
        list->m_complete = 1;
        return -1;
    }
    int next = wayTwid(list->m_14048);
    if (!next) {
        list->m_complete = 1;
        rgTrace(&traceDebug, s_noTwid);
        return -1;
    }
    int twid = wayTwid(list->m_14048);
    int tries = 0;
    if (seekWay(list->m_14048, list->m_first) < 0) {
        rgTrace(&traceDebug, s_seekFailed, list->m_first);
        return -1;
    }
    int error;
    do {
        error = setElement(list, next, list->m_first, twid);
        if (error >= 0)
            break;
        rgTrace(&traceInfo, s_retry, twid, tries, error);
        tries++;
        waitTicks(25);
    } while (tries <= 4);
    if (error < 0) {
        rgTrace(&traceInfo, s_setFailed, twid);
        list->m_complete = 1;
        return -1;
    }
    list->m_first++;
    return 0;
}

int loadElements(CRGRouteList *list, int index)
{
    if (!list->isValid())
        return -1;
    if (index < list->m_first)
        return 0;
    if (list->m_14010 <= 0) {
        int position = wayPosition(list->m_14048);
        int twid = firstTwid(list->m_14048);
        SSegmentPosition segment;
        if (twid && !readPosition(twid, &segment)) {
            calculateEnd(list, &segment, segment.m_part.m_length);
            rgTrace(&traceDebug, s_toEnd, list->m_14010, list->m_14034);
            rgTrace(&traceDebug, s_endPoint, list->m_position.m_x, list->m_position.m_y);
            setTargetTwid(currentTarget(), twid);
        }
        seekWay(list->m_14048, position);
    }
    list->element(index)->m_id = 0;
    while (index >= list->m_first) {
        if (list->m_complete)
            return -2;
        if (loadElement(list) < 0) {
            if (list->m_complete)
                return -2;
            return -1;
        }
    }
    return 0;
}
