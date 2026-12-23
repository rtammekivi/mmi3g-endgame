/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN12CGGRLineCapsC1Ev=0x092d9620 _ZN12CGGRLineCapsD1Ev=0x092d9638 */
#include "CGGRLineContainer.h"

extern const char lineContainerSource[] __asm__("s_09a0e110");
extern void (*setLineClip)(float left, float right, float bottom, float top) __asm__("d_09a5af60");

int CGGRLineContainer::draw(CGGRLineContext *context)
{
    if (m_thinLines) {
        int index = m_style->indexOf(context->m_lineIndex);
        if (index >= 0) {
            if (!m_style->hasLines(index))
                hbAssertFailed(69, lineContainerSource);
            if (m_style->width(index) <= 0)
                hbAssertFailed(70, lineContainerSource);
            if (m_transform)
                m_transform->applyScale(context, 1);
            if (index <= 2)
                drawLines(index, context);
            else
                drawThinLines(index, *context);
            if (m_transform)
                m_transform->resetScale(context, 1);
        }
    }
    return context->isRunning();
}

void CGGRLineContainer::drawLines(int index, CGGRLineContext *context)
{
    CGGRLineCaps ends;
    CGGRLineCaps starts;
    context->m_width = m_style->width(index);
    if (setLineClip) {
        context->m_surface->m_lock.lock();
        setLineClip(-10, 10, -10, 10);
        context->m_surface->m_lock.unlock();
    }
    if (context->m_isHalved) {
        context->m_width /= 2;
        if (!context->m_width)
            context->m_width = 1;
    }
    m_style->apply(context);
    context->updateWidth();
    CGGRThinLineIterator lines(m_thinLines);
    while (lines.line() && !context->isAborted()) {
        context->m_surface->m_lock.lock();
        context->m_renderer->draw(lines.line(), context, starts, ends);
        context->m_surface->m_lock.unlock();
        lines.advance();
    }
    if (context->m_caps & 6) {
        context->m_surface->m_lock.lock();
        ends.draw(context, 4);
        if (context->m_caps >> 2 & 1)
            starts.draw(context, 1);
        context->m_surface->m_lock.unlock();
    }
    ends.clear();
    starts.clear();
    m_style->release(context);
    if (setLineClip) {
        context->m_surface->m_lock.lock();
        setLineClip(-1, 1, -1, 1);
        context->m_surface->m_lock.unlock();
    }
}
