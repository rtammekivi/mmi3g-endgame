/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CRouteWayC1Ei=0x082cc280 _ZN11CWayVectorsC1EPv=0x08ecc730 */
#pragma interface
#include "rgTrace.h"

struct SWayInfo {
    int m_sharedCount;
    int m_wayNumber;
    int m_length;
    int m_journey;
    int m_state;
};

class CRouteWay {
public:
    CRouteWay(int way);

    SWayInfo *info() __asm__("FUN_082cc410");
    void store(int way) __asm__("FUN_082cc2c0");

    int m_0[8];
};

class CWayVectors {
public:
    CWayVectors(void *way);

    int add(void *vector) __asm__("FUN_08ece6dc");

    void *m_way;
};

extern const char s_adopt[] __asm__("s_0945df68");
extern const char s_added[] __asm__("s_0945dfcc");
extern const char s_notNeeded[] __asm__("s_0945dfe8");
extern const char s_appended[] __asm__("s_0945e01c");
extern const char s_copied[] __asm__("s_0945e030");

void *routeWay(int kind) __asm__("FUN_08ecfe04");
int wayLength(void *way) __asm__("FUN_08ecc776");
int journeyId() __asm__("FUN_08ed611c");
int countShared(void *first, void *second) __asm__("FUN_08ecd940");
void *predictedVector(unsigned short index) __asm__("FUN_082a180c");
void appendWay(void *way, void *source, int isChecked) __asm__("FUN_08ece98c");
void copyWay(void *way, void *source) __asm__("FUN_08ecc65c");
void adoptScoutWay(int source, int target, int hasPrediction) __asm__("FUN_0829d738");

static inline int areBoth(int first, int second)
{
    return first & second;
}

static inline int isEither(int first, int second)
{
    return first | second;
}

void adoptScoutWay(int source, int target, int hasPrediction)
{
    int kind = -1;
    void *sourceWay = routeWay(source);
    void *targetWay = routeWay(target);
    int sharedCount = 0;
    int length = wayLength(targetWay);
    int journey = journeyId();
    if (areBoth(sourceWay != 0, targetWay != 0))
        sharedCount = countShared(sourceWay, targetWay);
    CRouteWay sourceState(source);
    CRouteWay targetState(target);
    sourceState.info()->m_wayNumber = -1;
    sourceState.info()->m_length = length;
    sourceState.info()->m_journey = journey;
    sourceState.info()->m_state = 1;
    if (targetState.info()->m_journey == journey) {
        if (targetState.info()->m_state == 1) {
            sourceState.info()->m_sharedCount = targetState.info()->m_sharedCount < sharedCount
                ? targetState.info()->m_sharedCount : sharedCount;
            kind = 1;
        } else {
            sourceState.info()->m_sharedCount = sharedCount;
            kind = 2;
        }
    } else {
        sourceState.info()->m_sharedCount = 0;
        kind = 3;
    }
    rgTrace(&traceInfo, s_adopt, kind, sourceState.info()->m_sharedCount, sourceState.info()->m_wayNumber,
            sourceState.info()->m_length, sourceState.info()->m_journey, sourceState.info()->m_state, source, target);
    sourceState.store(target);
    if (hasPrediction) {
        unsigned short count = 0;
        CWayVectors vectors(targetWay);
        while (void *vector = predictedVector(count)) {
            vectors.add(vector);
            count++;
        }
        hasPrediction = count ? hasPrediction : 0;
        rgTrace(&traceInfo, s_added, count);
    }
    if (isEither(source == -1, !sourceWay)) {
        rgTrace(&traceInfo, s_notNeeded);
    } else if (hasPrediction) {
        appendWay(targetWay, sourceWay, 1);
        rgTrace(&traceInfo, s_appended);
    } else {
        copyWay(targetWay, sourceWay);
        rgTrace(&traceInfo, s_copied);
    }
}
