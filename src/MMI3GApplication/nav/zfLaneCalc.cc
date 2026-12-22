/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navManeuvers.h"

struct SRouteWay {
    int m_0[60];
};
struct CRGLaneInfoCalc {
    int m_0[723];
};
struct SLaneConfig {
    int m_0[2];
    int m_motorwayMode;
    int m_mode;
};

extern SLaneConfig s_laneConfig __asm__("d_098749e8");

extern const char zflaneCalcRoundaboutTrafficSquareManIdD[] __asm__("s_09467878");
extern const char zflaneCalcOnMotorwayManIdD[] __asm__("s_094678ac");
extern const char zflaneCalcCrossManIdD[] __asm__("s_094678d0");

void createWay(SRouteWay *way) __asm__("FUN_08286ec0");
void destroyWay(SRouteWay *way) __asm__("FUN_08286828");
void createCalc(CRGLaneInfoCalc *self) __asm__("FUN_082e838c");
void destroyCalc(CRGLaneInfoCalc *self) __asm__("FUN_082e83c4");
const void *maneuverWay(const SManeuver *maneuver) __asm__("FUN_082a4208");
int wayDirection(const void *way) __asm__("FUN_082c4804");
int positionKind(const int *position) __asm__("FUN_082c4814");
void copyPosition(int *to, const int *from) __asm__("FUN_082c2ecc");
void *crossOutline() __asm__("FUN_082e6f0c");
void *roundaboutChoice() __asm__("FUN_082e714c");
void *roundaboutMarks() __asm__("FUN_082e702c");
void *motorwayOutline() __asm__("FUN_082e6eac");
void *crossChoice() __asm__("FUN_082e70cc");
void *crossMarks() __asm__("FUN_082e6fac");
void setOutline(CRGLaneInfoCalc *self, void *step) __asm__("FUN_082e83ec");
void setChoice(CRGLaneInfoCalc *self, void *step) __asm__("FUN_082e8400");
void setMarks(CRGLaneInfoCalc *self, void *step) __asm__("FUN_082e8414");
int calculateLanes(CRGLaneInfoCalc *self, SManeuver *maneuver, SManeuver *next, SRouteWay *way) __asm__("FUN_082e84e4");
int assignWay(void *to, const void *from) __asm__("FUN_0829dac0");
void clearWay(void *way) __asm__("FUN_08286868");

void calculateManeuverLanes(void *self, SManeuver *maneuver, SManeuver *next) __asm__("FUN_082c4a24");

static inline int isRoundabout(int action)
{
    switch (action) {
    case 8:
    case 14:
    case 15:
    case 20:
    case 21:
        return 1;
    }
    return 0;
}
void calculateManeuverLanes(void *self, SManeuver *maneuver, SManeuver *next)
{
    int mode;
    if (maneuver && (mode = s_laneConfig.m_mode) != 1 && !wayDirection(maneuverWay(maneuver))) {
        SRouteWay way;
        CRGLaneInfoCalc roundabout;
        CRGLaneInfoCalc cross;
        if (isRoundabout(maneuver->m_action)) {
            if (mode == 3) {
                rgTrace(s_infoTrace, zflaneCalcRoundaboutTrafficSquareManIdD, maneuver->m_id);
                createWay(&way);
                createCalc(&roundabout);
                setOutline(&roundabout, crossOutline());
                setChoice(&roundabout, roundaboutChoice());
                setMarks(&roundabout, roundaboutMarks());
                if (calculateLanes(&roundabout, maneuver, 0, &way))
                    assignWay(maneuver->m_0 + 48, &way);
                else
                    clearWay(maneuver->m_0 + 48);
                destroyCalc(&roundabout);
                destroyWay(&way);
            }
        } else {
            createWay(&way);
            createCalc(&cross);
            int position;
            copyPosition(&position, (const int *)maneuver->m_cc0);
            if ((positionKind(&position) == 5 || positionKind(&position) == 0) && s_laneConfig.m_motorwayMode == 2) {
                rgTrace(s_infoTrace, zflaneCalcOnMotorwayManIdD, maneuver->m_id);
                setOutline(&cross, motorwayOutline());
                setChoice(&cross, crossChoice());
                setMarks(&cross, crossMarks());
            } else {
                rgTrace(s_infoTrace, zflaneCalcCrossManIdD, maneuver->m_id);
                setOutline(&cross, crossOutline());
                setChoice(&cross, crossChoice());
                setMarks(&cross, crossMarks());
            }
            SManeuver *other = next;
            if (next && isRoundabout(next->m_action))
                other = 0;
            if (calculateLanes(&cross, maneuver, other, &way))
                assignWay(maneuver->m_0 + 48, &way);
            else
                clearWay(maneuver->m_0 + 48);
            destroyCalc(&cross);
            destroyWay(&way);
        }
    }
}
