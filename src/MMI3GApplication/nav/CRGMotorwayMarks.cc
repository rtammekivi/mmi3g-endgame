/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct SLaneInfo {
    unsigned int m_mark : 12;
    unsigned int m_12 : 20;
    int m_4;
    int m_8;
    int m_way;
    int m_side;
    unsigned short m_turns;
    short m_22;
    int m_isUsed;
};
struct SMotorwayLanes {
    int m_0;
    char m_infos[456];
    unsigned short m_leastStraight;
    unsigned short m_leastTurned;
    int m_isTurnOnly;
};
struct SLaneManeuver {
    char m_0[1504];
    int m_kind;
    int m_5e4;
    int m_side;
};
struct SLaneChoice {
    char m_0[2380];
    SLaneManeuver *m_maneuver;
    char m_lanes[240];
    int m_direction;
    char m_nextLanes[240];
    int m_nextDirection;
};

extern int s_infoTrace[] __asm__("d_09cb7b44");

extern const char zflaneOnMotorwayKeepRlsNotResolved[] __asm__("s_0947b330");
extern const char zflaneOnMotorwayUnknownManeuverS[] __asm__("s_0947b35c");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
SLaneInfo *infoAt(void *infos, unsigned int index) __asm__("FUN_082e7494");
unsigned int infoCount(const void *infos) __asm__("FUN_082e7554");
void markInfo(SLaneInfo *info, int mark) __asm__("FUN_08287014");
int areLanesShown(const SMotorwayLanes *self) __asm__("FUN_082e72a0");
int areLanesHidden(const SMotorwayLanes *self) __asm__("FUN_082e7284");
void *maneuverNames() __asm__("FUN_0829b4a0");
const char *maneuverName(void *names, int kind) __asm__("FUN_0829b5fc");

int markMotorwayLanes(SMotorwayLanes *self, SLaneChoice *choice) __asm__("FUN_082e7568");

