/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
struct SLaneSet {
    int m_0[37];
};

struct SLaneSets {
    const void *m_methods;
    SLaneSet m_sets[16];
};

struct SLaneManeuver {
    char m_0[3252];
    int m_passed;
    char m_cb8[72];
    int m_endIndex;
};

struct SLaneChoice {
    char m_0[2380];
    SLaneManeuver *m_maneuver;
    char m_lanes[240];
    int m_direction;
    char m_nextLanes[240];
    int m_nextDirection;
};


extern const int s_laneSetMethods[] __asm__("d_0947b528");

void destroyWay(void *way) __asm__("FUN_08286828");
void destroySets(SLaneChoice *choice) __asm__("FUN_082e87c0");
void initLaneSet(SLaneSet *set) __asm__("FUN_082bc598");
int copySets(SLaneSets *sets, const void *from) __asm__("FUN_082ef2f0");

void destroyLaneChoice(SLaneChoice *choice) __asm__("FUN_082e8350");
void copyLaneSets(SLaneSets *sets, const void *from) __asm__("FUN_082ef338");

void destroyLaneChoice(SLaneChoice *choice)
{
    destroyWay(choice->m_nextLanes);
    destroyWay(choice->m_lanes);
    destroySets(choice);
}

void copyLaneSets(SLaneSets *sets, const void *from)
{
    sets->m_methods = s_laneSetMethods;
    SLaneSet *set = sets->m_sets;
    for (int i = 15; i != -1; i--) {
        initLaneSet(set);
        set++;
    }
    copySets(sets, from);
}
