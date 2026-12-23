/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN12CGGRLineCapsC1Ev=0x092d9620 _ZN12CGGRLineCapsD1Ev=0x092d9638 */
#include "CGGRLineContainer.h"

static inline void drawThinLine(CGGRLineContext &context, const CGGRLine *line, const float *color)
{
    context.m_renderer->drawThin(line, color, CGCoordinate(context.m_scaleX), context.m_state);
}

void CGGRLineContainer::drawThinLines(int index, CGGRLineContext &context)
{
    context.m_state->setDirectDrawing(1);
    const float *color = m_style->colors()[index];
    context.m_surface->m_lock.lock();
    int isSmooth = context.isSmooth();
    if (isSmooth) {
        context.m_state->enable(Capability_Blend);
        context.m_state->enable(Capability_LineSmooth);
    }
    context.m_state->setColor(color);
    const CGGRLine *line = m_thinLines;
    while (line && !context.isAborted()) {
        drawThinLine(context, line, color);
        const CGGRLine *next = line->nextThin();
        line = next;
    }
    if (isSmooth) {
        context.m_state->disable(Capability_Blend);
        context.m_state->disable(Capability_LineSmooth);
    }
    context.m_surface->m_lock.unlock();
    context.m_state->setDirectDrawing(0);
}
