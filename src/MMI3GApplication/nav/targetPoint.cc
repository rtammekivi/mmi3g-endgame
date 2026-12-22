/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "navPoint.h"

extern "C" void *memset(void *d, int c, unsigned int n) __asm__("FUN_0804b7cc");

class CManPoint {
public:
    const SNavPoint *point() const __asm__("FUN_082a41a0");
    int kind() const __asm__("FUN_082a41b0");
    int index() const __asm__("FUN_0828c410");
    int distance() const __asm__("FUN_0828c420");
};

struct SManeuverPlan;

struct SGuidanceTarget {
    SNavPoint m_point;
    int m_kind;
    int m_index;
    int m_distance;
};

struct SAnnouncementState {
    int m_0[27];
    SGuidanceTarget m_target;
};

extern SAnnouncementState announcementState __asm__("d_09cb8d9c");

const CManPoint *manPoint(const SManeuverPlan *plan) __asm__("FUN_0828c442");
int isNoPoint(const SNavPoint *point) __asm__("FUN_082990e0");
void setTarget(const SManeuverPlan *plan) __asm__("FUN_082a49b4");

void setTarget(const SManeuverPlan *plan)
{
    memset(&announcementState.m_target, 0, sizeof(announcementState.m_target));
    const CManPoint *point = manPoint(plan);
    if (!isNoPoint(point->point())) {
        announcementState.m_target.m_point = *point->point();
        announcementState.m_target.m_index = point->index();
        announcementState.m_target.m_kind = point->kind();
        announcementState.m_target.m_distance = point->distance();
    }
}
