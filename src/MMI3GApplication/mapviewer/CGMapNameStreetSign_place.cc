/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fcheck-new -fno-strength-reduce -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CGNamingTileDataPtrD1Ev=0x0925a654 */
#define MAPNAME_FILE "s_099ffe4c"
#include "CHBTrace.h"
#include "CGMapNameStreetSign.h"
#include "CGMapNameTiles.h"

extern const CHBTraceInfo tracePlaceImages __asm__("d_09d85bd8");

struct SGMapSignLimits {
    SGMapNamePoint m_distance;
    SGMapNamePoint m_size;
    CGMapNameTileSource *m_source;
};

void CGMapNameStreetSign::placeImages(CGMapNameContext *view, const SGMapSignLimits &limits)
{
    CHBTrace trace(&tracePlaceImages);
    int lastElement = 0xffff;
    unsigned long long lastTile = 0;
    const CGMapNameRect &area = view->bufferRect();
    if (m_signs) {
        SGMapNameSection *section = m_sections;
        while (section && m_signs->m_tile != section->m_tile)
            section = section->m_next;
        if (section) {
            int index = limits.m_source->indexOf(m_signs->m_tile, m_signs->m_layer, 0);
            int element = m_signs->m_element;
            if (element == index) {
                lastElement = element;
                lastTile = m_signs->m_tile;
                placeOnElement(view, lastTile, element, m_signs->m_layer, limits, m_signs->m_vertex);
            }
        }
    }
    if (m_sections) {
        SGMapNameSection *section = m_sections;
        CGNamingTileDataPtr tile = limits.m_source->tile(section->m_tile);
        while (tile.isValid() && section) {
            if (area.m_size.isEmpty() > 0 || isOverlapping(area, section->m_from.x(), section->m_from.y(), section->m_to.x(), section->m_to.y())) {
                if (m_mode == ModeImage && view->isPerspective() && m_signCount > MaxPerspectiveSigns)
                    break;
                unsigned short index = limits.m_source->indexOf(section->m_tile, section->m_element, 0);
                if (index != lastElement && lastTile != section->m_tile)
                    placeOnElement(view, section->m_tile, index, section->m_element, limits, 0);
            }
            section = section->m_next;
            if (section)
                tile = limits.m_source->tile(section->m_tile);
        }
    }
}
