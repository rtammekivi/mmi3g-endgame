/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct SLaneChoice {
    char m_0[2384];
    char m_lanes[240];
    unsigned char m_direction;
    char m_a41[3];
    char m_nextLanes[240];
    int m_nextDirection;
    int m_index;
};

extern int s_infoTrace[] __asm__("d_09cb7b44");

extern const char zflaneFindingNewlanesGoneBackUntilStartOfLaneinfos[] __asm__("s_0947bd74");
extern const char zflaneNoConnetionByLaneOutlineCtwidLu[] __asm__("s_0947bdb4");
extern const char zflaneFindingNewlanesGoneBackUntilFowChanges[] __asm__("s_0947bde4");
extern const char zflaneFindingNewlanesGoneBackUntilLanenrIncrementsTwid[] __asm__("s_0947be1c");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
int isWayEmpty(const void *way) __asm__("FUN_08286cf0");
int isBlocked(const SLaneChoice *choice) __asm__("FUN_082ef130");
int wayId(const void *way) __asm__("FUN_082866f2");
int assignWay(void *to, const void *from) __asm__("FUN_0829dac0");
int wayAt(void *route, int index) __asm__("FUN_08298b18");
void setFirstWay(void *lanes, int index, int way) __asm__("FUN_082869c6");
int roadKindOf(void *route, int index) __asm__("FUN_08298804");
int roadClassOf(void *route, int index) __asm__("FUN_08298750");
void reverseWay(void *way) __asm__("FUN_08286c84");
int hasMoreLanes(const SLaneChoice *choice) __asm__("FUN_082e938c");

int isLaneStart(void *const self, SLaneChoice *const choice, void *const route, int *const index, void *const way) __asm__("FUN_082ef168");

int isLaneStart(void *const self, SLaneChoice *const choice, void *const route, int *const index, void *const way)
{
    if (isWayEmpty(choice->m_lanes)) {
        rgTrace(s_infoTrace, zflaneFindingNewlanesGoneBackUntilStartOfLaneinfos);
        assignWay(choice->m_lanes, choice->m_nextLanes);
        return 1;
    }
    if (isBlocked(choice)) {
        rgTrace(s_infoTrace, zflaneNoConnetionByLaneOutlineCtwidLu, wayId(choice->m_lanes));
        assignWay(choice->m_lanes, choice->m_nextLanes);
        int next = *index + 1;
        setFirstWay(way, next, wayAt(route, next));
        return 1;
    }
    if (roadKindOf(route, *index) != roadKindOf(route, choice->m_index)
        && (roadClassOf(route, choice->m_index) <= 2 || roadKindOf(route, choice->m_index) <= 0 || roadKindOf(route, *index) <= 0)) {
        rgTrace(s_infoTrace, zflaneFindingNewlanesGoneBackUntilFowChanges);
        if ((choice->m_direction ^ 1) & 1)
            reverseWay(choice->m_lanes);
        return 1;
    }
    if (hasMoreLanes(choice)) {
        rgTrace(s_infoTrace, zflaneFindingNewlanesGoneBackUntilLanenrIncrementsTwid, choice->m_nextDirection);
        assignWay(choice->m_lanes, choice->m_nextLanes);
        int next = *index + 1;
        setFirstWay(way, next, wayAt(route, next));
        return 1;
    }
    return 0;
}
