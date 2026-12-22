/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN10CRoutePlanC1Ev=0x082ef420 _ZN10CRoutePlanD1Ev=0x082e8350 */
#include "CRoutePlanDriver.h"

class CRouteLaneIndices {
public:
    void fill(const signed char &value) __asm__("FUN_082ef854");
    signed char &at(unsigned index) __asm__("FUN_082ef82e");

private:
    char m_0[20];
};

class CRouteLaneOrder {
public:
    void reset(CRoutePlan &plan) __asm__("FUN_082f01f0");

private:
    int m_0[2];
    CRouteLaneIndices m_order;
    CRouteLaneIndices m_states;
};

class CRouteLaneMarker {
public:
    void mark(CRoutePlan &plan, CRouteCorridor &corridor) __asm__("FUN_082f02b0");

private:
    void findRange(CRoutePlan &plan, int &first, int &last) __asm__("FUN_082ef964");
};

void CRouteLaneOrder::reset(CRoutePlan &plan)
{
    m_states.fill(-1);
    m_order.fill(-1);
    for (unsigned i = 0; i < plan.m_corridor.laneCount(); i++) {
        if (i < plan.m_corridor.laneCount())
            m_order.at(i) = i;
    }
}

void CRouteLaneMarker::mark(CRoutePlan &, CRouteCorridor &corridor)
{
    int first;
    int last;
    {
        CRoutePlan plan;
        findRange(plan, first, last);
    }
    if (first >= last) {
        for (int i = 0; i < (int)corridor.laneCount(); i++) {
            if (i < last) {
                corridor.lane(i).m_arrow.add(1);
                corridor.lane(i).m_arrow.add(2);
            } else if (i > first) {
                corridor.lane(i).m_arrow.add(1);
                corridor.lane(i).m_arrow.add(4);
            }
        }
    }
}
