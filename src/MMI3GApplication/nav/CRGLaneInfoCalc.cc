/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navManeuvers.h"

class CLaneOutline {
public:
    virtual ~CLaneOutline();
    virtual int calculate(void *ways);
    virtual unsigned int state();
};
class CLaneChoice {
public:
    virtual ~CLaneChoice();
    virtual int calculate(void *ways, int route, int *index);
    virtual unsigned int state();
};
class CLaneMarks {
public:
    virtual ~CLaneMarks();
    virtual int calculate(void *ways, int route);
    virtual unsigned int state();
};
struct SRouteWay {
    int m_isValid;
    char m_4[212];
    int m_start;
    char m_dc[8];
    int m_state;
};
struct CRGLaneInfoCalc {
    int m_route;
    char m_ways[2380];
    SManeuver *m_maneuver;
    char m_way[232];
    int m_a3c[2];
    int m_start;
    char m_a48[244];
    int m_minimum;
    CLaneOutline *m_outline;
    CLaneChoice *m_choice;
    CLaneMarks *m_marks;
};
extern const char s_falseText[] __asm__("s_0947b484");

extern const char zflaneKeineOutlinesBerechnetZuDichtAmManPunkt[] __asm__("s_0947b3ec");
extern const char zflaneOkDLanesRefVidLuMidD[] __asm__("s_0947b424");
extern const char zflaneBadDisplayStartVectorForLanesRefVid[] __asm__("s_0947b44c");
extern const char qPlatformMostdevCollectNavsubsystemSrcNavcoreZfLane[] __asm__("s_0947b48c");

void clearWay(void *way) __asm__("FUN_08286868");
void clearCandidates(void *ways) __asm__("FUN_082e9334");
int startIndex(CRGLaneInfoCalc *self, SManeuver *maneuver, SManeuver *next) __asm__("FUN_082e843c");
int positionAt(int route, int index) __asm__("FUN_08298b58");
int assignWay(void *to, const void *from) __asm__("FUN_0829dac0");
void addState(int *state, unsigned int flags) __asm__("FUN_082e8428");
void *lanesOf(void *way) __asm__("FUN_082e72de");
unsigned int laneCount(void *lanes) __asm__("FUN_08286a0c");
int wayId(const void *way) __asm__("FUN_082866f2");
int assertFailed(const char *condition, const char *file, int function, int line) __asm__("FUN_08e787bc");

int calculateLanes(CRGLaneInfoCalc *const self, SManeuver *maneuver, SManeuver *next, SRouteWay *way) __asm__("FUN_082e84e4");

int calculateLanes(CRGLaneInfoCalc *const self, SManeuver *maneuver, SManeuver *next, SRouteWay *way)
{
    clearWay(way);
    if (!maneuver || !self->m_outline || !self->m_choice || !self->m_marks)
        return 0;
    clearCandidates(self->m_ways);
    self->m_maneuver = maneuver;
    int index = startIndex(self, maneuver, next);
    if (index == -1)
        return 0;
    self->m_start = positionAt(self->m_route, index);
    int result = self->m_choice->calculate(self->m_ways, self->m_route, &index);
    switch (result) {
    case 0:
        return 0;
    case 1:
        way->m_isValid = result;
        return 1;
    }
    if (self->m_minimum > self->m_maneuver->m_passed) {
        self->m_marks->calculate(self->m_ways, self->m_route);
        self->m_outline->calculate(self->m_ways);
    } else {
        self->m_outline->calculate(self->m_ways);
        rgTrace(s_infoTrace, zflaneKeineOutlinesBerechnetZuDichtAmManPunkt);
    }
    assignWay(way, self->m_way);
    way->m_isValid = 1;
    addState(&way->m_state, self->m_outline->state());
    addState(&way->m_state, self->m_choice->state());
    addState(&way->m_state, self->m_marks->state());
    rgTrace(s_infoTrace, zflaneOkDLanesRefVidLuMidD, laneCount(lanesOf(way)), wayId(way), self->m_maneuver->m_id);
    if (way->m_start < 0) {
        rgTrace(s_infoTrace, zflaneBadDisplayStartVectorForLanesRefVid, wayId(way));
        assertFailed(s_falseText, qPlatformMostdevCollectNavsubsystemSrcNavcoreZfLane, 0, 197);
    }
    return 1;
}
