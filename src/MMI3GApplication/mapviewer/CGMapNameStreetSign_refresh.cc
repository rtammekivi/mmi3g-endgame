/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#define MAPNAME_FILE "s_099ffe4c"
#include "CHBTrace.h"
#include "CGMapNameStreetSign.h"

extern const CHBTraceInfo traceRefresh __asm__("d_09d85bcc");

struct SGMapSignLimits {
    SGMapSignLimits(CGMapNameTileSource *source) : m_size(0, 0), m_source(source) {}
    void update(CGMapNameContext *view)
    {
        view->displaySize(m_size);
        m_width = m_size.x() * 7 / 8;
        m_height = m_size.y() * 7 / 8;
    }

    int m_width;
    int m_height;
    SGMapNamePoint m_size;
    CGMapNameTileSource *m_source;
};

static inline int isPositive(int value)
{
    return value >= 0;
}

int CGMapNameStreetSign::refresh(CGMapNameContext *const view, int changes, SGMapStreetSignSource *source, CGMapNameDrawContext *const context,
                                 CGMapNameTileSource *const tiles, int mode)
{
    CHBTrace trace(&traceRefresh);
    if (!source) {
        removeSections(reinterpret_cast<CGMapNameSectionFilter *>(tiles));
        if (!m_sections) {
            removeSigns(context);
            clearSections();
            return 0;
        }
    } else {
        clearSections();
        m_sections = source->m_sections;
        source->m_sections = 0;
    }
    if (view->isPerspective()) {
        int isShown = refreshFaces(view, changes, context, tiles, mode);
        if (!isShown) {
            if (source) {
                source->m_sections = m_sections;
                m_sections = 0;
            }
        } else {
            updateBounds();
        }
        return isShown;
    }
    SGMapNamePoint size(0, 0);
    view->displaySize(size);
    bool isVisible = false;
    for (SGMapStreetSign *sign = m_signs; sign; sign = sign->m_next) {
        sign->m_position = sign->m_geoPosition;
        sign->m_bufferPosition = sign->m_geoPosition;
        view->toDisplay(sign->m_position);
        view->toBuffer(sign->m_bufferPosition);
        int left = sign->m_position.x() - m_anchor.x();
        int top = sign->m_position.y() - m_anchor.y();
        if (view->m_collision->check(left, top, left + m_size.width() - 1, top + m_size.height() - 1, (short)m_type, -1, -1, 0, 0, 0)
            == CGMapCollision::ResultOccupied) {
            discard(context, sign);
            if ((isPositive(left) & isPositive(top)) && left <= size.x() && top <= size.y())
                isVisible = true;
        }
    }
    removeDiscarded(context);
    SGMapSignLimits limits(tiles);
    if (m_signs) {
        if (changes & 6)
            keepMostCentral(view, context, tiles);
        if ((changes & 7) == 1 && isVisible) {
            removeSigns(context);
            limits.update(view);
            placeSigns(view, limits);
        } else if (!(changes & 6)) {
            limits.update(view);
            if (m_sections)
                placeImages(view, limits);
        }
        updateBounds();
    }
    if (!m_signs) {
        if (source) {
            source->m_sections = m_sections;
            m_sections = 0;
        } else {
            clearSections();
        }
    }
    m_rotation = view->rotation();
    return m_signs != 0;
}
