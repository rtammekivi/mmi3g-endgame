/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 _ZN8SHeadingC1Ev=0x0828af44 _ZN8SWayTreeC1Ev=0x082951a4 _ZN8SWayTreeD1Ev=0x0829475c _ZN8SLaneRefC1Ev=0x082bc1c0 _ZN15SLaneConnectionC1Ev=0x082bc598 _ZN15SLaneConnectionD1Ev=0x082bc3ac */
extern "C" void *memcpy(void *to, const void *from, unsigned int size);
struct SHeading {
    SHeading();
    int m_0[14];
};
struct SWayTree {
    SWayTree();
    ~SWayTree();
    int m_0[170];
};
struct SLaneRef {
    SLaneRef();
    int m_way;
    char m_isBackward;
    char m_lane;
};
struct SLaneConnection {
    SLaneConnection();
    ~SLaneConnection();
    char m_0[8];
    char m_targets[136];
    int m_kind;
};

void clearConnections(void *self) __asm__("FUN_082e86f0");
int isRoadWay() __asm__("FUN_08295a54");
int readPolarTree(int way, SHeading *heading, SWayTree *tree, int (*filter)()) __asm__("FUN_08294414");
int isTreeEmpty(const SWayTree *tree) __asm__("FUN_08294828");
unsigned int treeSize(const SWayTree *tree) __asm__("FUN_082e8df8");
SHeading *treeWayAt(const SWayTree *tree, unsigned int index) __asm__("FUN_082947d2");
int treeWayId(const SHeading *way) __asm__("FUN_082943ec");
int wayId(const void *way) __asm__("FUN_082866f2");
int isDriveable(const SHeading *way) __asm__("FUN_0828afa8");
void addTreeWay(SWayTree *tree, const SHeading *way) __asm__("FUN_082947ec");
int isHeadingValid(const SHeading *heading) __asm__("FUN_08289a7c");
int drivingSide(const SHeading *heading) __asm__("FUN_082e86c8");
void *lanesOf(void *way) __asm__("FUN_082e72de");
unsigned int laneCount(void *lanes) __asm__("FUN_08286a0c");
void addTarget(void *targets, const SLaneRef *lane) __asm__("FUN_082bc2dc");
void addConnection(void *self, const SLaneConnection *connection) __asm__("FUN_082e8a78");

int connectLanes(void *self, void *way, int from, void *next) __asm__("FUN_082e8ec4");

int connectLanes(void *self, void *way, int from, void *next)
{
    SWayTree tree;
    SHeading own;
    clearConnections(self);
    if (readPolarTree(from, &own, &tree, isRoadWay))
        return 0;
    if (isTreeEmpty(&tree))
        return 0;
    SHeading found;
    SWayTree others;
    unsigned int i;
    for (i = 0; i < treeSize(&tree); i++) {
        if (treeWayId(treeWayAt(&tree, i)) == wayId(next))
            found = *treeWayAt(&tree, i);
        else if (isDriveable(treeWayAt(&tree, i)))
            addTreeWay(&others, treeWayAt(&tree, i));
    }
    if (!isHeadingValid(&found) && isTreeEmpty(&others))
        return 0;
    int isReversed = 0;
    if (isHeadingValid(&found)) {
        if (drivingSide(&found) != drivingSide(&own))
            isReversed = 1;
    } else if (treeSize(&others) == 1) {
        if (drivingSide(treeWayAt(&others, 0)) != drivingSide(&own))
            isReversed = 1;
    }
    for (i = 0; i < laneCount(lanesOf(way)); i++) {
        SLaneRef first;
        SLaneRef second;
        first.m_way = from & ~0x8001;
        first.m_isBackward = from & 1;
        first.m_lane = isReversed ? laneCount(lanesOf(next)) - i - 1 : i;
        second.m_way = wayId(next);
        second.m_isBackward = !isReversed ? from & 1 : !(from & 1);
        second.m_lane = i;
        SLaneConnection connection;
        connection.m_kind = 0;
        memcpy(&connection, &first, 6);
        addTarget(connection.m_targets, &second);
        addConnection(self, &connection);
    }
    return 1;
}
