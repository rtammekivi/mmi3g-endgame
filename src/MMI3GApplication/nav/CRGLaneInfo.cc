/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8SLaneSetC1ERKS_=0x082e8988 _ZN8SLaneSetaSERKS_=0x082e8a38 _ZN8SLaneSetD1Ev=0x082bc3ac _ZN8SLaneSetC1Ev=0x082bc598 */
struct SLaneSet {
    SLaneSet();
    SLaneSet(const SLaneSet &other);
    ~SLaneSet();
    SLaneSet &operator=(const SLaneSet &other);
    int m_0;
    unsigned char m_4;
    unsigned char m_index;
    int m_lanes[35];
};

struct SLane {
    int m_way;
    unsigned char m_4;
    unsigned char m_index;
};

struct SRouteLane {
    unsigned int m_0 : 20;
    unsigned int m_mark : 4;
    unsigned int m_24 : 8;
    int m_4;
    char m_directions[4];
};

struct CRGWgtLaneInfo {
    int m_0;
    SLaneSet m_sets[16];
    char m_944[4];
    int m_error;
};

struct SLaneCounts {
    char m_0[460];
    short m_total;
    short m_shown;
};

struct SLaneChoice {
    char m_0[2384];
    char m_lanes[240];
    bool m_isSecond;
    char m_a41[3];
    char m_nextLanes[4];
};

struct SLaneConfig {
    int m_0;
    int m_4;
    int m_mode;
};


extern const SLaneConfig s_laneConfig __asm__("d_098749e8");

unsigned int setCount(const CRGWgtLaneInfo *self) __asm__("FUN_082e74f8");
int isSetUsed(const SLaneSet *set) __asm__("FUN_082e8b74");
SLaneSet copySet(const CRGWgtLaneInfo *self, unsigned int index) __asm__("FUN_082e89bc");
SLaneSet &setAt(CRGWgtLaneInfo *self, unsigned int index) __asm__("FUN_082e8878");
int isInterrupted(const CRGWgtLaneInfo *self) __asm__("FUN_082e74dc");
void resetLaneInfo(CRGWgtLaneInfo *self) __asm__("FUN_082e86f0");
void addSet(CRGWgtLaneInfo *self, const SLaneSet *set) __asm__("FUN_082e8a78");
int connectLanes(CRGWgtLaneInfo *self, void *way, int direction, void *next) __asm__("FUN_082e8ec4");
int hasLanes(void *way) __asm__("FUN_08286702");
int isWayEmpty(void *way) __asm__("FUN_08286cf0");
void *lanesOf(void *way) __asm__("FUN_082e72de");
SRouteLane *laneOf(void *way, unsigned int index) __asm__("FUN_082e72f0");
unsigned int laneCount(void *lanes) __asm__("FUN_08286a0c");
int readSet(void *way, unsigned char index, int direction, SLaneSet *set) __asm__("FUN_0829b8c8");
unsigned int listCount(const void *lanes) __asm__("FUN_082bc3f0");
SLane *listAt(void *lanes, unsigned int index) __asm__("FUN_082e8b40");
int wayId(void *way) __asm__("FUN_082866f2");
int hasDirection(const void *directions, int direction) __asm__("FUN_082e81ec");
void markLane(SRouteLane *lane, int direction) __asm__("FUN_08287014");
unsigned int countLanes(const void *lanes, int (*isCounted)(const void *lane)) __asm__("FUN_08286bdc");
int isFirstDirectionOnly(const void *lane) __asm__("FUN_08287078");
int isSecondDirectionOnly(const void *lane) __asm__("FUN_0828709c");

int areLanesHidden(const SLaneCounts *counts) __asm__("FUN_082e7284");
int areLanesShown(const SLaneCounts *counts) __asm__("FUN_082e72a0");
void markDirections(void *self, void *way) __asm__("FUN_082e8204");
void swapSets(CRGWgtLaneInfo *self, unsigned int first, unsigned int second) __asm__("FUN_082e8ab4");
int unusedSetCount(const CRGWgtLaneInfo *self) __asm__("FUN_082e8b8c");
void mirrorSets(CRGWgtLaneInfo *self, void *way, int direction) __asm__("FUN_082e8bfc");
int readSets(CRGWgtLaneInfo *self, void *way, int direction) __asm__("FUN_082e8cc0");
int calculateLanes(CRGWgtLaneInfo *self, void *way, int direction, void *next) __asm__("FUN_082e91a0");
void exchangeSets(CRGWgtLaneInfo *self, int first, int second) __asm__("FUN_082e9270");
int hasMoreLanes(const SLaneChoice *choice) __asm__("FUN_082e938c");
int isBlocked(const CRGWgtLaneInfo *self) __asm__("FUN_082ef130");

