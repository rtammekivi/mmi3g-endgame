/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fcheck-new -fno-strength-reduce -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CGNamingTileDataPtrD1Ev=0x0925a654 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN15SGMapStreetSignC1Ev=0x09291c58 _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 _ZN13CGMapNameRectC1Ev=0x080bbd60 */
#define MAPNAME_FILE "s_099ffe4c"
#include "CHBTrace.h"
#include "CGMapNameStreetSign.h"
#include "CGMapNameTiles.h"

extern const CHBTraceInfo tracePlaceFirst __asm__("d_09d85ba8");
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

static inline int isNotPositive(int value)
{
    return value <= 0;
}

static inline const CGMapNameRect &displayRect(CGMapNameContext *view)
{
    return view->m_displayRect;
}

void CGMapNameStreetSign::placeFirst(CGMapNameContext *const view, const SGMapSignLimits &limits)
{
    CHBTrace trace(&tracePlaceFirst);
    const CGMapNameRect &area = view->bufferRect();
    if (m_signs)
        hbAssertFailed(311, mapNameFile);
    m_signs = new SGMapStreetSign;
    if (m_signs) {
        m_signCount++;
        int isPlaced = 0;
        SGMapNameSection *section = m_sections;
        while (section) {
            SGMapNameShapeLimits shape;
            unsigned long long tileId = section->m_tile;
            int element = section->m_element;
            CGNamingTileDataPtr tile = limits.m_source->tile(tileId);
            if (tile.isValid()
                && (!isNotPositive(area.m_size.isEmpty()) || isOverlapping(area, section->m_from.x(), section->m_from.y(), section->m_to.x(), section->m_to.y()))) {
                unsigned short index = limits.m_source->indexOf(tileId, element, 0);
                tile->limits(index, shape);
                if (isOverlapping(area, shape.m_left, shape.m_top, shape.m_right, shape.m_bottom)) {
                    SGMapNameShapeInfo info;
                    tile.describe(index, info);
                    if (!(info.m_kind == SGMapNameShapeInfo::KindRamp || info.m_kind == SGMapNameShapeInfo::KindTunnel)) {
                        int isVisible = 1;
                        if (m_mode == ModeImage && view->isPerspective()) {
                            CGMapNameRect rect;
                            view->toMap(CGMapNameRect(SGMapNamePoint(shape.m_left, shape.m_top),
                                                      SGMapNameSize(shape.m_right - shape.m_left, shape.m_bottom - shape.m_top)),
                                        &rect);
                            isVisible = !rect.intersected(view->m_displayRect).m_size.isEmpty();
                        }
                        if (isVisible && isShapeShown(view->m_style, info)
                            && placeSign(view, m_signs, index, tileId, element, area, displayRect(view), limits)) {
                            updateBounds();
                            isPlaced = 1;
                            break;
                        }
                    }
                }
            }
            section = section->m_next;
        }
        if (!isPlaced) {
            delete m_signs;
            m_signs = 0;
            m_signCount--;
        }
    }
}
