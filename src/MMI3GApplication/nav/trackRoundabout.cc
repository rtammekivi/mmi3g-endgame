/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN6SPointC1ERKS_=0x082c30bc _ZN8SHeadingC1Ev=0x0828af44 _ZN8SWayTreeC1Ev=0x082951a4 _ZN8SWayTreeD1Ev=0x0829475c */
extern const char x0947bb54[] __asm__("s_0947bb54");
extern const char x0947bb18[] __asm__("s_0947bb18");
extern const char x0947bb8c[] __asm__("s_0947bb8c");
extern const char x0947bbb4[] __asm__("s_0947bbb4");
struct SPoint {
    SPoint();
    SPoint(const SPoint &other);
    int m_x;
    int m_y;
    int m_8;
};
struct SWayRef {
    int *m_way;
};
struct SRoundaboutStart {
    SPoint m_point;
    int m_way;
};
struct SHeading {
    SHeading();
    int m_0[14];
};
struct SWayTree {
    SWayTree();
    ~SWayTree();
    int m_0[170];
};
struct SRoundaboutExit;
struct CRGRoundabout {
    const void *m_table;
    char m_points[1220];
    char m_ways[4];
};

extern int s_warnTrace[] __asm__("d_09cb7b54");
extern int s_treeTrace[] __asm__("d_09cb7b84");
extern const char s_roundaboutTable[] __asm__("d_094685a4");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
void createPoints(CRGRoundabout *self) __asm__("FUN_082ee12c");
void createWays(void *ways) __asm__("FUN_082edfb8");
void copyPosition(int *to, const int *from) __asm__("FUN_082c2ecc");
int positionKind(const int *position) __asm__("FUN_082cc494");
void resetRoundabout(CRGRoundabout *const self, SRoundaboutExit *const maneuver, int from) __asm__("FUN_082edecc");
void addRoundaboutPoint(void *points, const SPoint *point) __asm__("FUN_082eddec");
int wayIdOf(const int *position) __asm__("FUN_082cc458");
void addRoundaboutWay(void *ways, const int *way) __asm__("FUN_082ede24");
int isRoundaboutWay() __asm__("FUN_0829ba9c");
int readPolarTree(int way, SHeading *heading, SWayTree *tree, int (*filter)()) __asm__("FUN_08294414");
unsigned int treeSize(const SWayTree *tree) __asm__("FUN_082947be");
const int *treeWayAt(const SWayTree *tree, unsigned int index) __asm__("FUN_082947d2");
int treeWayId(const int *way) __asm__("FUN_082943ec");
int isSameWay(int *way, void *other) __asm__("FUN_082eddd4");
int findRoundaboutWay(void *ways, void *way, int (*compare)(int *way, void *other), unsigned int start) __asm__("FUN_082ee004");
int wayOf(const int *heading) __asm__("FUN_0828af6c");
unsigned int pointCount(const CRGRoundabout *self) __asm__("FUN_082edeb4");
const int *wayAt(void *ways, unsigned int index) __asm__("FUN_082ede4c");
unsigned int wayCapacity(const void *ways) __asm__("FUN_082ede62");
const char *headingStart(const SHeading *heading) __asm__("FUN_082943dc");

void trackRoundabout(CRGRoundabout *const self, SRoundaboutExit *const maneuver, SRoundaboutStart *start, int from) __asm__("FUN_082ee14c");

static inline void createRoundabout(CRGRoundabout *self)
{
    createPoints(self);
    self->m_table = s_roundaboutTable;
    createWays(self->m_ways);
}

void trackRoundabout(CRGRoundabout *const self, SRoundaboutExit *const maneuver, SRoundaboutStart *start, int from)
{
    createRoundabout(self);
    int position;
    copyPosition(&position, &start->m_way);
    bool isOnRoad = positionKind(&position) == 1;
    if (!isOnRoad) {
        resetRoundabout(self, maneuver, from);
    } else {
        int first;
        copyPosition(&first, &start->m_way);
        addRoundaboutPoint(self->m_points, &(const SPoint &)SPoint(start->m_point));
        int id = wayIdOf(&first);
        addRoundaboutWay(self->m_ways, &id);
        char direction = ((char *)first)[54]; int way = *(int *)first | (direction == 1);
        int isClosed = 0;
        while (!isClosed) {
            SHeading heading;
            SWayTree tree;
            if (readPolarTree(way, &heading, &tree, isRoundaboutWay)) {
                rgTrace(s_treeTrace, x0947bb8c, way);
                resetRoundabout(self, maneuver, from);
                return;
            }
            way = 0;
            for (unsigned int i = 0; i < treeSize(&tree); i++) {
                int next = treeWayId(treeWayAt(&tree, i));
                int index = findRoundaboutWay(self->m_ways, &next, isSameWay, 0);
                if (index == 0) {
                    isClosed = 1;
                    break;
                }
                if (index > 0) {
                    rgTrace(s_warnTrace, x0947bbb4, wayIdOf(&first), treeWayId(treeWayAt(&tree, i)));
                    resetRoundabout(self, maneuver, from);
                    break;
                }
                way = wayOf(treeWayAt(&tree, i));
                break;
            }
            if (!isClosed) {
                int last = way & ~0x8001;
                if (!last) {
                    rgTrace(s_warnTrace, x0947bb18, wayIdOf(&first), *wayAt(self->m_ways, pointCount(self) - 1));
                    resetRoundabout(self, maneuver, from);
                    return;
                }
                if (pointCount(self) >= wayCapacity(self->m_ways)) {
                    rgTrace(s_warnTrace, x0947bb54, wayIdOf(&first), *wayAt(self->m_ways, pointCount(self) - 1));
                    resetRoundabout(self, maneuver, from);
                    return;
                }
                addRoundaboutPoint(self->m_points, &(const SPoint &)SPoint(*(const SPoint *)(headingStart(&heading) + 4)));
                int lastWay = last;
                addRoundaboutWay(self->m_ways, &lastWay);
            }
        }
    }
}
