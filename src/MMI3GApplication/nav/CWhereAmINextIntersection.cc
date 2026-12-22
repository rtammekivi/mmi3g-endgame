/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memcpy=0x08049910 _ZN12CAddressNameC1Ev=0x08227294 _ZN12CAddressListC1Ev=0x0820e580 _ZN12CAddressListD1Ev=0x0820e5a4 _ZN14CRoutePositionC1EPKi=0x08208230 */
#include "CWhereAmI.h"
#include "navTrace.h"

extern char whereAmIWarning[] __asm__("d_09b9e71c");
extern const char s_start[] __asm__("s_0941e194");
extern const char s_deadEnd[] __asm__("s_0941e1bc");
extern const char s_continueFailed[] __asm__("s_0941e1e8");
extern const char s_failed[] __asm__("s_0941e220");
extern const char s_found[] __asm__("s_0941e24c");
extern const char s_connectionsFailed[] __asm__("s_0941e290");
extern const char s_blockFailed[] __asm__("s_0941e2c8");
extern const char s_notFound[] __asm__("s_0941e300");

class CRoutePosition : public SSearchPoint {
public:
    CRoutePosition(const int *coordinates);
};

class CRoadFilter {
public:
    int describe(const SPositionBlock *block, CAddressName *address, CAddressList *list) __asm__("FUN_082270cc");
    unsigned nextSegment() const __asm__("FUN_08226b38");

private:
    int m_data[8];
};

int readBlock(unsigned segment, int direction, SPositionBlock *block) __asm__("FUN_082731d4");
int readConnections(const SPositionBlock *block, SCandidateList *connections, int types, int maximum)
    __asm__("FUN_08270710");
int readAllConnections(const SPositionBlock *block, SCandidateList *connections, int types, int maximum)
    __asm__("FUN_0827072c");

class CIntersectionFinder {
public:
    void findNextIntersection(unsigned segment, char direction, int mode, CVicinityDescription &vicinity)
        __asm__("FUN_0820f4ec");

private:
    void find(const SCandidate *candidate, CAddressName *address) __asm__("FUN_0820ed60");
    void filter(int mode, SCandidateList *list) __asm__("FUN_0820f414");
    void removeTurned(int mode, SCandidateList *list) __asm__("FUN_0820ee18");
    void removeDeadEnds(int mode, SCandidateList *list) __asm__("FUN_0820f060");

    int m_0[1562];
    short m_maximum;
    CRoadFilter m_filter;
};

inline int isInRange(int distance, int steps)
{
    return (distance < 50000) & (steps < 4000);
}

inline unsigned directedSegment(unsigned segment, char direction)
{
    return segment | (direction == 1);
}

void CIntersectionFinder::findNextIntersection(const unsigned start, const char startDirection, const int mode,
                                               CVicinityDescription &vicinity)
{
    navTrace(whereAmIInfo, s_start, directedSegment(start, startDirection));
    SPositionBlock block;
    SCandidateList list;
    CAddressName address;
    CAddressName name;
    CAddressList addresses;
    unsigned segment = start;
    char direction = startDirection;
    int isRunning = 1;
    int isFound = 1;
    int distance = 0;
    int steps = 0;
    while (isRunning && isInRange(distance, steps)) {
        if (readBlock(segment, direction, &block)) {
            navTrace(whereAmIWarning, s_blockFailed);
            isFound = 0;
            break;
        }
        steps++;
        distance += block.m_candidate.m_20[6];
        if (readConnections(&block, &list, m_maximum, 1)) {
            navTrace(whereAmIWarning, s_connectionsFailed);
            isFound = 0;
            break;
        }
        filter(mode, &list);
        if (list.m_count == 0) {
            isFound = 0;
            navTrace(whereAmIWarning, s_deadEnd);
            isRunning = 0;
        } else if (list.m_count == 1) {
            segment = list.m_candidates[0].m_segment;
            direction = list.m_candidates[0].m_direction;
        } else if (list.m_count > 1) {
            isRunning = 0;
            find(&block.m_candidate, &name);
            if (name.isCountry())
                address = name;
            if (!m_filter.describe(&block, &address, &addresses)) {
                unsigned next = m_filter.nextSegment();
                if (next) {
                    segment = next;
                    for (int i = 0; i < list.m_count; i++) {
                        if (next == list.m_candidates[i].m_segment) {
                            direction = list.m_candidates[i].m_direction;
                            isRunning = 1;
                        }
                    }
                } else if (readAllConnections(&block, &list, block.m_candidate.m_attributes & 7, 7)) {
                    navTrace(whereAmIWarning, s_continueFailed);
                } else {
                    filter(mode, &list);
                    if (list.m_count > 1)
                        removeDeadEnds(mode, &list);
                    if (list.m_count > 1)
                        removeTurned(mode, &list);
                    if (list.m_count == 1) {
                        segment = list.m_candidates[0].m_segment;
                        direction = list.m_candidates[0].m_direction;
                        isRunning = 1;
                    }
                }
                if (!isRunning) {
                    navTrace(whereAmIWarning, s_failed);
                    isFound = 0;
                }
            }
        }
    }
    if (isFound && isInRange(distance, steps)) {
        vicinity.set(CRoutePosition(block.m_candidate.m_4), &block, distance, &address, addresses);
        navTrace(whereAmIInfo, s_found, directedSegment(segment, direction), vicinity.position()->m_x,
                 vicinity.position()->m_y, vicinity.distance());
    } else {
        navTrace(whereAmIInfo, s_notFound);
    }
}
