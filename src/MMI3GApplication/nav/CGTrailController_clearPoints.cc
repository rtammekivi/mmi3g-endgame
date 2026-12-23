/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */
#include "CGTrailController.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);

extern const CGTraceInfo clearInfo __asm__("d_098150f4");
extern const char startText[] __asm__("s_09814464");
extern const char startCondition[] __asm__("s_0981447c");
extern const char endCondition[] __asm__("s_0981448c");
extern const char endText[] __asm__("s_098144b4");
extern const char keptText[] __asm__("s_098144e4");
extern const char removedText[] __asm__("s_098144e8");
extern const char pointText[] __asm__("s_098144ec");
extern const char deletingText[] __asm__("s_09814500");
extern const char remainingText[] __asm__("s_09814524");
extern const char moreText[] __asm__("s_09814538");

inline void copyPoints(STrailPoint *target, const STrailPoint *source, int count)
{
    memcpy(target, source, count * sizeof(STrailPoint));
}

int CGTrailController::clearPoints(int first, int last)
{
    const CGTraceInfo *info = &clearInfo;
    CGTraceScope scope(info);
    if (!m_tile.isValid())
        return 0;
    if (first < 0) {
        CGCHECK(2, info, 1307, startCondition, (startText));
        return 0;
    }
    if (last >= m_tile->size()) {
        if (last >= m_tile->size())
            CGCHECK(2, info, 1313, endCondition, (endText));
        return 0;
    }
    if (first > last)
        return 0;
    int count = last - first + 1;
    int removed = 0;
    for (int i = first - 1; i <= last + 1; i++) {
        if (i >= 0 && i <= m_tile->lastIndex() && m_tile->list()[i].m_stamp) {
            CGTRACE(CGTRACE_CALL, info, (pointText, (i < first | i > last) != 0 ? keptText : removedText, i, m_tile->list()[i].m_stamp, m_tile->list()[i].m_x, m_tile->list()[i].m_y));
            removed += (i >= first) & (i <= last);
        }
    }
    CGTRACE(CGTRACE_CALL, &clearInfo, (deletingText, removed, first, last));
    if (count <= 0)
        return 0;
    int rest = m_tile->lastIndex() - last;
    if (rest > 0)
        copyPoints(&m_tile->list()[first], &m_tile->list()[last + 1], rest);
    m_tile->setLastIndex(m_tile->lastIndex() - count);
    if (m_tile->lastIndex() < 0)
        m_tile->setLastIndex(-1);
    int index;
    for (index = first - 1; index <= last - count + 1; index++) {
        if (index >= 0 && index <= m_tile->lastIndex())
            CGTRACE(CGTRACE_CALL, &clearInfo, (remainingText, index, m_tile->list()[index].m_stamp, m_tile->list()[index].m_x, m_tile->list()[index].m_y));
    }
    int more = m_tile->lastIndex() - index + 1;
    if (more > 0)
        CGTRACE(CGTRACE_CALL, &clearInfo, (moreText, more));
    return count;
}
