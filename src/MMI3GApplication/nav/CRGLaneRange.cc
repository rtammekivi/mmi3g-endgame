/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct SLaneManeuver {
    char m_0[2384];
    char m_lanes[4];
};

struct CRGLaneRange {
    int m_0;
    int m_4;
    char m_lanes[4];
};


extern int s_infoTrace[] __asm__("d_09cb7b44");

extern const char zflaneDContinuingLanes[] __asm__("s_0947be84");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
int laneCount(const void *lanes) __asm__("FUN_082ef842");
const signed char *laneAt(const void *lanes, unsigned int index) __asm__("FUN_082ef8e0");
int countLanes(const void *lanes, int (*isCounted)(const void *lane)) __asm__("FUN_08286bdc");
int isFirstDirectionOnly(const void *lane) __asm__("FUN_08287078");

int laneRange(const void *lanes, int *last, int *first) __asm__("FUN_082ef8f4");
void continuingLanes(CRGLaneRange *self, SLaneManeuver *maneuver, int *last, int *first) __asm__("FUN_082ef964");

int laneRange(const void *lanes, int *last, int *first)
{
    *last = 0;
    *first = laneCount(lanes);
    int count = 0;
    for (unsigned int i = 0; i < laneCount(lanes); i++) {
        int lane = *laneAt(lanes, i);
        if (lane >= 0) {
            count++;
            if (lane < *first)
                *first = lane;
            if (lane > *last)
                *last = lane;
        }
    }
    return count;
}

void continuingLanes(CRGLaneRange *self, SLaneManeuver *maneuver, int *last, int *first)
{
    const char *maneuverLanes = maneuver->m_lanes;
    const char *lanes = self->m_lanes;
    int count = laneRange(lanes, last, first);
    int straight = countLanes(maneuverLanes, isFirstDirectionOnly);
    if ((straight != 0 && straight != count) != 0) {
        rgTrace(s_infoTrace, zflaneDContinuingLanes, count);
        *first = 0;
        *last = laneCount(lanes);
    }
}
