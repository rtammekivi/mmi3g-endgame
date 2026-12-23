/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CGMapNameD2Ev=0x0929fb34 _ZN13CGMapNameAreaD1Ev=0x0929ea98 _ZN13CGMapNameAreaD0Ev=0x0929ea24 _ZTV13CGMapNameArea=0x09a00d74 _ZN15CGMapNameTargetC1Ev=0x09346d24 _ZN20SGMapNameAreaElementC1Ev=0x0929efe0 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#define MAPNAME_FILE "s_09a00dc4"
#include "CGMapNameArea.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceArea __asm__("d_09d85eb8");
extern const char textAreaName[] __asm__("s_09a00dd8");
extern char areaNameBuffer[] __asm__("d_09d85ec4");

const char *areaNameText(const unsigned *name) __asm__("FUN_0929e9b0");

const char *areaNameText(const unsigned *name)
{
    areaNameBuffer[0] = 0;
    if (name) {
        char *to = areaNameBuffer;
        while (*name)
            *to++ = *name++;
        *to = 0;
    }
    return areaNameBuffer;
}

CGMapNameArea::~CGMapNameArea()
{
    m_style = 0;
    clear();
    while (m_elements) {
        SGMapNameAreaElement *element = m_elements;
        SGMapNameAreaElement *next = element->m_next;
        delete element;
        m_elements = next;
    }
}

void CGMapNameArea::set(SGMapNameAreaSource *source)
{
    clear();
    if (m_elements)
        hbAssertFailed(106, mapNameFile);
    m_id = source->m_id;
    m_style = source->m_style;
    m_shape = source->m_shape;
    source->m_shape = 0;
    m_text = source->m_text;
    source->m_text = 0;
    CGMapStyleAreaName *style = m_style;
    if (style && m_text)
        style->measure(m_text->name(), &m_bounds, m_text->m_length);
}

void CGMapNameArea::releaseWithoutTile(CGMapNameDrawContext *context)
{
    if (!m_elements)
        return;
    SGMapNameAreaElement *element = m_elements;
    SGMapNameAreaElement *previous = 0;
    while (element) {
        SGMapNameAreaElement *next = element->m_next;
        if (element->m_tile.isNull()) {
            element->m_target.release(context);
            if (previous)
                previous->m_next = next;
            if (element == m_elements)
                m_elements = next;
            delete element;
        } else {
            previous = element;
        }
        element = next;
    }
}

void CGMapNameArea::removeEmpty()
{
    if (!m_elements)
        return;
    SGMapNameAreaElement *element = m_elements;
    SGMapNameAreaElement *previous = 0;
    while (element) {
        SGMapNameAreaElement *next = element->m_next;
        if (!element->m_target.image()) {
            if (previous)
                previous->m_next = next;
            if (element == m_elements)
                m_elements = next;
            delete element;
        } else {
            previous = element;
        }
        element = next;
    }
}

int CGMapNameArea::releaseOutside(CGMapNameContext *view, CGMapNameDrawContext *context, int mode)
{
    if (mode) {
        hbAssertFailed(250, mapNameFile);
    } else {
        SGMapNameAreaElement *element = m_elements;
        SGMapNamePoint size;
        view->bufferSize(size);
        while (element) {
            if (!(size.x() > element->m_position.x() + m_bounds.m_origin.x() && size.y() > element->m_position.y() + m_bounds.m_origin.y()
                  && element->m_position.x() + (m_bounds.m_origin.x() + m_bounds.m_size.width()) >= 0
                  && element->m_position.y() + (m_bounds.m_origin.y() + m_bounds.m_size.height()) >= 0))
                element->m_target.release(context);
            element = element->m_next;
        }
        removeEmpty();
    }
    view->m_collision->remove(this);
    return m_elements != 0;
}

void CGMapNameArea::release(CGMapNameDrawContext *context)
{
    for (SGMapNameAreaElement *element = m_elements; element; element = element->m_next)
        element->m_target.release(context);
}

int CGMapNameArea::releaseImages(CGMapNameContext *, const SGMapNamePoint &, CGMapNameDrawContext *context, void *, int mode)
{
    for (SGMapNameAreaElement *element = m_elements; element; element = element->m_next) {
        if (mode == 0 && !element->m_target.image()) {
            hbAssertFailed(210, mapNameFile);
            if (context->isImageUnused(element->m_target.image()))
                element->m_target.release(context);
        }
    }
    removeEmpty();
    return m_elements != 0;
}

void CGMapNameArea::move(const SGMapNamePoint &offset)
{
    for (SGMapNameAreaElement *element = m_elements; element; element = element->m_next)
        element->m_position += offset;
}

void CGMapNameArea::addCollisions(CGMapCollision *collision)
{
    for (SGMapNameAreaElement *element = m_elements; element; element = element->m_next) {
        collision->begin(m_type, this, -1, -1, 0);
        int left = element->m_position.m_x + m_bounds.m_origin.m_x;
        int top = element->m_position.m_y + m_bounds.m_origin.m_y;
        collision->addRect(left, top, left + m_bounds.m_size.m_width - 1, top + m_bounds.m_size.m_height - 1);
        collision->end();
    }
}

void CGMapNameArea::draw(CGMapNameDrawContext *context, int pass, int, void *)
{
    CHBTrace trace(&traceArea);
    if (pass)
        hbAssertFailed(709, mapNameFile);
    if (m_style && m_text) {
        if (trace.isEnabled(8))
            trace.info(textAreaName, areaNameText(m_text->name()));
        for (SGMapNameAreaElement *element = m_elements; element; element = element->m_next)
            if (!element->m_target.image())
                m_style->draw(context, element, element->m_position, m_text->name(), m_text->m_length);
    }
}

SGMapNameAreaElement::SGMapNameAreaElement() : m_next(0)
{
}
