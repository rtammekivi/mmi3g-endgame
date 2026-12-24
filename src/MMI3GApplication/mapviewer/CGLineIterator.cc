/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN14CGLineIteratorC1EiiiiPK12CGGRClipRecti=0x093c3384 */
#include "CGGRFramebufferBackend.h"

CGLineIterator::CGLineIterator(int x0, int y0, int x1, int y1, const CGGRClipRect *clip, int flags)
    : m_position(x0, y0), m_end(x1, y1), m_delta(x1 - x0, y1 - y0), m_step(0, 0), m_error(0, 0), m_length(0), m_remaining(0)
{
    this->clip(clip, flags);
}

void CGLineIterator::start()
{
    if (m_delta.x() < 0) {
        m_step.setX(-1);
        m_delta.setX(-m_delta.x());
    } else if (m_delta.x() > 0) {
        m_step.setX(1);
    }
    if (m_delta.y() < 0) {
        m_step.setY(-1);
        m_delta.setY(-m_delta.y());
    } else if (m_delta.y() > 0) {
        m_step.setY(1);
    }
    m_length = m_delta.x() > m_delta.y() ? m_delta.x() : m_delta.y();
    m_remaining = m_length + 1;
    m_error.copy(m_delta);
}

int CGLineIterator::next()
{
    if (--m_remaining <= 0) {
        m_remaining = 0;
        return 0;
    }
    m_error.set(m_error.x() + m_delta.x(), m_error.y() + m_delta.y());
    if (m_error.x() > m_length) {
        m_error.setX(m_error.x() - m_length);
        m_position.setX(m_position.x() + m_step.x());
    }
    if (m_error.y() > m_length) {
        m_error.setY(m_error.y() - m_length);
        m_position.setY(m_position.y() + m_step.y());
    }
    return 1;
}

void CGLineIterator::reverse()
{
    CGLinePoint start(m_position.x(), m_position.y());
    m_position.copy(m_end);
    m_end.copy(start);
    m_step.setX(-m_step.x());
    m_step.setY(-m_step.y());
    m_error.setX(-m_error.x());
    m_error.setY(-m_error.y());
}

static inline int outcode(int x, int y, const CGGRClipRect *clip)
{
    return (x < clip->m_left ? 1 : 0) | (x > clip->m_right ? 2 : 0) | (y < clip->m_top ? 4 : 0) | (y > clip->m_bottom ? 8 : 0);
}

static inline int isInside(int x, int y, const CGGRClipRect *clip)
{
    return x >= clip->m_left && x <= clip->m_right && y >= clip->m_top && y <= clip->m_bottom;
}

void CGLineIterator::clip(const CGGRClipRect *clip, int flags)
{
    int first = outcode(m_position.x(), m_position.y(), clip);
    int last = outcode(m_end.x(), m_end.y(), clip);
    if (!(first | last)) {
        start();
        return;
    }
    if (first & last)
        return;
    start();
    if (first) {
        do {
            if (!next())
                return;
        } while (!isInside(m_position.x(), m_position.y(), clip));
    }
    if (last) {
        reverse();
        while (next() && !isInside(m_position.x(), m_position.y(), clip))
            ;
        if (flags)
            reverse();
    }
}
