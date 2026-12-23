/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN7CGColorC1Ev=0x08cf92cc _Sin=0x080490c0 */
#include "CGGRPolygonContainer.h"

enum { GL_LINE_SMOOTH = 0xb20, GL_BLEND = 0xbe2 };

extern "C" double _Sin(double angle, unsigned quadrant);

void CGGRPolygonContainer::drawShadow(SGGRDrawContext *context)
{
    int hasOutline = m_style->fill().m_hasOutline;
    int hasLines = context->hasOutlines();
    if (!hasOutline) {
        if (!hasLines && !m_style->fill().m_isRaised)
            return;
    }
    int isTranslucent = context->isTranslucent();
    int isBlended = hasOutline ? isTranslucent : 1;
    context->m_device->m_mutex.lock();
    CGColor color;
    CGGROffset offset(0, 0);
    if (m_style->fill().m_isRaised) {
        const CGGRTransform &view = context->m_modelView;
        float x = view.m_values[0][0];
        float y = -(float)view.m_values[0][1];
        float cosine = _Sin(2.356194490192345, 1);
        float sine = _Sin(2.356194490192345, 0);
        float scale = 1.0f / (y * y + x * x);
        float width = m_style->fill().m_width * scale;
        x *= width;
        y *= width;
        offset = CGGROffset((short)(y * cosine + x * sine), (short)(cosine * x - y * sine));
        color = m_style->fill().m_borderColor;
    } else {
        if (hasOutline)
            color = m_style->fill().m_outlineColor;
        else
            color = m_style->fill().m_color;
        context->m_graphics->setColor(color);
    }
    if (isBlended) {
        context->m_graphics->enable(GL_BLEND);
        context->m_graphics->enable(GL_LINE_SMOOTH);
    }
    context->m_device->m_mutex.unlock();
    drawItems(context, color, offset);
    if (isBlended) {
        context->m_device->m_mutex.lock();
        context->m_graphics->disable(GL_BLEND);
        context->m_graphics->disable(GL_LINE_SMOOTH);
        context->m_device->m_mutex.unlock();
    }
}
