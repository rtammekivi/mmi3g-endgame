/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN15CGGRPointWalkerC1ERK14SGGRLinePointsi=0x092f376c _ZN14CGGRLineWalkerC1ERK14SGGRLinePointsi9CGGRValue=0x092f3a88 */
#include "CGGRLineRenderer.h"

SGGRPointDelta operator-(const SGGRLinePoint &a, const SGGRLinePoint &b) __asm__("FUN_08d0ba98");

extern const char fileCGGRLine[] __asm__("s_09a0a3b4");

inline void CGGRPointWalker::skipHidden()
{
    if (m_isSimplified) {
        while (m_current->m_isVisible && m_current < m_end)
            m_current++;
    }
}

CGGRPointWalker::CGGRPointWalker(const SGGRLinePoints &line, int isSimplified)
    : m_line(&line), m_end(line.m_points + line.m_count - 1), m_previous(line.m_points), m_current(line.m_points),
      m_isSimplified(isSimplified), m_delta(0, 0)
{
    m_current++;
    skipHidden();
    m_delta = *m_current - *m_previous;
}

void CGGRPointWalker::restart()
{
    m_previous = m_line->m_points;
    m_current = m_line->m_points + 1;
    skipHidden();
    m_delta = *m_current - *m_previous;
}

int CGGRPointWalker::next()
{
    if (m_current == m_end)
        return 0;
    m_previous = m_current;
    m_current++;
    skipHidden();
    m_delta = *m_current - *m_previous;
    return 1;
}

CGGRLineWalker::CGGRLineWalker(const SGGRLinePoints &line, int isSimplified, CGGRValue longest)
    : m_walker(line, isSimplified), m_startX(0.0f), m_startY(0.0f), m_x(0.0f), m_y(0.0f), m_stepX(0.0f), m_stepY(0.0f),
      m_remaining(0), m_longest(longest), m_isAdded(0)
{
    advance(1);
}

int CGGRLineWalker::advance(int isStart)
{
    if (!m_remaining) {
        m_isAdded = 0;
        if (!isStart && !m_walker.next())
            return 0;
        SGGRPointDelta delta = m_walker.delta();
        CGGRValue largest(delta.largest());
        CGGRValue &startX = m_startX;
        CGGRValue &startY = m_startY;
        startX = m_walker.startX();
        startY = m_walker.startY();
        if (largest > m_longest) {
            CGGRValue count(sqrtf((largest / m_longest).value()));
            m_remaining = (int)count.value();
            if (m_remaining <= 0)
                hbAssertFailed(130, fileCGGRLine);
            CGGRValue ratio(1.0f / count.value());
            m_stepX = CGGRValue(delta.m_x) * ratio;
            m_stepY = CGGRValue(delta.m_y) * ratio;
            m_x = m_startX + m_stepX;
            m_y = m_startY + m_stepY;
        } else {
            CGGRValue &y = m_y;
            m_x = m_walker.x();
            y = m_walker.y();
        }
    } else {
        m_isAdded = 1;
        m_remaining--;
        m_startX = m_x;
        m_startY = m_y;
        if (!m_remaining) {
            m_x = m_walker.x();
            m_y = m_walker.y();
        } else {
            m_x += m_stepX;
            m_y += m_stepY;
        }
    }
    return 1;
}

void CGGRLineWalker::restart()
{
    m_walker.restart();
    m_remaining = 0;
    m_isAdded = 0;
    advance(1);
}
