/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#define MAPNAME_FILE "s_099ffe4c"
#include "CHBTrace.h"
#include "CGMapNameStreetSign.h"

extern const CHBTraceInfo traceStreetSign __asm__("d_09d85be4");

struct SGMapSignLimits {
    SGMapSignLimits(CGMapNameContext *view, int changes) : m_size(0, 0), m_changes(changes)
    {
        view->displaySize(m_size);
        m_width = m_size.x() * 7 / 8;
        m_height = m_size.y() * 7 / 8;
    }

    int m_width;
    int m_height;
    SGMapNamePoint m_size;
    int m_changes;
};

void releaseSections(SGMapNameSection *sections) __asm__("FUN_09294000");

static inline void joinNumber(CGMapSignShape *shape)
{
    joinSignNumber(shape->number(), shape->number());
}

void CGMapNameStreetSign::set(const SGMapStreetSignSource &source)
{
    m_style = source.m_style;
    m_scaleLevel = source.m_scale;
    m_id = source.m_id;
    m_variant = -1;
    if (m_style) {
        if (m_style->isNumberJoined())
            joinNumber(m_shape);
        else if (m_style->isNumberCapital())
            capitalizeSignNumber(m_shape);
        m_variant = m_style->bounds(m_shape->text(), &m_size, &m_anchor);
    }
}

int CGMapNameStreetSign::update(CGMapNameContext *view, int changes, SGMapStreetSignSource &source, int mode)
{
    CHBTrace trace(&traceStreetSign);
    m_mode = mode;
    clearSections();
    m_sections = source.m_sections;
    source.m_sections = 0;
    m_rotation = view->rotation();
    if (m_sections) {
        if (m_size.width() > 0 && m_size.height() > 0) {
            placeSigns(view, SGMapSignLimits(view, changes));
        }
        if (m_signs && m_mode == ModeFace)
            updateScale(view);
    }
    return m_signs != 0;
}


int CGMapNameStreetSign::show(CGMapNameContext *view, int changes, void *target, SGMapStreetSignSource &source, CGMapNameDrawContext *const context,
                              int mode)
{
    releaseImages(view, SGMapNamePoint(0, 0), context, target, mode);
    view->m_collision->remove(this);
    if (!m_signs) {
        clearSections();
        if (source.m_sections) {
            releaseSections(source.m_sections);
            source.m_sections = 0;
        }
    } else {
        clearSections();
        m_sections = source.m_sections;
        source.m_sections = 0;
        SGMapSignLimits limits(view, changes);
        placeImages(view, limits);
        updateBounds();
    }
    return m_signs != 0;
}
