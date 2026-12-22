/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN6SPointC1ERKS_=0x082c30bc _ZN6SPointC1Ev=0x082c30d4 __movstrSI12_i4=0x0804d180 */
struct SPoint {
    SPoint();
    SPoint(const SPoint &point);
    int m_x;
    int m_y;
    int m_8;
};

struct STurnInfo {
    short m_angle;
    short m_turn;
    int m_distance;
    SPoint m_point;
    int m_isValid;
};

struct SVectorInfo {
    int m_0[4];
    SPoint m_point;
    int m_1c[10];
};

struct STargetDistances {
    STurnInfo m_destination;
    STurnInfo m_final;
    STurnInfo m_maneuver;
    int m_isLast;
    int m_way;
    SPoint m_position;
    int m_vectorWay;
    SVectorInfo m_vector;
};

struct SRouteState {
    int m_count;
    int m_index;
    char m_8[980];
};


extern int s_infoTrace[] __asm__("d_09cb7b44");
extern int s_debugTrace[] __asm__("d_09cb7b34");
extern const SPoint s_carPoint __asm__("d_09cafd28");
extern short s_carHeading __asm__("d_09cafd24");
extern const SPoint s_destinationPoint __asm__("d_09cb88dc");

extern const char tdaNeuerZielpunktLdLd[] __asm__("s_0946aa40");
extern const char tdaFinaldestDirabsDDirrelDDistLd[] __asm__("s_0946aa5c");
extern const char tdaNewdestWegidLdXyLdLd[] __asm__("s_0946aa88");
extern const char tdaActdestDirabsDDirrelDDistLd[] __asm__("s_0946aaac");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
int isPointEmpty(const SPoint *point) __asm__("FUN_082990e0");
void measureFrom(const SPoint *to, const SPoint *from, int *distance, short *angle) __asm__("FUN_082c31c8");
short turnBetween(short angle, short heading) __asm__("FUN_08e80cf8");
short normalizedAngle(short angle) __asm__("FUN_082c2ff8");
void *currentRoute() __asm__("FUN_0829908c");
int readDestination(void *route, SPoint *point) __asm__("FUN_08297434");
int isSamePoint(const SPoint *point, const SPoint *other) __asm__("FUN_082c3160");
int destinationWay(void *route) __asm__("FUN_082976f8");
int readRouteState(SRouteState *state) __asm__("FUN_08ed0d3c");
int updateManeuverDistance(STargetDistances *self) __asm__("FUN_082d2214");

int updateFinalDistance(STargetDistances *self) __asm__("FUN_082d2400");
int updateDestinationDistance(STargetDistances *self) __asm__("FUN_082d2568");
int updateDistances(STargetDistances *self) __asm__("FUN_082d2690");

int updateFinalDistance(STargetDistances *self)
{
    SPoint point;
    SPoint destination(s_destinationPoint);
    if (!isPointEmpty(&destination))
        point = destination;
    else
        readDestination(currentRoute(), &point);
    if (!isPointEmpty(&point)) {
        if (!isSamePoint(&point, &self->m_final.m_point)) {
            rgTrace(s_debugTrace, tdaNeuerZielpunktLdLd, point.m_x, point.m_y);
            measureFrom(&point, &s_carPoint, &self->m_final.m_distance, &self->m_final.m_angle);
            self->m_final.m_turn = turnBetween(self->m_final.m_angle, s_carHeading);
            self->m_final.m_turn = normalizedAngle(self->m_final.m_turn);
            self->m_final.m_point = SPoint(s_carPoint);
            self->m_final.m_isValid = 1;
            self->m_final.m_point = point;
        }
        measureFrom(&self->m_final.m_point, &s_carPoint, &self->m_final.m_distance, &self->m_final.m_angle);
        self->m_final.m_turn = turnBetween(self->m_final.m_angle, s_carHeading);
        self->m_final.m_turn = normalizedAngle(self->m_final.m_turn);
        self->m_final.m_isValid = 1;
    } else {
        self->m_final.m_distance = -1;
        self->m_final.m_isValid = 0;
    }
    rgTrace(s_infoTrace, tdaFinaldestDirabsDDirrelDDistLd, self->m_final.m_angle, self->m_final.m_turn, self->m_final.m_distance);
    return 0;
}

int updateDestinationDistance(STargetDistances *self)
{
    SPoint point;
    SPoint destination(s_destinationPoint);
    if (!isPointEmpty(&destination))
        point = destination;
    else
        readDestination(currentRoute(), &point);
    if (!isPointEmpty(&point)) {
        if (!isSamePoint(&point, &self->m_final.m_point)) {
            SPoint *const place = &self->m_destination.m_point;
            *place = point;
            self->m_destination.m_isValid = 0;
            rgTrace(s_infoTrace, tdaNewdestWegidLdXyLdLd, self->m_way, place->m_x, place->m_y);
        }
        measureFrom(&self->m_destination.m_point, &s_carPoint, &self->m_destination.m_distance, &self->m_destination.m_angle);
        self->m_destination.m_turn = turnBetween(self->m_destination.m_angle, s_carHeading);
        self->m_destination.m_turn = normalizedAngle(self->m_destination.m_turn);
        self->m_destination.m_isValid = 1;
    } else {
        self->m_destination.m_distance = -1;
        self->m_destination.m_isValid = 0;
    }
    rgTrace(s_infoTrace, tdaActdestDirabsDDirrelDDistLd, self->m_destination.m_angle, self->m_destination.m_turn, self->m_destination.m_distance);
    return self->m_destination.m_isValid;
}

int updateDistances(STargetDistances *self)
{
    if (isSamePoint(&self->m_position, &s_carPoint))
        return 0;
    if (self->m_way != destinationWay(currentRoute())) {
        SPoint point;
        SRouteState state;
        readRouteState(&state);
        self->m_isLast = state.m_index == state.m_count - 1;
        self->m_way = destinationWay(currentRoute());
        SPoint destination(s_destinationPoint);
        if (!isPointEmpty(&destination))
            point = destination;
        else
            readDestination(currentRoute(), &point);
        SPoint *const place = &self->m_destination.m_point;
        *place = point;
        self->m_destination.m_isValid = 0;
        rgTrace(s_infoTrace, tdaNewdestWegidLdXyLdLd, self->m_way, place->m_x, place->m_y);
    }
    int result = updateManeuverDistance(self);
    result |= updateDestinationDistance(self);
    result |= updateFinalDistance(self);
    return result != 0;
}
