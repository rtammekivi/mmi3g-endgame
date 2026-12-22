/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8SHeadingC1EPKi=0x0828aef4 */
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
struct SRouteLane {
    unsigned int m_way : 20;
    unsigned int m_mark : 4;
    unsigned int m_divider : 4;
    unsigned int m_28 : 4;
    int m_4;
    char m_directions[4];
};
struct SHeading {
    SHeading(const int *from);
    int m_0[14];
};
struct SWayShape {
    int m_0[3];
    int m_heading[14];
};
struct SLaneChoice {
    char m_0[2380];
    void *m_maneuver;
    char m_lanes[240];
    int m_direction;
    char m_nextLanes[240];
    int m_nextDirection;
};

extern int s_infoTrace[] __asm__("d_09cb7b44");
extern const char s_isDividerHidden __asm__("d_098749ae");

extern const char zflaneOnMotorwaySomeLanesHaveNotValidTo[] __asm__("s_0947b388");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
SLaneInfo *infoAt(void *infos, unsigned int index) __asm__("FUN_082e7494");
unsigned int infoCount(const void *infos) __asm__("FUN_082e7554");
void clearInfos(void *infos) __asm__("FUN_082e7440");
void addInfo(void *infos, const SLaneInfo *info) __asm__("FUN_082e7458");
void createInfo(SLaneInfo *info, const SRouteLane *lane) __asm__("FUN_082e723c");
void *setAt(SLaneChoice *choice, unsigned int index) __asm__("FUN_082e74ac");
const void *firstLane(void *set) __asm__("FUN_082e72bc");
void *listOf(void *set) __asm__("FUN_082e72cc");
unsigned int listCount(void *list) __asm__("FUN_082bc3f0");
const void *listLane(void *list, unsigned int index) __asm__("FUN_082bc3c4");
int laneWay(const void *lane) __asm__("FUN_082bc1dc");
int readWayShape(int way, SWayShape *shape) __asm__("FUN_0829bc60");
short turnCount(const int *heading) __asm__("FUN_08289a96");
int wayOf(const int *heading) __asm__("FUN_0828af6c");
int compareHeadings(const int *left, const int *right) __asm__("FUN_0828b090");
int isInterrupted(const SLaneChoice *choice) __asm__("FUN_082e74dc");
unsigned int setCount(const SLaneChoice *choice) __asm__("FUN_082e74f8");
void *lanesOf(void *way) __asm__("FUN_082e72de");
unsigned int laneCount(void *lanes) __asm__("FUN_08286a0c");
SRouteLane *laneOf(void *way, unsigned int index) __asm__("FUN_082e72f0");
void markLane(SRouteLane *lane, int mark) __asm__("FUN_08287014");
int markMotorwayLanes(SMotorwayLanes *self, SLaneChoice *choice) __asm__("FUN_082e7568");

void findLaneWays(SMotorwayLanes *self, SLaneChoice *choice) __asm__("FUN_082e7cd8");
int compareLaneWays(SMotorwayLanes *self, SLaneChoice *choice) __asm__("FUN_082e7b18");
int calculateMotorwayLanes(SMotorwayLanes *self, SLaneChoice *choice) __asm__("FUN_082e7e5c");

