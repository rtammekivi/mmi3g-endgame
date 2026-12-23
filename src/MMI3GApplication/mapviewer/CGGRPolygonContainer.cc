/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20CGGRPolygonContainerD2Ev=0x092f2308 _ZN20CGGRPolygonContainerD1Ev=0x092f235c _ZN20CGGRPolygonContainerD0Ev=0x092f23b0 _ZTV20CGGRPolygonContainer=0x09a0a364 _ZN24CGGRPolygonContainerBaseD2Ev=0x092f2fa4 _ZN15CGGRPolygonItemD1Ev=0x092f3d9c _ZdlPv=0x0807e414 */
#include "CGGRPolygonContainer.h"

CGGRPolygonContainer::~CGGRPolygonContainer()
{
    for (CGGRPolygonItem *item = m_first; item;) {
        CGGRPolygonItem *next = item->next();
        delete item;
        item = next;
    }
}

void CGGRPolygonContainer::drawItems(SGGRDrawContext *context, const CGColor &color, const CGGROffset &offset)
{
    for (CGGRPolygonItem *item = m_firstInTile; item && !*context->m_isStopped;) {
        context->m_device->m_mutex.lock();
        item->draw(context, color, m_style->fill().m_color, m_style->fill().m_borderColor, offset);
        context->m_device->m_mutex.unlock();
        CGGRPolygonItem *next = item->nextInTile();
        item = next;
    }
}

void CGGRPolygonContainer::fillItems(SGGRDrawContext *context, int isOutline)
{
    for (CGGRPolygonItem *item = m_firstInTile; item && !*context->m_isStopped;) {
        context->m_device->m_mutex.lock();
        item->fill(context, isOutline);
        context->m_device->m_mutex.unlock();
        CGGRPolygonItem *next = item->nextInTile();
        item = next;
    }
}

int CGGRPolygonContainer::draw(SGGRDrawContext *context)
{
    if (m_tile && m_firstInTile) {
        int pass = m_style->passAt(context->m_pass);
        if (pass >= 0) {
            int isMatrixLoaded = pass > 0;
            m_tile->begin(context, isMatrixLoaded);
            switch (pass) {
            case 0:
                drawBorder(context);
                break;
            case 1:
                drawFill(context);
                if (!m_tile->m_504)
                    drawShadow(context);
                break;
            case 2:
                if (m_tile->m_504)
                    drawShadow(context);
                break;
            }
            m_tile->end(context, isMatrixLoaded);
        }
    }
    return *context->m_isStopped ^ 1;
}
