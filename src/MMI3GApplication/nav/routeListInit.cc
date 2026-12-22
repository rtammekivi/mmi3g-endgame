/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 _ZN9CDateTimeC1Ev=0x08e7c2ec _ZN9CDateTimeD1Ev=0x08e7c516 */
#include "CRGRouteList.h"
#include "rgTrace.h"

class CDateTime {
public:
    CDateTime();
    ~CDateTime();

    char m_0[8];
};

extern const char s_invalid[] __asm__("s_0945c77c");
extern const char s_noFirst[] __asm__("s_0945c79c");
extern const char s_seekFailed[] __asm__("s_0945c7bc");
extern const char s_setFailed[] __asm__("s_0945c7d8");

int checkWay(int way) __asm__("FUN_08eccf58");
int routeWay(int kind) __asm__("FUN_08ecfe04");
void copyWay(int way, int source) __asm__("FUN_08eccb5c");
int lastTwid(int way) __asm__("FUN_08ecd180");
int firstTwid(int way) __asm__("FUN_08ecd0d4");
int wayTwid(int way) __asm__("FUN_08ecd2a8");
int seekWay(int way, int position) __asm__("FUN_08ecccf4");
int setElement(CRGRouteList *list, int twid, int index, int current) __asm__("FUN_08297a04");
void resetPoint(SNavPoint *point) __asm__("FUN_082c312c");
int wayLength(int way) __asm__("FUN_08ecd61c");
int wayTime(int way) __asm__("FUN_08ecd5c4");
void resetHistory(CRGRouteHistory *history) __asm__("FUN_08295f74");
short initRouteList(CRGRouteList *list) __asm__("FUN_08298e0c");

short initRouteList(CRGRouteList *list)
{
    int error = checkWay(list->m_14048);
    if (error) {
        copyWay(list->m_14048, routeWay(3));
        rgTrace(&traceDebug, s_invalid, error);
    }
    list->m_first = 0;
    list->m_14044 = lastTwid(list->m_14048);
    list->m_14040 = firstTwid(list->m_14048);
    if (!list->m_14040) {
        rgTrace(&traceWarning, s_noFirst);
        return -24;
    }
    int twid = wayTwid(list->m_14048);
    if (seekWay(list->m_14048, 0) < 0) {
        rgTrace(&traceWarning, s_seekFailed);
        return -25;
    }
    error = setElement(list, list->m_14040, 0, twid);
    if (error) {
        rgTrace(&traceWarning, s_setFailed, error, twid);
        return error;
    }
    list->m_first = 1;
    list->m_complete = 0;
    list->m_14010 = -1;
    list->m_14014 = -1;
    resetPoint(&list->m_start);
    list->m_14024 = -1;
    list->m_14034 = 0;
    list->m_length = wayLength(list->m_14048);
    list->m_1403c = wayTime(list->m_14048);
    (CDateTime &)list->m_ids = CDateTime();
    list->m_ids.m_0[2] = 0;
    resetHistory(&list->m_history);
    return 0;
}
