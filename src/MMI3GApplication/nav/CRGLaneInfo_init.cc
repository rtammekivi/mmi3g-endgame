/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct SLaneArm {
    unsigned int m_kind : 12;
    char m_4[8];
    int m_c;
    int m_10;
    short m_14;
    char m_16[2];
    int m_isEmpty;
};

struct SAudiDescriptor {
    char m_symbol;
    char m_direction;
    char m_arms[40] __attribute__((aligned(4)));
    int m_hasDirection;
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


extern int s_infoTrace[] __asm__("d_09cb7b44");

extern const char zflaneDbErr2[] __asm__("s_0947b530");
extern const char zflaneNoLaneInfos[] __asm__("s_0947b540");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
void initLaneArm(SLaneArm *arm) __asm__("FUN_08286f6c");
void initArms(char *arms) __asm__("FUN_082eb854");
void mirrorSets(SLaneChoice *choice, void *way, int direction) __asm__("FUN_082e8bfc");
void reverseWay(void *way) __asm__("FUN_08286c84");
void reverseSets(SLaneChoice *choice) __asm__("FUN_082e94b8");
int readWay(void *way, int id) __asm__("FUN_08286900");
int isWayEmpty(void *way) __asm__("FUN_08286cf0");
int wayAt(void *route, int index) __asm__("FUN_08298b18");
void setFirstWay(void *lanes, int index, int way) __asm__("FUN_082869c6");
void setLastWay(void *lanes, int index, int way) __asm__("FUN_082869de");

void initNextLaneArm(SLaneArm *const arm) __asm__("FUN_082e7204");
int readLanes(SLaneChoice *choice, void *route) __asm__("FUN_082e93ec");
void mirrorLanes(SLaneChoice *choice) __asm__("FUN_082e9504");
void initAudiDescriptor(SAudiDescriptor *const descriptor) __asm__("FUN_082eb878");

void initNextLaneArm(SLaneArm *const arm)
{
    initLaneArm(arm);
    arm->m_c = 0;
    arm->m_14 = 7;
    arm->m_10 = 0;
    arm->m_isEmpty = 0;
    arm->m_kind = 1;
}

int readLanes(SLaneChoice *choice, void *route)
{
    if (!readWay(choice->m_lanes, choice->m_direction & 0xffff7ffe)) {
        rgTrace(s_infoTrace, zflaneDbErr2);
        return 0;
    }
    if (isWayEmpty(choice->m_lanes)) {
        rgTrace(s_infoTrace, zflaneNoLaneInfos);
        return 1;
    }
    if (choice->m_maneuver) {
        int index = choice->m_maneuver->m_passed;
        setFirstWay(choice->m_lanes, index, wayAt(route, index));
        int end = choice->m_maneuver->m_endIndex;
        setLastWay(choice->m_lanes, end, wayAt(route, end));
    }
    return 2;
}

void mirrorLanes(SLaneChoice *choice)
{
    mirrorSets(choice, choice->m_nextLanes, choice->m_nextDirection);
    int bit = *(char *)&choice->m_direction & 1;
    if (!bit) {
        reverseWay(choice->m_lanes);
        reverseSets(choice);
    }
}

void initAudiDescriptor(SAudiDescriptor *const descriptor)
{
    descriptor->m_symbol = 0;
    descriptor->m_direction = 0;
    initArms(descriptor->m_arms);
    descriptor->m_hasDirection = 0;
}