void findLaneWays(SMotorwayLanes *self, SLaneChoice *choice)
{
    for (unsigned int i = 0; i < infoCount(self->m_infos); i++) {
        if (infoAt(self->m_infos, i)->m_isUsed) {
            void *set = setAt(choice, i);
            if (laneWay(firstLane(set)) == choice->m_direction) {
                unsigned int count = listCount(listOf(set));
                switch (count) {
                case 0:
                    infoAt(self->m_infos, i)->m_way = 0;
                    break;
                case 1:
                    infoAt(self->m_infos, i)->m_way = laneWay(listLane(listOf(set), 0));
                    break;
                default:
                    infoAt(self->m_infos, i)->m_way = laneWay(listLane(listOf(set), 0));
                    for (unsigned int j = 1; j < listCount(listOf(set)); j++) {
                        if (laneWay(listLane(listOf(set), j)) != infoAt(self->m_infos, i)->m_way) {
                            if (infoAt(self->m_infos, i)->m_way == choice->m_nextDirection || laneWay(listLane(listOf(set), j)) == choice->m_nextDirection)
                                infoAt(self->m_infos, i)->m_way = choice->m_nextDirection;
                            else
                                infoAt(self->m_infos, i)->m_way = 0;
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }
}
int compareLaneWays(SMotorwayLanes *self, SLaneChoice *choice)
{
    unsigned short changes = 0;
    SWayShape shape;
    if (readWayShape(choice->m_nextDirection, &shape))
        return 0;
    SHeading first(shape.m_heading);
    for (unsigned int i = 0; i < infoCount(self->m_infos); i++) {
        if (infoAt(self->m_infos, i)->m_isUsed && infoAt(self->m_infos, i)->m_way) {
            int result = readWayShape(infoAt(self->m_infos, i)->m_way, &shape);
            if (result)
                return 0;
            SHeading heading(shape.m_heading);
            infoAt(self->m_infos, i)->m_turns = turnCount(heading.m_0);
            if (wayOf(heading.m_0) == wayOf(first.m_0)) {
                infoAt(self->m_infos, i)->m_side = 0;
                if (infoAt(self->m_infos, i)->m_turns < self->m_leastStraight)
                    self->m_leastStraight = infoAt(self->m_infos, i)->m_turns;
            } else {
                changes++;
                int turn = compareHeadings(heading.m_0, first.m_0);
                infoAt(self->m_infos, i)->m_side = turn > 0 ? 2 : 1;
                if (infoAt(self->m_infos, i)->m_turns < self->m_leastTurned)
                    self->m_leastTurned = infoAt(self->m_infos, i)->m_turns;
            }
        }
    }
    if ((self->m_leastTurned == 7 && changes == 0) != 0) {
        self->m_leastTurned = self->m_leastStraight;
        self->m_isTurnOnly = 1;
    }
    return 1;
}
int calculateMotorwayLanes(SMotorwayLanes *self, SLaneChoice *choice)
{
    clearInfos(self->m_infos);
    self->m_leastStraight = 7;
    self->m_leastTurned = 7;
    self->m_isTurnOnly = 0;
    if (!isInterrupted(choice)) {
        if (setCount(choice) == laneCount(lanesOf(choice->m_lanes))) {
            for (unsigned int i = 0; i < laneCount(lanesOf(choice->m_lanes)); i++) {
                SLaneInfo info;
                createInfo(&info, laneOf(choice->m_lanes, i));
                addInfo(self->m_infos, &info);
            }
            findLaneWays(self, choice);
            if (compareLaneWays(self, choice)) {
                if (self->m_leastStraight != 7) {
                    if (markMotorwayLanes(self, choice)) {
                        for (unsigned int i = 0; i < infoCount(self->m_infos); i++) {
                            SRouteLane *lane = laneOf(choice->m_lanes, i);
                            lane->m_mark = 0;
                            markLane(lane, infoAt(self->m_infos, i)->m_mark);
                        }
                        goto resolved;
                    }
                } else {
                    rgTrace(s_infoTrace, zflaneOnMotorwaySomeLanesHaveNotValidTo);
                }
            }
        }
    }
    for (unsigned int i = 0; i < infoCount(self->m_infos); i++) {
        SRouteLane *lane = laneOf(choice->m_lanes, i);
        lane->m_mark = 0;
        markLane(lane, 1);
    }
resolved:
    if (s_isDividerHidden) {
        for (unsigned int i = 0; i < laneCount(lanesOf(choice->m_lanes)); i++)
            laneOf(choice->m_lanes, i)->m_divider = 1;
    }
    return 2;
}
