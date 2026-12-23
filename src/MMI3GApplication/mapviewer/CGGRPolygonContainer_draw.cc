/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN12CGFloatColorC1Effff=0x08cf9324 */
#include "CGGRPolygonContainer.h"

enum { GL_LINE_SMOOTH = 0xb20, GL_BLEND = 0xbe2 };

void CGGRPolygonContainer::drawOutline(SGGRDrawContext *context)
{
    CGGRPolygonItem *item;
    for (item = m_firstInTile; item && !*context->m_isStopped; item = item->nextInTile()) {
        context->m_device->m_mutex.lock();
        item->fill(context, 0);
        context->m_device->m_mutex.unlock();
    }
    if (context->hasOutlines()) {
        for (item = m_firstInTile; item && !*context->m_isStopped;) {
            context->m_device->m_mutex.lock();
            item->draw(context, CGFloatColor(0, 0, 0, 1), CGFloatColor(0, 0, 0, 1), CGFloatColor(0, 0, 0, 1), CGGROffset(0, 0));
            context->m_device->m_mutex.unlock();
            CGGRPolygonItem *next = item->nextInTile();
            item = next;
        }
    }
}

void CGGRPolygonContainer::drawEmbossed(SGGRDrawContext *context)
{
    context->m_device->m_mutex.lock();
    context->m_graphics->setColor(m_style->fill().m_color.scale(0.5f));
    context->m_graphics->pushMatrix();
    context->m_graphics->translate(-2, -2, 0);
    context->m_graphics->loadMatrix(context->m_modelView);
    context->m_graphics->enable(GL_LINE_SMOOTH);
    context->m_graphics->enable(GL_BLEND);
    context->m_device->m_mutex.unlock();
    drawOutline(context);
    context->m_device->m_mutex.lock();
    context->m_graphics->setColor(m_style->fill().m_color.scale(2));
    context->m_graphics->popMatrix();
    context->m_graphics->pushMatrix();
    context->m_graphics->translate(-1, -1, 0);
    context->m_graphics->loadMatrix(context->m_modelView);
    context->m_device->m_mutex.unlock();
    drawOutline(context);
    context->m_device->m_mutex.lock();
    context->m_graphics->setColor(m_style->fill().m_color.scale(0.5f));
    context->m_graphics->popMatrix();
    context->m_graphics->pushMatrix();
    context->m_graphics->translate(2, 2, 0);
    context->m_graphics->loadMatrix(context->m_modelView);
    context->m_device->m_mutex.unlock();
    drawOutline(context);
    context->m_device->m_mutex.lock();
    context->m_graphics->popMatrix();
    context->m_graphics->disable(GL_BLEND);
    context->m_graphics->disable(GL_LINE_SMOOTH);
    context->m_device->m_mutex.unlock();
}

void CGGRPolygonContainer::drawBorder(SGGRDrawContext *context)
{
    int emboss = m_style->fill().m_emboss;
    if (emboss) {
        drawEmbossed(context);
        return;
    }
    int width = m_style->fill().m_width;
    context->m_device->m_mutex.lock();
    context->m_graphics->setColor(m_style->fill().m_borderColor);
    context->m_graphics->pushMatrix();
    context->m_graphics->translate(width, width, 0);
    context->m_graphics->loadMatrix(context->m_modelView);
    context->m_device->m_mutex.unlock();
    fillItems(context, 0);
    if (context->hasOutlines()) {
        context->m_device->m_mutex.lock();
        context->m_graphics->enable(GL_LINE_SMOOTH);
        context->m_graphics->enable(GL_BLEND);
        context->m_device->m_mutex.unlock();
        drawItems(context, CGFloatColor(0, 0, 0, 1), CGGROffset(emboss, emboss));
        context->m_device->m_mutex.lock();
        context->m_graphics->disable(GL_LINE_SMOOTH);
        context->m_graphics->disable(GL_BLEND);
        context->m_device->m_mutex.unlock();
    }
    context->m_device->m_mutex.lock();
    context->m_graphics->popMatrix();
    context->m_device->m_mutex.unlock();
}
