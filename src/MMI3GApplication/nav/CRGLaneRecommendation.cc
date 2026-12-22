/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN13CRGLaneChoiceC1ERKS_=0x082ef420 _ZN13CRGLaneChoiceD1Ev=0x082e8350 _ZN6CRGWayC1ERKS_=0x082a6f40 _ZN6CRGWayD1Ev=0x08286828 _ZN12CRGLaneMarksC1Ev=0x082ef7ac _ZN12CRGLaneMarksD1Ev=0x082ef7dc */
struct SLaneManeuver {
    char m_0[3252];
    int m_passed;
};
class CRGWay {
public:
    CRGWay(const CRGWay &other);
    ~CRGWay();
    CRGWay &operator=(const CRGWay &other) __asm__("FUN_0829dac0");
    void clear() __asm__("FUN_08286868");
    void reverse() __asm__("FUN_08286c84");
    int m_0[60];
};
class CRGLaneChoice {
public:
    CRGLaneChoice(const CRGLaneChoice &other);
    ~CRGLaneChoice();
    int read(void *route) __asm__("FUN_082e93ec");
    int calculate(CRGWay &way, int direction, CRGWay &next) __asm__("FUN_082e91a0");
    void mirror() __asm__("FUN_082e9504");
    char m_0[2380];
    SLaneManeuver *m_maneuver;
    CRGWay m_lanes;
    int m_direction;
    CRGWay m_nextLanes;
    int m_nextDirection;
    int m_index;
};
class CRGLaneMarks {
public:
    CRGLaneMarks();
    ~CRGLaneMarks();
    void init(CRGLaneChoice &choice) __asm__("FUN_082f01f0");
    void shift() __asm__("FUN_082ef894");
    void update(CRGLaneChoice &choice) __asm__("FUN_082f01b8");
    void finish(CRGLaneChoice choice, CRGWay &way) __asm__("FUN_082f02b0");
    int m_0[12];
};
class CRGLaneRecommendation {
public:
    virtual ~CRGLaneRecommendation();
    virtual void slot2();
    virtual void slot3();
    virtual int isStart(CRGLaneChoice *choice, void *route, int *index, CRGWay *way);
    int recommend(CRGLaneChoice *choice, void *route) __asm__("FUN_082ef494");
};

int directedWayAt(void *route, int index) __asm__("FUN_08298b58");

int CRGLaneRecommendation::recommend(CRGLaneChoice *result, void *route)
{
    CRGLaneChoice choice(*result);
    CRGWay way(result->m_lanes);
    CRGLaneMarks marks;
    choice.m_direction = directedWayAt(route, choice.m_index);
    int state = choice.read(route);
    if (state != 0) {
        if (state == 2 && (~choice.m_direction & 1))
            choice.m_lanes.reverse();
    } else {
        return 0;
    }
    choice.m_nextDirection = 0;
    choice.m_nextLanes.clear();
    marks.init(choice);
    int index = choice.m_index;
    while (index > choice.m_maneuver->m_passed) {
        choice.m_nextDirection = choice.m_direction;
        choice.m_nextLanes = choice.m_lanes;
        index--;
        choice.m_direction = directedWayAt(route, index);
        if (!choice.read(route))
            return 0;
        choice.calculate(choice.m_lanes, choice.m_direction, choice.m_nextLanes);
        if (isStart(&choice, route, &index, &way))
            break;
        choice.mirror();
        marks.shift();
        marks.update(choice);
    }
    marks.finish(choice, way);
    result->m_lanes = way;
    return 2;
}
