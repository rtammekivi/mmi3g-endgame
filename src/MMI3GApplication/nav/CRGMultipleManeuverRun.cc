/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN13SRequestNamesC1EPKPKci=0x082c56b4 */
#include "navManeuvers.h"

struct SRequestNames {
    SRequestNames(const char *const *names, int count);
    const char *const *m_names;
    int m_count;
};
struct CRGMultipleManeuverCalc {
    void *m_route;
    char m_4[3032];
    int m_mode;
    char m_be0[3064];
    int m_isRouteEnd;
    char m_17dc[1504];
    int m_shownAction;
};
static inline int isStarted(int state)
{
    return state == 1 || state == 2;
}

extern int s_position __asm__("d_09cafe60");
extern int s_request __asm__("d_09cb8888");
extern signed char s_calculationState __asm__("d_09cb88b0");
extern const char *const s_requestNames[] __asm__("d_09467da8");

extern const char cmanDoneWay2twidIszielLd[] __asm__("s_09467bfc");
extern const char cmanDoneWay2twidRemainlenIs0Ld[] __asm__("s_09467c20");
extern const char crgmultiplemaneuvercalcCalculateCalcManDAtLdModeS[] __asm__("s_09467c50");
extern const char stpMD[] __asm__("s_09467c94");
extern const char crgmultiplemaneuvercalcCalculateManDErrDReqS[] __asm__("s_09467c9c");
extern const char crgmultiplemaneuvercalcCalculateDSErrorD[] __asm__("s_09467cd8");
extern const char crgmultiplemaneuvercalcCalculateManDOkSEntry0x08lx[] __asm__("s_09467d10");
extern const char crgmultiplemaneuvercalcCalculateManS[] __asm__("s_09467d64");

int passManeuvers(CRGMultipleManeuverCalc *self, int position) __asm__("FUN_082c534c");
short firstManeuver(CRGMultipleManeuverCalc *self, int isFirst) __asm__("FUN_082c544c");
int hasClass(void *route, int position) __asm__("FUN_08298924");
int isTargetKind(SManeuver *maneuver) __asm__("FUN_0828b558");
int isOffroad() __asm__("FUN_082a1eb8");
const char *requestName(const SRequestNames *names, int request) __asm__("FUN_082c56c8");
int isDestination(void *route, int position) __asm__("FUN_08298d18");
int lengthAt(void *route, int position) __asm__("FUN_0829899c");
int isRouteMissing(void *route, int position) __asm__("FUN_08298c28");
int directedWayAt(void *route, int position) __asm__("FUN_08298b58");
void *maneuverNames() __asm__("FUN_0829b4a0");
const char *maneuverName(void *names, int kind) __asm__("FUN_0829b5fc");
const void *maneuverFlags(const SManeuver *maneuver) __asm__("FUN_082a421a");
int hasFlag(const void *flags, int flag) __asm__("FUN_0828b3e2");
void startCalculation(CRGMultipleManeuverCalc *self) __asm__("FUN_082c506c");
int isFeatureOn(int feature) __asm__("FUN_082ac320");
void linkManeuver(CRGMultipleManeuverCalc *self, int index) __asm__("FUN_082c5104");
void readManeuverVectors(CRGMultipleManeuverCalc *self) __asm__("FUN_082c55c8");
int checkCross(CRGMultipleManeuverCalc *self, int index) __asm__("FUN_082c60a8");
void combineManeuvers(CRGMultipleManeuverCalc *self) __asm__("FUN_082c5e7c");
int calculateManeuver(CRGMultipleManeuverCalc *self, int index, int mode, int position) __asm__("FUN_082c58b0");

int calculateManeuvers(CRGMultipleManeuverCalc *self) __asm__("FUN_082c6930");

static inline int hasBoth(bool a, bool b)
{
    return a & b;
}

short firstManeuver(CRGMultipleManeuverCalc *self, int isFirst)
{
    short result = -1;
    self->m_mode = 0;
    for (short i = 1; i <= 7; i++) {
        if (isManeuverActive(s_maneuvers[i])) {
            if (isLastManeuver(s_maneuvers[i]))
                break;
            int kind = s_maneuvers[i]->m_vectors[69];
            if (hasBoth(kind != 0, kind != 3))
                break;
        } else {
            if (i == 1) {
                self->m_mode = 7;
                if (isOffroad() && s_calculationState == 4)
                    self->m_mode = 5;
                result = 1;
                break;
            }
            if (i == 2) {
                if (hasClass(self->m_route, s_maneuvers[1]->m_endIndex) && !isTargetKind(s_maneuvers[1])
                    && ((int)s_maneuvers[2]->m_state <= 1 || s_maneuvers[2]->m_length <= 3999)) {
                    self->m_mode = 4;
                    result = 2;
                    break;
                }
                if (s_maneuvers[1]->m_removeKind == 1
                    && (!isManeuverActive(s_maneuvers[i]) || s_maneuvers[i]->m_removeKind == 1)) {
                    self->m_mode = 6;
                    result = 2;
                    break;
                }
                if ((int)s_maneuvers[i]->m_state <= 0 || s_maneuvers[i]->m_length <= 999) {
                    self->m_mode = 3;
                    result = 2;
                    break;
                }
            }
            if (isFirst) {
                self->m_mode = isFirst == 2 ? 4 : 2;
                result = i;
            }
            break;
        }
    }
    return result;
}

