/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc abs=0x0804cdac _ZN14STimedManeuverC1Ev=0x0828b9c8 _ZN14STimedManeuverD1Ev=0x082c4844 */
extern "C" void *memset(void *to, int value, unsigned int size);
extern "C" int abs(int value);

struct SRoadClass {
    unsigned short m_level : 3;
    unsigned short m_3 : 2;
    unsigned short m_class : 3;
    unsigned short m_8 : 2;
    unsigned short m_kind : 3;
    unsigned short m_13 : 3;
    unsigned short m_16 : 2;
    unsigned short m_isUrban : 1;
    unsigned short m_19 : 13;
};

struct SPointFlags {
    unsigned int m_0 : 10;
    unsigned int m_kind : 3;
    unsigned int m_13 : 19;
};

struct SPointKind {
    unsigned int m_0 : 3;
    unsigned int m_exits : 4;
    unsigned int m_7 : 4;
    unsigned int m_isExit : 1;
    unsigned int m_isEntry : 1;
    unsigned int m_13 : 19;
};

struct STimeStep {
    int m_distance;
    short m_length;
    short m_rest;
    short m_gap;
    short m_turns;
    int m_sides;
};

struct STimedManeuver {
    STimedManeuver();
    ~STimedManeuver();

    char m_0[648];
    int m_followDistance;
    int m_28c;
    short m_followTurns;
    short m_292;
    short m_id;
    signed char m_isCancelled;
    char m_297[5];
    int m_kind;
    STimeStep m_steps[50];
    short m_stepCount;
    short m_firstTurn;
    int m_earlyDistance;
    int m_stepDistance;
    int m_firstDistance;
    int m_lastDistance;
    int m_nextDistance;
    char m_isAhead;
    char m_isFlagged;
    char m_isFirstCut;
    char m_isLastCut;
    char m_5dc[4];
    int m_action;
    int m_removeKind;
    int m_turnKind;
    int m_5ec;
    int m_combination;
    int m_5f4[2];
    int m_laneKind;
    int m_vectors[428];
    int m_start;
    int m_passed;
    int m_passedLength;
    int m_index;
    int m_cc0;
    int m_point[3];
    SPointFlags m_startFlags;
    SPointKind m_startKind;
    int m_cd8;
    char m_exitSign;
    char m_cdd[27];
    int m_distance;
    int m_startLength;
    int m_endIndex;
    int m_d04[4];
    SPointFlags m_endFlags;
    SPointKind m_endKind;
    int m_d1c[10];
    int m_endLength;
};

struct SCrossing {
    int m_index;
    char m_4[80];
    short m_newShort;
    char m_56[99];
    char m_isLeftOpen;
    char m_isRightOpen;
    char m_isTunnelStart;
    char m_isTunnelLeft;
    char m_isTunnelRight;
    char m_be[6];
    signed char m_leftTurns;
    signed char m_rightTurns;
    signed char m_leftSides;
    signed char m_rightSides;
    int m_c8;
    short m_turn;
    int m_d0[3];
};

struct CRouteOwner;
struct CRGManeuverTimeCalc {
    const void *m_methods;
    CRouteOwner *m_owner;
    void *m_route;
    SCrossing m_crossing;
    char m_arms[352];
    char m_open[1680];
    char m_reader[768];
    short m_mode;
    short m_first;
    short m_last;
    short m_step;
    short m_done;
    short m_next;
    short m_early;
    short m_be6;
    int m_isSpeedChecked;
    int m_isPending;
    int m_isFast;
    short m_limit;
};

struct SGuidanceState {
    int m_0[2];
    char m_8;
    char m_isLengthCorrected;
    char m_a[22];
    int m_speedClass;
};

struct SVehicleSettings {
    int m_0[2];
    int m_mode;
};

struct SGuidanceSwitches {
    char m_0[71];
    char m_isCancelMarked;
    int m_48[47];
    int m_cancelAngle;
};

struct SRequest {
    int m_0;
    int m_kind;
};

typedef short STimeTable[5][6][6];