int areLanesHidden(const SLaneCounts *counts)
{
    return (unsigned int)counts->m_shown < (unsigned int)counts->m_total;
}

int areLanesShown(const SLaneCounts *counts)
{
    return (unsigned short)counts->m_shown == (unsigned short)counts->m_total;
}

void markDirections(void *self, void *way)
{
    for (unsigned int i = 0; i < laneCount(lanesOf(way)); i++) {
        SRouteLane *lane = laneOf(way, i);
        lane->m_mark = 0;
        if (hasDirection(lane->m_directions, 1)) {
            if (s_laneConfig.m_mode == 2) {
                if (hasDirection(lane->m_directions, 2))
                    markLane(lane, 2);
                else if (hasDirection(lane->m_directions, 4))
                    markLane(lane, 128);
                else
                    markLane(lane, 1);
            } else
                lane->m_mark = 1;
        }
    }
}

void swapSets(CRGWgtLaneInfo *self, unsigned int first, unsigned int second)
{
    SLaneSet set(setAt(self, first));
    setAt(self, first) = setAt(self, second);
    setAt(self, first).m_index = first;
    setAt(self, second) = set;
    setAt(self, second).m_index = second;
}

int unusedSetCount(const CRGWgtLaneInfo *self)
{
    int count = 0;
    for (unsigned int i = 0; i < setCount(self); i++) {
        int isUnused = isSetUsed(&copySet(self, i)) ^ 1;
        if (isUnused)
            count++;
    }
    return count;
}

void mirrorSets(CRGWgtLaneInfo *self, void *way, int direction)
{
    if (~direction & 1) {
        for (unsigned int i = 0; i < setCount(self); i++) {
            SLaneSet &set = setAt(self, i);
            for (unsigned int j = 0; j < listCount(set.m_lanes); j++) {
                if (listAt(set.m_lanes, j)->m_way == wayId(way)) {
                    int count = laneCount(lanesOf(way));
                    count = count - listAt(set.m_lanes, j)->m_index - 1;
                    listAt(set.m_lanes, j)->m_index = count;
                }
            }
        }
    }
}

int readSets(CRGWgtLaneInfo *self, void *way, int direction)
{
    if (hasLanes(way)) {
        SLaneSet set;
        for (unsigned int i = 0; i < laneCount(lanesOf(way)); i++) {
            if (readSet(way, i, direction & 1, &set))
                return 0;
            addSet(self, &set);
        }
    }
    return 1;
}

int calculateLanes(CRGWgtLaneInfo *self, void *way, int direction, void *next)
{
    resetLaneInfo(self);
    if (isWayEmpty(way))
        return 1;
    if (!readSets(self, way, direction)) {
        self->m_error = 1;
        return 0;
    }
    unsigned int unused = unusedSetCount(self);
    if (unused == laneCount(lanesOf(way)))
        return 1;
    if (unused != 0 || laneCount(lanesOf(way)) != laneCount(lanesOf(next))) {
        self->m_error = 3;
        return 0;
    }
    if (!connectLanes(self, way, direction, next)) {
        self->m_error = 2;
        return 0;
    }
    return 1;
}

void exchangeSets(CRGWgtLaneInfo *self, int first, int second)
{
    if (first != second) {
        SLaneSet set(self->m_sets[first]);
        self->m_sets[first] = self->m_sets[second];
        self->m_sets[second] = set;
    }
}

int hasMoreLanes(const SLaneChoice *choice)
{
    unsigned int count;
    int isFirst = !choice->m_isSecond;
    if (isFirst & 1)
        count = countLanes(choice->m_lanes, isSecondDirectionOnly);
    else
        count = countLanes(choice->m_lanes, isFirstDirectionOnly);
    return count > countLanes(choice->m_nextLanes, isFirstDirectionOnly);
}

int isBlocked(const CRGWgtLaneInfo *self)
{
    int isBlocked = 0;
    if (isInterrupted(self)) {
        if (self->m_error)
            isBlocked = 1;
    }
    return isBlocked;
}
