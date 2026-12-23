/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZTV20CGGRLineContainerVBO=0x09a0e09c _ZN20CGGRLineContainerVBOC1Ev=0x09320674 _ZN17CGGRLineContainerC2Ev=0x09320a60 */
#include "CGGRLineContainer.h"

extern const char lineContainerVBOSource[] __asm__("s_09a0e0c8");

CGGRLineContainerVBO::CGGRLineContainerVBO()
{
    for (int i = 0; i < 3; i++) {
        m_firstTriangle[i] = 0;
        m_triangleCount[i] = 0;
        m_firstLine[i] = 0;
        m_lineCount[i] = 0;
    }
}

void CGGRLineContainerVBO::moveOffsets(int distance)
{
    for (int i = 0; i < 3; i++)
        m_firstLine[i] += distance;
}

void CGGRLineContainerVBO::buildLines(CGGRLineContext *context, unsigned index)
{
    if (index > 2)
        hbAssertFailed(61, lineContainerVBOSource);
    const int buffer = context->setBuffer(0);
    CGGRLineIterator lines(m_lines);
    while (lines.line()) {
        float length = lines.line()->m_length;
        if (length == 0 || length >= context->m_minimumLength)
            context->m_renderer->addVertices(lines.line(), context);
        lines.advance();
    }
    context->setBuffer(buffer);
    context->m_state->takeVertices(&m_firstTriangle[index], &m_triangleCount[index], &m_firstLine[index],
                                   &m_lineCount[index], 16);
}

void CGGRLineContainerVBO::build(CGGRLineContext *context)
{
    const CGGRLineRange &lines = range();
    for (context->m_lineIndex = lines.m_first; context->m_lineIndex <= lines.m_last; context->m_lineIndex++) {
        unsigned index = m_style->indexOf(context->m_lineIndex);
        if (index <= 2) {
            context->m_width = m_style->width(index);
            if (context->m_width <= 0)
                hbAssertFailed(103, lineContainerVBOSource);
            m_style->begin(context);
            context->m_state->setRecording(1);
            context->updateWidth();
            buildLines(context, index);
            context->m_state->setRecording(0);
            m_style->end(context);
        }
    }
}

void CGGRLineContainerVBO::drawLines(int index, CGGRLineContext *context)
{
    if (!m_style->hasLines(index))
        hbAssertFailed(125, lineContainerVBOSource);
    m_transform->push(context);
    int isSmooth = context->isSmooth();
    context->m_width = m_style->width(index);
    if (context->m_width <= 0)
        hbAssertFailed(134, lineContainerVBOSource);
    context->updateWidth();
    int hasLines = 0;
    context->m_surface->m_lock.lock();
    m_style->apply(context);
    bool hasTriangles = m_triangleCount[index] != 0;
   if (m_lineCount[index]) {
        if (isSmooth)
            hasLines = 1;
    }
   if (hasTriangles ? 1 : hasLines) {
        int isBlended = 0;
        if (hasTriangles) {
            if (context->m_isBlended) {
                context->m_state->enable(Capability_Blend);
                isBlended = 1;
            }
            drawTriangles(index);
        }
        if (hasLines) {
            if (!isBlended) {
                context->m_state->enable(Capability_Blend);
                isBlended = 1;
            }
            context->m_state->enable(Capability_LineSmooth);
            glDrawArrays(Primitive_Lines, m_firstLine[index], m_lineCount[index]);
            context->m_state->disable(Capability_LineSmooth);
        }
        if (isBlended)
            context->m_state->disable(Capability_Blend);
    }
    m_style->release(context);
    context->m_surface->m_lock.unlock();
    m_transform->pop(context);
}