extern SGuidanceState guidanceState __asm__("d_09a5b274");
extern SVehicleSettings *const vehicleSettings __asm__("d_09874968");
extern SGuidanceSwitches guidanceSwitches __asm__("d_0987496c");
extern int s_passedLength __asm__("d_09cafe50");
extern int s_position __asm__("d_09cafe60");
extern const STimeTable timeTables[4] __asm__("d_09467dfc");
extern int s_infoTrace[] __asm__("d_09cb7b44");
extern int s_errorTrace[] __asm__("d_09cb7b74");
extern int s_warnTrace[] __asm__("d_09cb7b54");
extern int s_maneuverTrace[] __asm__("d_09cb7b34");
extern const char motorwayToDrive[] __asm__("s_094683c0");
extern const char motorwayToTurn[] __asm__("s_09468404");
extern const char exitNowChanged[] __asm__("s_0946844c");
extern const char distanceConflict[] __asm__("s_09468478");
extern const char earlyCancel[] __asm__("s_094684a4");
extern const char crossingFailed[] __asm__("s_094684d4");
extern const char newShortPositive[] __asm__("s_09468500");
extern const char tooManySteps[] __asm__("s_0946852c");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
int isManeuverActive(const STimedManeuver *maneuver) __asm__("FUN_0821e930");
int copyManeuver(STimedManeuver *to, const STimedManeuver *from) __asm__("FUN_0829dbb0");
const void *decidingPoint(const STimedManeuver *maneuver) __asm__("FUN_082a41f8");
int pointDistance(const void *point) __asm__("FUN_0828c400");
int pointIndex(const void *point) __asm__("FUN_0829438c");
SRoadClass roadClassAt(void *route, int index) __asm__("FUN_082988b8");
const short *turnAngle(const STimedManeuver *maneuver) __asm__("FUN_0821e948");
unsigned int laneCount(const void *lanes) __asm__("FUN_0828f8c0");
int isExitGuided(CRouteOwner *owner) __asm__("FUN_0829acf0");
void *priorityOf(STimedManeuver *maneuver) __asm__("FUN_0828c430");
void setPriority(void *priority, int value) __asm__("FUN_0828b5d4");
const void *maneuverFlags(const STimedManeuver *maneuver) __asm__("FUN_082a421a");
int hasFlag(const void *flags, int flag) __asm__("FUN_0828b3e2");
void setLaneState(STimedManeuver *maneuver, int state) __asm__("FUN_0828be68");
int isNamed(const int *vectors) __asm__("FUN_082968a8");
int unitSystem() __asm__("FUN_08e84e38");
int roundaboutPart(void *route, int index) __asm__("FUN_08298714");
int isEntryAt(void *route, int index) __asm__("FUN_0829865c");
int lengthAt(void *route, int index) __asm__("FUN_0829899c");
int segmentLength(void *route, int index) __asm__("FUN_08298a14");
int isFlaggedAt(void *route, int index) __asm__("FUN_0829878c");
int isServiceAt(void *route, int index) __asm__("FUN_08298440");
int isTunnelAt(void *route, int index) __asm__("FUN_08298600");
int roadKindOf(void *route, int index) __asm__("FUN_08298804");
int roadClassOf(void *route, int index) __asm__("FUN_08298750");
int readCrossing(void *reader, void *route, SCrossing *crossing, void *open, int position, int index, short passed, int isLast, int isEntry, int mode, int flags) __asm__("FUN_082caf38");
const short *armAt(const void *arms, int index) __asm__("FUN_0828ccec");

void setShownDistance(CRGManeuverTimeCalc *const self, const SRequest *request, STimedManeuver *maneuver, short *count, short *turns, char isShort, short step, short rest) __asm__("FUN_082c7004");
int hasLeftTurn(CRGManeuverTimeCalc *self, int index) __asm__("FUN_082c70c8");
int checkStep(CRGManeuverTimeCalc *const self, int index, int isForced, STimedManeuver *maneuver, short limit) __asm__("FUN_082c72ac");
void checkAhead(CRGManeuverTimeCalc *const self, STimedManeuver *maneuver, int index) __asm__("FUN_082c7368");
int calculateTimes(CRGManeuverTimeCalc *const self, const SRequest *request, STimedManeuver *const result) __asm__("FUN_082c73e8");