int calculateManeuvers(CRGMultipleManeuverCalc *self)
{
    int result = 0;
    short failures = 0;
    int position = s_position;
    int isFirst = 1;
    passManeuvers(self, position);
    SRequestNames names(s_requestNames, 8);
    for (;;) {
        short index = firstManeuver(self, isFirst);
        if (index < 0 || !self->m_mode)
            break;
        if (isStarted(s_maneuvers[index]->m_state)) {
            if (s_maneuvers[index]->m_endIndex > position)
                position = s_maneuvers[index]->m_endIndex;
        } else if (index > 1) {
            if (s_maneuvers[index - 1]->m_endIndex > position)
                position = s_maneuvers[index - 1]->m_endIndex;
        }
        if (s_request == 2 && isDestination(self->m_route, position)) {
            if (!self->m_isRouteEnd)
                rgTrace(s_maneuverTrace, cmanDoneWay2twidIszielLd, position);
            self->m_isRouteEnd = 1;
            break;
        }
        if (s_request == 2 && !lengthAt(self->m_route, position)) {
            if (!self->m_isRouteEnd)
                rgTrace(s_maneuverTrace, cmanDoneWay2twidRemainlenIs0Ld, position);
            self->m_isRouteEnd = 1;
            break;
        }
        self->m_isRouteEnd = 0;
        if (isRouteMissing(self->m_route, position)) {
            result = -16;
            break;
        }
        if (self->m_mode > 2)
            rgTrace(s_maneuverTrace, crgmultiplemaneuvercalcCalculateCalcManDAtLdModeS, index, position, requestName(&names, self->m_mode));
        else if (self->m_mode == 2)
            rgTrace(s_maneuverTrace, stpMD, index);
        int error;
        while (isFirst = 0, (error = calculateManeuver(self, index, self->m_mode, position)) != 0) {
            if (((self->m_mode == 2) | (index > 2)) != 0) {
                result = 0;
                goto end;
            }
            rgTrace(s_maneuverTrace, crgmultiplemaneuvercalcCalculateManDErrDReqS, index, error, requestName(&names, self->m_mode));
            if (index == 2 && ++failures == 1)
                break;
            if (error != -16)
                rgTrace(s_errorTrace, crgmultiplemaneuvercalcCalculateDSErrorD, index, requestName(&names, self->m_mode), error);
            result = error;
            goto end;
        }
        if (isManeuverActive(s_maneuvers[index])) {
            rgTrace(s_infoTrace, crgmultiplemaneuvercalcCalculateManDOkSEntry0x08lx, index, maneuverName(maneuverNames(), s_maneuvers[index]->m_action),
                    directedWayAt(self->m_route, s_maneuvers[index]->m_start), directedWayAt(self->m_route, s_maneuvers[index]->m_endIndex));
            if (hasFlag(maneuverFlags(s_maneuvers[index]), 64)) {
                startCalculation(self);
                rgTrace(s_infoTrace, crgmultiplemaneuvercalcCalculateManS, maneuverName(maneuverNames(), self->m_shownAction));
            }
        }
        if (s_maneuvers[index]->m_endIndex > position)
            position = s_maneuvers[index]->m_endIndex;
        else
            position++;
        short i;
        for (i = index >= 2 ? index : 2; i <= 7 && isManeuverActive(s_maneuvers[i]); i++) {
            if (s_maneuvers[i - 1]->m_endLength - s_maneuvers[i]->m_approachLength <= 499 && isFeatureOn(1))
                s_maneuvers[i]->m_isLongAhead = 1;
            linkManeuver(self, i);
        }
        readManeuverVectors(self);
        for (i = 1; i <= 7 && isManeuverActive(s_maneuvers[i]); i++) {
            if (checkCross(self, i) == 1 && i == 1 && s_maneuvers[1]->m_followDistance <= 4999)
                isFirst = 2;
        }
        combineManeuvers(self);
        if (self->m_mode == 5 && s_calculationState == 4) {
            s_calculationState = 3;
            if (!isManeuverActive(s_maneuvers[1]))
                break;
        }
    }
end:
    if (s_calculationState > 2 && isManeuverActive(s_maneuvers[1]))
        s_calculationState = 2;
    return result;
}