static inline int markExit(SMotorwayLanes *self, SLaneChoice *choice, int isLeft)
{
    if (areLanesShown(self)) {
        if (self->m_isTurnOnly) {
                for (unsigned int i = 0; i < infoCount(self->m_infos); i++) {
                    if (infoAt(self->m_infos, i)->m_isUsed && infoAt(self->m_infos, i)->m_way)
                        markInfo(infoAt(self->m_infos, i), 1);
                }
                return 1;
            } else {
                for (unsigned int i = 0; i < infoCount(self->m_infos); i++) {
                    if (infoAt(self->m_infos, i)->m_isUsed && infoAt(self->m_infos, i)->m_way) {
                        switch (infoAt(self->m_infos, i)->m_side) {
                        case 1:
                            markInfo(infoAt(self->m_infos, i), 128);
                            break;
                        case 0:
                            markInfo(infoAt(self->m_infos, i), isLeft ? 2 : 128);
                            break;
                        case 2:
                            markInfo(infoAt(self->m_infos, i), 2);
                            break;
                        }
                    }
                }
                return 1;
            }
    } else if (areLanesHidden(self)) {
            for (unsigned int i = 0; i < infoCount(self->m_infos); i++) {
                if (infoAt(self->m_infos, i)->m_isUsed && infoAt(self->m_infos, i)->m_way) {
                    switch (infoAt(self->m_infos, i)->m_side) {
                    case 1:
                        markInfo(infoAt(self->m_infos, i), isLeft ? 1 : 128);
                        break;
                    case 0:
                        markInfo(infoAt(self->m_infos, i), isLeft ? 2 : 128);
                        break;
                    case 2:
                        markInfo(infoAt(self->m_infos, i), isLeft ? 2 : 1);
                        break;
                    }
                }
            }
            return 1;
        } else {
            for (unsigned int i = 0; i < infoCount(self->m_infos); i++) {
                if (infoAt(self->m_infos, i)->m_isUsed && infoAt(self->m_infos, i)->m_way) {
                    switch (infoAt(self->m_infos, i)->m_side) {
                    case 1:
                        markInfo(infoAt(self->m_infos, i), isLeft ? 128 : 1);
                        break;
                    case 0:
                        markInfo(infoAt(self->m_infos, i), 1);
                        break;
                    case 2:
                        markInfo(infoAt(self->m_infos, i), isLeft ? 1 : 2);
                        break;
                    }
                }
            }
            return 1;
        }
}
static inline int markFork(SMotorwayLanes *self, SLaneChoice *choice, int isLeft)
{
    if (areLanesShown(self) || areLanesHidden(self)) {
            for (unsigned int i = 0; i < infoCount(self->m_infos); i++) {
                if (infoAt(self->m_infos, i)->m_isUsed && infoAt(self->m_infos, i)->m_way) {
                    switch (infoAt(self->m_infos, i)->m_side) {
                    case 1:
                        markInfo(infoAt(self->m_infos, i), isLeft ? 1 : 128);
                        break;
                    case 0:
                        markInfo(infoAt(self->m_infos, i), isLeft ? 2 : 128);
                        break;
                    case 2:
                        markInfo(infoAt(self->m_infos, i), isLeft ? 2 : 1);
                        break;
                    }
                }
            }
            return 1;
        } else {
            for (unsigned int i = 0; i < infoCount(self->m_infos); i++) {
                if (infoAt(self->m_infos, i)->m_isUsed && infoAt(self->m_infos, i)->m_way) {
                    switch (infoAt(self->m_infos, i)->m_side) {
                    case 1:
                        markInfo(infoAt(self->m_infos, i), isLeft ? 128 : 1);
                        break;
                    case 0:
                        markInfo(infoAt(self->m_infos, i), 1);
                        break;
                    case 2:
                        markInfo(infoAt(self->m_infos, i), isLeft ? 1 : 2);
                        break;
                    }
                }
            }
            return 1;
        }
}
static inline int markMotorway(SMotorwayLanes *self, SLaneChoice *choice, int isLeft)
{
    if (areLanesShown(self)) {
        if (choice->m_maneuver->m_side == 3) {
                for (unsigned int i = 0; i < infoCount(self->m_infos); i++) {
                    if (infoAt(self->m_infos, i)->m_isUsed && infoAt(self->m_infos, i)->m_way) {
                        switch (infoAt(self->m_infos, i)->m_side) {
                        case 1:
                            markInfo(infoAt(self->m_infos, i), 128);
                            break;
                        case 0:
                            markInfo(infoAt(self->m_infos, i), 1);
                            break;
                        case 2:
                            markInfo(infoAt(self->m_infos, i), 2);
                            break;
                        }
                    }
                }
                return 1;
            } else {
                for (unsigned int i = 0; i < infoCount(self->m_infos); i++) {
                    if (infoAt(self->m_infos, i)->m_isUsed && infoAt(self->m_infos, i)->m_way) {
                        switch (infoAt(self->m_infos, i)->m_side) {
                        case 1:
                            markInfo(infoAt(self->m_infos, i), isLeft ? 1 : 128);
                            break;
                        case 0:
                            markInfo(infoAt(self->m_infos, i), isLeft ? 2 : 128);
                            break;
                        case 2:
                            markInfo(infoAt(self->m_infos, i), isLeft ? 2 : 1);
                            break;
                        }
                    }
                }
                return 1;
            }
    }
    rgTrace(s_infoTrace, zflaneOnMotorwayKeepRlsNotResolved);
    return 0;
}
int markMotorwayLanes(SMotorwayLanes *self, SLaneChoice *choice)
{
    int isLeft = choice->m_maneuver->m_side == 1;
    switch (choice->m_maneuver->m_kind) {
    case 11:
    case 17:
        return markExit(self, choice, isLeft);
    case 7:
        return markFork(self, choice, isLeft);
    case 5:
        return markMotorway(self, choice, isLeft);
    default:
        rgTrace(s_infoTrace, zflaneOnMotorwayUnknownManeuverS, maneuverName(maneuverNames(), choice->m_maneuver->m_kind));
        return 0;
    }
}
