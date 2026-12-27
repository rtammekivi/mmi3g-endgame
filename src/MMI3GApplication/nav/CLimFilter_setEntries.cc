/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN12CLimIteratorD1Ev=0x0820ed16 */
#include "CLim.h"

int copyLitText(char *target, const char *source, int size) __asm__("FUN_08cd01ec");
int findCriterion(int kind) __asm__("FUN_0938cd78");

extern SLimTrace limTrace __asm__("d_09d46a54");
extern const char s_selection[] __asm__("s_0991c01c");

enum { FirstCriterion = 17, LastCriterion = 97, CriterionNone = 1280, CriterionFirst = 1281 };

inline int toCategory(int kind)
{
    if (kind >= FirstCriterion && kind <= LastCriterion) {
        int criterion = findCriterion(kind);
        kind = criterion == -1 ? CriterionNone : CriterionFirst + criterion;
    }
    return kind;
}

void CLimFilter::setEntries(const SLimEntry *entries, unsigned number, int type)
{
    enum { TypeStart = 2, TypeBackward = 3, TypeStartList = 6 };

    int isFirst = 1;
    m_isStart = 0;
    m_isForward = isFirst;
    m_state = 0;
    m_number = number;
    m_type = type;
    m_isSorted = 0;
    m_isList = 0;
    m_amount = 0;
    unsigned short i;
    int kind;
    for (i = 0; i < 8 && (kind = *&entries[i].m_kind) != 0; i++, m_amount++) {
        kind = toCategory(kind);
        m_entries[i].m_kind = kind;
        copyLitText(m_entries[i].m_text, entries[i].m_text, sizeof(m_entries[i].m_text));
        navTrace(&limTrace, 2, s_selection, i, m_entries[i].m_kind, m_entries[i].m_text);
        if (isFirst) {
            int first = m_entries[i].m_kind;
            if (((first == TypeStart) | (first == TypeStartList)) != 0) {
                m_isStart = 1;
                isFirst = 0;
            } else if (first == TypeBackward) {
                m_isStart = 1;
                isFirst = 0;
                m_isForward = 0;
            }
        }
    }
    m_iterator = m_list.begin();
    updateState();
}
