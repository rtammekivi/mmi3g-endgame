/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct SLaneChoice {
    char m_0[2384];
    char m_lanes[240];
    int m_direction;
    char m_nextLanes[240];
    int m_nextDirection;
    int m_index;
};

extern int s_infoTrace[] __asm__("d_09cb7b44");

extern const char zflaneFindingNewlanesGoneBackUntilStartOfLaneinfos[] __asm__("s_0947bc70");
extern const char zflaneFindingNewlanesGoneBackUntilAnyGatewayDelayed[] __asm__("s_0947bcc0");
extern const char zflaneFindingNewlanesGoneBackUntilLanenrIncrementsDelayed[] __asm__("s_0947bd08");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
int isWayEmpty(const void *way) __asm__("FUN_08286cf0");
int directedWayAt(void *route, int index) __asm__("FUN_08298b58");
int assignWay(void *to, const void *from) __asm__("FUN_0829dac0");
int wayAt(void *route, int index) __asm__("FUN_08298b18");
void setFirstWay(void *lanes, int index, int way) __asm__("FUN_082869c6");
int isGatewayBetween(void *self, int from, int to) __asm__("FUN_082eee94");
int hasMoreLanes(const SLaneChoice *choice) __asm__("FUN_082e938c");

int isDelayedLaneStart(void *const self, SLaneChoice *const choice, void *const route, int *const index, void *const way) __asm__("FUN_082eef4c");

int isDelayedLaneStart(void *const self, SLaneChoice *const choice, void *const route, int *const index, void *const way)
{
    if (isWayEmpty(choice->m_lanes)) {
        rgTrace(s_infoTrace, zflaneFindingNewlanesGoneBackUntilStartOfLaneinfos, directedWayAt(route, *index + 1));
        assignWay(choice->m_lanes, choice->m_nextLanes);
        int next = *index + 1;
        setFirstWay(way, next, wayAt(route, next));
        return 1;
    }
    if (isGatewayBetween(self, choice->m_direction, directedWayAt(route, *index + 1))) {
        assignWay(choice->m_lanes, choice->m_nextLanes);
        int next = *index + 1;
        setFirstWay(way, next, wayAt(route, next));
        rgTrace(s_infoTrace, zflaneFindingNewlanesGoneBackUntilAnyGatewayDelayed, directedWayAt(route, *index + 1));
        return 1;
    }
    if (hasMoreLanes(choice)) {
        rgTrace(s_infoTrace, zflaneFindingNewlanesGoneBackUntilLanenrIncrementsDelayed, directedWayAt(route, *index + 1));
        assignWay(choice->m_lanes, choice->m_nextLanes);
        int next = *index + 1;
        setFirstWay(way, next, wayAt(route, next));
        return 1;
    }
    return 0;
}
