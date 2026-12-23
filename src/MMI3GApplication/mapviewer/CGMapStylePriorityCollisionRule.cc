/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN31CGMapStylePriorityCollisionRuleC1Ev=0x09272740 */
#include "CGMapStylePriorityCollisionRule.h"

extern const int defaultKindOrder[] __asm__("d_099fc50c");
extern const char s_099fc524[] __asm__("s_099fc524");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

CGMapStylePriorityCollisionRule::CGMapStylePriorityCollisionRule() : m_count(0)
{
    clear();
    setOrder(defaultKindOrder, 6);
    for (int i = KindCount - 1; i >= 0; i--) {
        m_mayOverlap[StreetKind][i] = 1;
        m_mayOverlap[i][StreetKind] = 1;
        m_mayOverlap[SignKind][i] = 1;
        m_mayOverlap[i][SignKind] = 1;
        m_priorities[i] = 0;
    }
    m_alpha = 255;
}

void CGMapStylePriorityCollisionRule::clear()
{
    int i;
    for (i = KindCount - 1; i >= 0; i--)
        m_isHidden[i] = 0;
    for (i = KindCount - 1; i >= 0; i--) {
        for (int j = KindCount - 1; j >= 0; j--)
            m_mayOverlap[i][j] = 0;
    }
}

void CGMapStylePriorityCollisionRule::setOrder(const int *kinds, int count)
{
    if (kinds) {
        if (count <= KindCount) {
            m_count = count;
            int position = 0;
            for (int i = count - 1; i >= 0; i--) {
                m_kindAt[position] = kinds[i];
                m_positionOf[kinds[i]] = position;
                position++;
            }
        }
        clear();
    }
}

void CGMapStylePriorityCollisionRule::setPriorities(const unsigned *kinds, unsigned count, int otherPriority,
                                                    int firstPriority)
{
    if (count > KindCount)
        hbAssertFailed(120, s_099fc524);
    unsigned i;
    for (i = 0; i < KindCount; i++)
        m_priorities[i] = otherPriority;
    if (kinds) {
        int priority = firstPriority;
        for (i = 0; i < count; i++) {
            if (kinds[i] < KindCount) {
                m_priorities[kinds[i]] = priority;
                priority++;
            }
        }
    }
}