int calculateTimes(CRGManeuverTimeCalc *const self, const SRequest *request, STimedManeuver *const result)
{
    short turns;
    short count;
    STimedManeuver maneuver;
    SRoadClass road;
    SRoadClass startRoad;
    short step;
    int isEnd;
    int isEntryPassed;
    int isTurn;
    int isSide;
    int isTunnel;
    int isShown;
    int isCut;
    int isLate;
    char isService;
    int sides;
    short angle;
    int isRepeated = 0;
    short isForced;
    int next;
    int isCancelled;
    int cancelAngle;
    int error;
    short rest;
    int previousAction = 0;
    int flags;
    int isBefore;
    int isBeforeEnd;
    short level;
    short kind;
    unsigned int variant;
    int index;
    int state;
    int length;
    int distance;
    int noDistance = -1;
    int isDone;
    if (!isManeuverActive(result))
        return 0;
    copyManeuver(&maneuver, result);
    maneuver.m_distance = maneuver.m_startLength;
    if (guidanceState.m_speedClass != 1 && pointDistance(decidingPoint(&maneuver)) > 0 && guidanceState.m_isLengthCorrected)
        maneuver.m_distance -= pointDistance(decidingPoint(&maneuver));
    road = roadClassAt(self->m_route, maneuver.m_start);
again:
    if (isRepeated) {
        isRepeated = 0;
        previousAction = maneuver.m_action;
        if (laneCount((const char *)turnAngle(&maneuver) + 16) == 1 && abs(*turnAngle(&maneuver)) <= 34) {
            maneuver.m_action = 5;
            rgTrace(s_maneuverTrace, motorwayToDrive, 0);
        } else {
            maneuver.m_action = 2;
            rgTrace(s_maneuverTrace, motorwayToTurn, 0);
        }
    }
    memset(&maneuver.m_kind, 0, 836);
    isTurn = 0;
    isSide = 0;
    isEnd = 0;
    isEntryPassed = 0;
    isLate = 0;
    self->m_isSpeedChecked = 0;
    self->m_isPending = 0;
    self->m_isFast = 0;
    isService = 0;
    startRoad = road;
    if (maneuver.m_passedLength)
        startRoad = roadClassAt(self->m_route, maneuver.m_passedLength);
    maneuver.m_isAhead = road.m_level <= 3;
    if (isExitGuided(self->m_owner) && road.m_isUrban != 0)
        maneuver.m_isAhead = 1;
    switch (maneuver.m_action) {
    case 9:
        maneuver.m_isFirstCut = 1;
        maneuver.m_isLastCut = 1;
        maneuver.m_nextDistance = s_passedLength;
        maneuver.m_firstDistance = s_passedLength;
        maneuver.m_stepDistance = s_passedLength;
        maneuver.m_isAhead = 0;
        maneuver.m_followTurns = 0;
        maneuver.m_followDistance = 0;
        goto done;
    case 1:
    case 2:
        isTurn = 1;
        break;
    case 7:
        if (((const SPointFlags *)((const char *)&maneuver + 3280))->m_kind == 5)
            isLate = 1;
        isSide = 1;
        self->m_isSpeedChecked = 1;
    case 11:
        self->m_isPending = 1;
        break;
    case 8:
    case 14:
    case 15:
        isTurn = 1;
        isEnd = 1;
        break;
    }
    if (((const SPointKind *)((const char *)&maneuver + 3284))->m_exits != 0 && ((const SPointKind *)((const char *)&maneuver + 3352))->m_exits == 0) {
        maneuver.m_kind = 4;
        setPriority(priorityOf(&maneuver), 8);
    }
    level = road.m_level;
    if (level > 5)
        level = 5;
    kind = road.m_kind;
    if (kind > 5)
        kind = 4;
    if (self->m_isPending) {
        if (level > 1)
            level = 1;
        if ((kind != 0 && kind != 5) != 0)
            kind = 5;
    }
    variant = 0;
    switch (unitSystem()) {
    case 1:
        if (!self->m_isPending && (vehicleSettings->m_mode != 2 || road.m_level != 0) && road.m_class > 3)
            variant = 1;
        break;
    case 2:
    case 3:
        variant = 0;
        if (!self->m_isPending && road.m_class > 3)
            variant = 1;
        break;
    }
    if (variant > 1)
        variant = 0;
    if (vehicleSettings->m_mode != 2)
        variant += 2;
    self->m_early = timeTables[variant][0][kind][level];
    self->m_next = timeTables[variant][1][kind][level];
    self->m_first = timeTables[variant][2][kind][level];
    self->m_last = timeTables[variant][3][kind][level];
    self->m_step = timeTables[variant][4][kind][level];
    if (kind == 0 && self->m_step >= 150 && maneuver.m_exitSign == 'i') {
        rgTrace(s_infoTrace, exitNowChanged, self->m_step);
        self->m_step = 150;
    }
    if (self->m_step >= 40 && (road.m_class == 6 || road.m_class == 7) != 0)
        self->m_step = 20;
    if (maneuver.m_startKind.m_isEntry && maneuver.m_endKind.m_isExit)
        self->m_step += 20;
    if (road.m_class <= 3 && (level >= 1 && level <= 3))
        self->m_step += 20;
    self->m_step += self->m_mode;
    if (self->m_step <= 60 && maneuver.m_action == 28 && self->m_last > 120)
        self->m_step += 20;
    self->m_done = self->m_step;
    if (vehicleSettings->m_mode == 2 && self->m_done < 100)
        self->m_step += 20;
    if (self->m_first <= self->m_last)
        self->m_last = self->m_first - 1;
    if (maneuver.m_action == 23) {
        switch (request->m_kind) {
        case 2:
        case 3:
        case 11:
        case 12:
            self->m_next = unitSystem() == 1 ? 500 : 457;
            self->m_first = unitSystem() == 1 ? 300 : 274;
            self->m_last = self->m_first - 1;
            self->m_step = 20;
            self->m_done = 20;
            break;
        case 4:
        case 5:
        case 6:
        case 13:
            self->m_next = unitSystem() == 1 ? 500 : 457;
            self->m_first = unitSystem() == 1 ? 300 : 274;
            self->m_last = self->m_first - 1;
            self->m_step = 50;
            self->m_done = 50;
            break;
        case 7:
            self->m_next = unitSystem() == 1 ? 3000 : 3219;
            self->m_first = unitSystem() == 1 ? 2000 : 1609;
            self->m_last = self->m_first - 1;
            self->m_step = 50;
            self->m_done = 50;
            break;
        case 8:
            self->m_next = unitSystem() == 1 ? 1000 : 1609;
            self->m_first = unitSystem() == 1 ? 500 : 457;
            self->m_last = self->m_first - 1;
            self->m_step = 50;
            self->m_done = 50;
            break;
        case 9:
            self->m_next = unitSystem() == 1 ? 1000 : 1609;
            self->m_first = unitSystem() == 1 ? 500 : 457;
            self->m_last = self->m_first - 1;
            self->m_step = 50;
            self->m_done = 50;
            break;
        case 10:
            self->m_next = unitSystem() == 1 ? 500 : 457;
            self->m_first = unitSystem() == 1 ? 300 : 274;
            self->m_last = self->m_first - 1;
            self->m_step = 20;
            self->m_done = 20;
            break;
        }
    }
    if (isLate) {
        self->m_done = 100;
        self->m_step = 150;
    }
    if (isEnd) {
        short length = maneuver.m_startLength - maneuver.m_endLength;
        self->m_early += length;
        self->m_next += length;
        self->m_first += length;
        self->m_last += length;
    }
    self->m_be6 = self->m_last - self->m_step;
    if (hasFlag(maneuverFlags(&maneuver), 2)) {
        if (road.m_class <= 3)
            self->m_step += 70;
        else if (road.m_class <= 4)
            self->m_step += 35;
        if (self->m_step >= self->m_last)
            self->m_step = self->m_last - 1;
    }
    if (maneuver.m_laneKind == 12)
        maneuver.m_isFlagged = 1;
    if (!(self->m_next > self->m_first && self->m_first > self->m_last && self->m_last > self->m_step)) {
        rgTrace(s_warnTrace, distanceConflict);
        return -11;
    }
    count = 0;
    maneuver.m_stepCount = 0;
    if (isEnd) {
        index = maneuver.m_endIndex - 1;
        while (roundaboutPart(self->m_route, index)) {
            if (isEntryAt(self->m_route, index))
                break;
            index--;
            if (index <= maneuver.m_start)
                break;
        }
        maneuver.m_distance = lengthAt(self->m_route, index);
    } else {
        index = maneuver.m_start;
        maneuver.m_distance = maneuver.m_startLength;
        if (guidanceState.m_speedClass != 1 && pointDistance(decidingPoint(&maneuver)) > 0 && guidanceState.m_isLengthCorrected) {
            maneuver.m_distance -= pointDistance(decidingPoint(&maneuver));
            if (index == 0 && roundaboutPart(self->m_route, 0))
                index = pointIndex(decidingPoint(&maneuver));
        }
    }
    length = segmentLength(self->m_route, index);
    step = 0;
    self->m_limit = 0;
    turns = step;
    isShown = 0;
    isTunnel = 0;
    isCut = 0;
    sides = 0;
    angle = 0;
    maneuver.m_steps[0].m_gap = step;
    maneuver.m_firstTurn = -1;
    isDone = 0;
    while (!isDone) {
        if (isFlaggedAt(self->m_route, index))
            maneuver.m_isFlagged = 1;
        if (!isService)
            isService = isServiceAt(self->m_route, index);
        checkAhead(self, &maneuver, index);
        isForced = isTunnelAt(self->m_route, index);
        isTunnel |= isForced;
        state = checkStep(self, index, isForced, &maneuver, step);
        if (state == 1)
            goto limited;
        if (state == 2) {
            isRepeated = 1;
            goto again;
        }
        if (!isShown) {
            if (isTunnel && self->m_done <= step) {
                setShownDistance(self, request, &maneuver, &count, &turns, isLate, step, 15);
                isShown = 1;
                continue;
            }
            if (step + length >= self->m_step + 30) {
                setShownDistance(self, request, &maneuver, &count, &turns, isLate, self->m_step, 0);
                isShown = 1;
                continue;
            }
        }
        next = step + length;
        if (next > self->m_next) {
            isServiceAt(self->m_route, index);
            if (next > self->m_first)
                isCut = 1;
            maneuver.m_steps[count].m_rest = 0;
            maneuver.m_steps[count].m_turns = turns;
            maneuver.m_steps[count].m_distance = maneuver.m_distance + step + length;
            if (count == 0)
                maneuver.m_steps[count].m_length = next;
            else
                maneuver.m_steps[count].m_length = maneuver.m_steps[count].m_distance - maneuver.m_steps[count - 1].m_distance;
            maneuver.m_stepCount++;
            goto finished;
        }
        isCancelled = 0;
        cancelAngle = guidanceSwitches.m_cancelAngle;
        if (cancelAngle && (maneuver.m_action == 7 || maneuver.m_action == 11) != 0) {
            if (isShown && abs(angle) > cancelAngle) {
                isCancelled = 1;
                rgTrace(s_infoTrace, earlyCancel, index, angle);
                if (guidanceSwitches.m_isCancelMarked)
                    maneuver.m_isCancelled = -1;
            }
            if (!isShown && self->m_done >= 300 && abs(angle) > guidanceSwitches.m_cancelAngle / 2) {
                self->m_done = step > 200 ? step : 200;
                self->m_step = self->m_done;
            }
        }
        step = next;
        if (!isCancelled && index > maneuver.m_passed && (index > maneuver.m_index || self->m_last > step)) {
            index--;
        } else {
            maneuver.m_steps[count].m_rest = 30;
            maneuver.m_steps[count].m_turns = turns;
            maneuver.m_steps[count].m_distance = maneuver.m_startLength + step;
            if (isEnd)
                maneuver.m_steps[count].m_distance = maneuver.m_distance + step;
            if (count == 0)
                maneuver.m_steps[count].m_length = step;
            else
                maneuver.m_steps[count].m_length = maneuver.m_steps[count].m_distance - maneuver.m_steps[count - 1].m_distance;
            maneuver.m_stepCount++;
            if (index > 0 && self->m_isSpeedChecked && hasLeftTurn(self, index - 1)) {
                isRepeated = 1;
                goto again;
            }
            goto finished;
        }
        checkAhead(self, &maneuver, index);
        isForced = isTunnelAt(self->m_route, index);
        isTunnel |= isForced;
        state = checkStep(self, index, isForced, &maneuver, step);
        if (state == 1)
            goto limited;
        if (state == 2) {
            isRepeated = 1;
            goto again;
        }
        if ((!isShown && isForced) != 0 && self->m_done <= step) {
            setShownDistance(self, request, &maneuver, &count, &turns, isLate, step, 15);
            isShown = 1;
        }
        self->m_limit = step;
        flags = 0;
        isBeforeEnd = 0;
        if (hasFlag(maneuverFlags(&maneuver), 16))
            flags = 2;
        int isHeld = isEnd != 0;
        isBefore = !isEntryPassed;
        if (isHeld & isBefore)
            isBeforeEnd = 1;
        error = readCrossing(self->m_reader, self->m_route, &self->m_crossing, self->m_open, s_position, index, index - maneuver.m_passed, 0, isBeforeEnd, 2, flags);
        if (error < 0) {
            rgTrace(s_errorTrace, crossingFailed);
            return error;
        }
        angle += self->m_crossing.m_turn;
        int isPositive = isBefore > 0;
        int isOpen = !isPositive;
        if ((!isEnd || isOpen) != 0 && self->m_crossing.m_newShort > 0) {
            rgTrace(s_warnTrace, newShortPositive);
            return -11;
        }
        if (!isCut || maneuver.m_combination > 1) {
            if (maneuver.m_laneKind != 20)
                setLaneState(&maneuver, 0);
            else if (!isNamed(maneuver.m_vectors))
                setLaneState(&maneuver, 0);
            else if ((!isEnd || isEntryPassed) != 0)
                setLaneState(&maneuver, -1);
        }
        if ((isEnd && !isEntryPassed) != 0 && !isEntryAt(self->m_route, self->m_crossing.m_index))
            isEntryPassed = 1;
        if (self->m_crossing.m_leftTurns || self->m_crossing.m_rightTurns) {
            maneuver.m_steps[count].m_rest = 30;
            maneuver.m_steps[count].m_turns = turns;
            maneuver.m_steps[count].m_distance = maneuver.m_startLength + step;
            if (isEnd)
                maneuver.m_steps[count].m_distance = maneuver.m_distance + step;
            if (count == 0)
                maneuver.m_steps[count].m_length = step;
            else
                maneuver.m_steps[count].m_length = maneuver.m_steps[count].m_distance - maneuver.m_steps[count - 1].m_distance;
            maneuver.m_stepCount++;
            count++;
            if (count >= 50) {
                rgTrace(s_warnTrace, tooManySteps);
                return -11;
            }
            if (!isTurn && maneuver.m_action == 17) {
                for (short i = 0; i < self->m_crossing.m_leftTurns + self->m_crossing.m_rightTurns; i++) {
                    if (abs(*armAt(self->m_arms, i)) <= 30)
                        isTurn = 1;
                }
                if (isForced && ((maneuver.m_turnKind == 1 && self->m_crossing.m_leftTurns) || (maneuver.m_turnKind == 2 && self->m_crossing.m_rightTurns)))
                    isTurn = 1;
            }
            maneuver.m_steps[count].m_gap = 50;
            if (isEnd) {
                if (isEntryPassed || self->m_crossing.m_leftSides || self->m_crossing.m_rightSides) {
                    if (turns == 0) {
                        turns = 1;
                        isShown = 1;
                    }
                    turns++;
                    if (maneuver.m_firstTurn < 0)
                        maneuver.m_firstTurn = count;
                }
            } else if (isTurn) {
                if ((maneuver.m_turnKind == 1 && self->m_crossing.m_leftTurns) || (maneuver.m_turnKind == 2 && self->m_crossing.m_rightTurns)) {
                    if (turns == 0) {
                        turns = 1;
                        isShown = 1;
                    }
                    turns++;
                    if (maneuver.m_firstTurn < 0)
                        maneuver.m_firstTurn = count;
                }
            } else if (isSide) {
                if ((maneuver.m_turnKind == 1 && self->m_crossing.m_leftSides) || (maneuver.m_turnKind == 2 && self->m_crossing.m_rightSides)) {
                    if (isShown && maneuver.m_combination == 23 && step >= self->m_last && step < self->m_first) {
                        self->m_first = step - 80;
                        if (self->m_first < self->m_last)
                            self->m_first = self->m_last + 1;
                        isCut = 1;
                    }
                    if (turns == 0) {
                        turns = 1;
                        isShown = 1;
                    }
                    turns++;
                    if (maneuver.m_firstTurn < 0)
                        maneuver.m_firstTurn = count;
                }
            }
            if (!(sides >> 28)) {
                sides <<= 4;
                if (self->m_crossing.m_leftSides)
                    sides |= 1;
                if (self->m_crossing.m_rightSides)
                    sides |= 2;
                if (self->m_crossing.m_leftSides != self->m_crossing.m_leftTurns)
                    sides |= 4;
                if (self->m_crossing.m_rightSides != self->m_crossing.m_rightTurns)
                    sides |= 8;
            }
            maneuver.m_steps[count].m_sides = sides;
            if (self->m_isSpeedChecked && hasLeftTurn(self, index)) {
                isRepeated = 1;
                goto again;
            }
        }
        checkAhead(self, &maneuver, index);
        isForced = self->m_crossing.m_isTunnelStart || self->m_crossing.m_isTunnelLeft || self->m_crossing.m_isTunnelRight || self->m_crossing.m_isLeftOpen || self->m_crossing.m_isRightOpen;
        isTunnel |= isForced;
        state = checkStep(self, index, isForced, &maneuver, step);
        if (state == 1)
            goto limited;
        if (state == 2) {
            isRepeated = 1;
            goto again;
        }
        if (maneuver.m_startFlags.m_kind == 0) {
            if (roadKindOf(self->m_route, index) > 0 && roadClassOf(self->m_route, index) > 3 && maneuver.m_isAhead && ((maneuver.m_action == 11 || maneuver.m_action == 7) != 0 || previousAction)) {
                maneuver.m_isAhead = 0;
                if (!isCut)
                    self->m_last = step;
            }
        }
        if (maneuver.m_startFlags.m_kind == 0 && roadKindOf(self->m_route, index) > 0 && roadClassOf(self->m_route, index) > (int)road.m_class && roadClassOf(self->m_route, index) > 4 && !isShown) {
            if (maneuver.m_action == 11)
                maneuver.m_action = 5;
            road.m_class = roadClassOf(self->m_route, index);
            road.m_kind = roadKindOf(self->m_route, index);
            goto again;
        }
        rest = 0;
        if (index > self->m_crossing.m_index) {
            isTunnel = 1;
            if (isShown && step >= self->m_last && step < self->m_first) {
                self->m_first = step - 15;
                if (self->m_first <= self->m_last)
                    self->m_first = self->m_last + 1;
                isCut = 1;
            }
            while (index > self->m_crossing.m_index) {
                length = segmentLength(self->m_route, index);
                index--;
                rest += length;
                step += length;
                checkAhead(self, &maneuver, index);
                state = checkStep(self, index, 1, &maneuver, step);
                if (state == 1)
                    goto limited;
                if (state == 2) {
                    isRepeated = 1;
                    goto again;
                }
            }
        }
        length = segmentLength(self->m_route, index);
        maneuver.m_steps[count].m_gap += rest;
    }
limited:
    maneuver.m_steps[count].m_rest = 30;
    maneuver.m_steps[count].m_turns = turns;
    maneuver.m_steps[count].m_distance = maneuver.m_startLength + self->m_limit;
    if (isEnd)
        maneuver.m_steps[count].m_distance = maneuver.m_distance + self->m_limit;
    if (count == 0)
        maneuver.m_steps[count].m_length = self->m_limit;
    else
        maneuver.m_steps[count].m_length = maneuver.m_steps[count].m_distance - maneuver.m_steps[count - 1].m_distance;
    maneuver.m_stepCount++;
finished:
    maneuver.m_stepDistance = maneuver.m_distance + self->m_step;
    maneuver.m_firstDistance = maneuver.m_distance + self->m_first;
    maneuver.m_lastDistance = maneuver.m_distance + self->m_last;
    maneuver.m_nextDistance = maneuver.m_distance + self->m_next;
    maneuver.m_earlyDistance = noDistance;
    if (self->m_early) {
        if (self->m_early > self->m_last + self->m_next) {
            maneuver.m_earlyDistance = maneuver.m_distance + self->m_early;
        } else {
            maneuver.m_earlyDistance = maneuver.m_distance + self->m_last + self->m_next;
            if (road.m_class == 4)
                maneuver.m_earlyDistance = maneuver.m_distance + self->m_next + 200;
        }
    }
    if (self->m_early && self->m_early > self->m_last + self->m_next)
        maneuver.m_earlyDistance = maneuver.m_distance + self->m_early;
    distance = maneuver.m_steps[maneuver.m_stepCount - 1].m_distance;
    if (distance < maneuver.m_firstDistance) {
        maneuver.m_firstDistance = distance;
        maneuver.m_isFirstCut = 1;
    }
    if (distance < maneuver.m_lastDistance) {
        maneuver.m_lastDistance = distance;
        maneuver.m_isLastCut = 1;
    }
    if (!isCut && maneuver.m_combination == 23) {
        maneuver.m_firstDistance -= 80;
        if (maneuver.m_firstDistance < maneuver.m_lastDistance)
            maneuver.m_firstDistance = maneuver.m_lastDistance;
    }
    maneuver.m_followTurns = maneuver.m_steps[maneuver.m_stepCount - 1].m_turns;
    maneuver.m_followDistance = distance - maneuver.m_distance;
done:
    copyManeuver(result, &maneuver);
    return 0;
}
