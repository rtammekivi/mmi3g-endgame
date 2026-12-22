/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 _ZN15CRoundaboutTestC1Ev=0x0828af44 _ZN13CCrossingDataC1Ev=0x082951a4 _ZN13CCrossingDataD1Ev=0x0829475c _ZN9CNavPointC1ERK9SNavPoint=0x082c30bc _ZN9CManPointC1ERK9SNavPointii=0x08295be4 _ZN9CManPointD1Ev=0x08295c28 */
#include "navPoint.h"
#include "rgTrace.h"

extern "C" void *memcpy(void *d, const void *s, unsigned int n);

class CManPoint {
public:
    CManPoint(const SNavPoint &point, int index, int kind);
    ~CManPoint();

    SNavPoint m_point;
    int m_kind;
    int m_index;
};

class CCrossingData {
public:
    CCrossingData();
    ~CCrossingData();

    char m_0[680];
};

struct SCrossingPart {
    int m_twid;
    SNavPoint m_point;
};

class CRoundaboutTest {
public:
    CRoundaboutTest();

    int isEntry() const __asm__("FUN_08295a28");
    int isExit() const __asm__("FUN_08295a3e");
    const SCrossingPart *part() const __asm__("FUN_082943dc");

    char m_0[56];
};

struct SRouteSpan {
    unsigned int count() const __asm__("FUN_082908cc");
    const int *at(int index) const __asm__("FUN_082947a8");
};

typedef int (*CrossingFilter)(const void *part);

class CRGExactManPointOnRoundaboutSquareFactory {
public:
    int create(CManPoint *target) const __asm__("FUN_08295a84");

    const SRouteSpan *m_span;
    int m_first;
};

extern const char s_positionError[] __asm__("s_0945c434");
extern const char s_roundaboutSquare[] __asm__("s_0945c470");

int isRoundaboutPart(const void *part) __asm__("FUN_08295a54");
int readCrossing(int twid, CRoundaboutTest *test, CCrossingData *crossing, CrossingFilter filter) __asm__("FUN_08294414");
void traceManPoint(CManPoint *point, int twid, const char *name) __asm__("FUN_08295c38");

int CRGExactManPointOnRoundaboutSquareFactory::create(CManPoint *target) const
{
    CRoundaboutTest test;
    CCrossingData crossing;
    for (int i = m_span->count() - 1; i; i--) {
        if (readCrossing(*m_span->at(i), &test, &crossing, isRoundaboutPart)) {
            rgTrace(&traceWarning, s_positionError, m_first + i);
            return 0;
        }
        if (test.isEntry() || test.isExit()) {
            {
                CManPoint found(CNavPoint(test.part()->m_point), m_first + i, 0);
                memcpy(target, &found, sizeof(found));
            }
            traceManPoint(target, *m_span->at(i), s_roundaboutSquare);
            break;
        }
    }
    return 1;
}
