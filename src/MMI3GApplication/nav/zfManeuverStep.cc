/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc _ZN13SManeuverCopyC1ERK9SManeuver=0x082c56fc _ZN13SManeuverCopyD1Ev=0x082c4844 _ZN12SWayPositionC1Ev=0x082866dc */
#include "navManeuvers.h"

extern "C" void *memset(void *to, int value, unsigned int size);
struct SManeuverCopy : SManeuver {
    SManeuverCopy(const SManeuver &other);
    ~SManeuverCopy();
};
struct SWayPosition {
    SWayPosition();
    int m_way;
    int m_index;
};
struct SWayWalk {
    char m_0[80];
    int m_index;
};
struct CRGMultipleManeuverCalc {
    void *m_route;
    char m_walk[3036];
    char m_times[4];
};

extern int s_position __asm__("d_09cafe60");
extern int s_request[] __asm__("d_09cb8888");
extern int s_destination __asm__("d_09cb888c");
extern int s_positionTrace[] __asm__("d_09cb7b54");
extern int s_databaseTrace[] __asm__("d_09cb7b84");

extern const char zfcmanCFManP0[] __asm__("s_09467914");
extern const char cFManCWwaDbierror[] __asm__("s_0946792c");
extern const char cFManCWwaErr[] __asm__("s_09467948");
extern const char cRedewCWwaErr[] __asm__("s_0946795c");

int readAhead(void *route, int position, int end) __asm__("FUN_08297534");
int wayAt(void *route, int position) __asm__("FUN_08298b18");
void setNextVectors(void *vectors, const SWayPosition *position) __asm__("FUN_08296814");
int lengthAt(void *route, int position) __asm__("FUN_0829899c");
int isPassed(void *route, int position) __asm__("FUN_082981ec");
int walkWays(void *walk, int name, int position, const int *request, SManeuver *maneuver) __asm__("FUN_08293f24");
int walkName() __asm__("FUN_0829b208");
int finishWalk(void *walk, SManeuver *maneuver) __asm__("FUN_08291338");
SWayWalk *walkState(void *walk) __asm__("FUN_0821f4c0");
int calculateTimes(void *times, const int *request, SManeuver *maneuver) __asm__("FUN_082c73e8");
const void *maneuverFlags(const SManeuver *maneuver) __asm__("FUN_082a421a");
int hasFlag(const void *flags, int flag) __asm__("FUN_0828b3e2");
int copyManeuver(void *to, const void *from) __asm__("FUN_0829dbb0");
void setDestination(SManeuver *maneuver, const int *destination) __asm__("FUN_0828b864");

int calculateManeuver(CRGMultipleManeuverCalc *self, int index, int mode, int position) __asm__("FUN_082c58b0");

int calculateManeuver(CRGMultipleManeuverCalc *self, int index, int mode, int position)
{
    SManeuverCopy maneuver(*s_maneuvers[index]);
    short tries = (7 - index) * 4 + 1;
    if (position < 0) {
        rgTrace(s_positionTrace, zfcmanCFManP0);
        return -11;
    }
    if ((int)maneuver.m_state <= 0) {
        memset(&maneuver, 0, 3400);
        maneuver.m_state = 0;
        maneuver.m_passed = position;
        maneuver.m_index = position;
    }
    if (mode == 1) {
        tries = 1;
        mode = 2;
    }
    for (;;) {
        if (mode == 2 && readAhead(self->m_route, s_position, position + 127) < 0)
            return -20;
        maneuver.m_start = position;
        maneuver.m_endIndex = position;
        SWayPosition way;
        way.m_way = wayAt(self->m_route, position);
        way.m_index = position;
        setNextVectors(maneuver.m_nextVectors, &way);
        int length = lengthAt(self->m_route, position);
        if (position && !maneuver.m_passedLength && !isPassed(self->m_route, position))
            maneuver.m_passedLength = position;
        int error = walkWays(self->m_walk, walkName(), s_position, s_request, &maneuver);
        if (error == -25)
            error = walkWays(self->m_walk, walkName(), s_position, s_request, &maneuver);
        if (error) {
            if (error == -16)
                rgTrace(s_databaseTrace, cFManCWwaDbierror);
            else
                rgTrace(s_errorTrace, cFManCWwaErr);
            return error;
        }
        finishWalk(self->m_walk, &maneuver);
        position = walkState(self->m_walk)->m_index;
        int passed = length - lengthAt(self->m_route, position);
        if (isManeuverActive(&maneuver)) {
            error = calculateTimes(self->m_times, s_request, &maneuver);
            if (!error)
                break;
            rgTrace(s_errorTrace, cRedewCWwaErr);
            return error;
        }
        maneuver.m_length += passed;
        if (mode == 6 && !hasFlag(maneuverFlags(&maneuver), 1))
            break;
        if (mode == 5 && maneuver.m_length > 5000)
            break;
        if (maneuver.m_state == 1 && maneuver.m_length > 4000)
            maneuver.m_state = 2;
        if (mode == 4 && maneuver.m_length > 4000)
            break;
        if (mode == 3) {
            if (maneuver.m_length > 1000) {
                if (maneuver.m_state == 1)
                    maneuver.m_state = 2;
                break;
            }
        }
        if (mode == 2) {
            tries--;
            if (tries <= 0)
                break;
        }
        if (isManeuverActive(&maneuver) && isLastManeuver(&maneuver))
            break;
        copyManeuver(s_maneuvers[index], &maneuver);
    }
    if (isManeuverActive(&maneuver) && maneuver.m_action == 23)
        setDestination(&maneuver, &s_destination);
    if ((int)maneuver.m_state <= 0)
        maneuver.m_state = 1;
    copyManeuver(s_maneuvers[index], &maneuver);
    return 0;
}
