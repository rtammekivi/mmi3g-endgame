/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CGNamingTileDataPtrD1Ev=0x0925a654 */
#define MAPNAME_FILE "s_099ffe4c"
#include "CHBTrace.h"
#include "CGMapNameStreetSign.h"
#include "CGMapNameTiles.h"

extern const CHBTraceInfo traceKeepMostCentral __asm__("d_09d85bb4");

void CGMapNameStreetSign::keepMostCentral(CGMapNameContext *view, CGMapNameDrawContext *context, CGMapNameTileSource *source)
{
    CHBTrace trace(&traceKeepMostCentral);
    SGMapNamePoint size(0, 0);
    view->displaySize(size);
    SGMapStreetSign *best = 0;
    int bestDistance = 0;
    SGMapNamePoint from(0, 0);
    SGMapNamePoint to(size.x() - 1, size.y() - 1);
    SGMapStreetSign *sign = m_signs;
    view->toGeo(from);
    view->toGeo(to);
    while (sign) {
        if (sign->m_position.x() >= from.x() && sign->m_position.y() >= from.y() && sign->m_position.x() <= to.x() && sign->m_position.y() <= to.y()) {
            CGNamingTileDataPtr tile = source->tile(sign->m_tile);
            if (tile.isValid()) {
                SGMapNameShapeInfo info;
                unsigned short element = sign->m_element;
                tile.geometry()->describe(element, info);
                if (isShapeShown(view->m_style, info) && source->isAvailable(sign->m_tile)) {
                    int right = size.x() - sign->m_position.x();
                    int x = right < sign->m_position.x() ? right : sign->m_position.x();
                    int below = size.y() - sign->m_position.y();
                    int y = below < sign->m_position.y() ? below : sign->m_position.y();
                    if (!best) {
                        best = sign;
                        bestDistance = x;
                    } else {
                        if (x > bestDistance) {
                            bestDistance = x;
                            best = sign;
                        }
                        if (y > bestDistance) {
                            bestDistance = y;
                            best = sign;
                        }
                    }
                }
            }
        }
        sign = sign->m_next;
    }
    if (best) {
        if (m_signs == best) {
            m_signs = best->m_next;
            best->m_next = 0;
        } else {
            for (sign = m_signs; sign; sign = sign->m_next) {
                if (sign->m_next == best) {
                    sign->m_next = best->m_next;
                    best->m_next = 0;
                    break;
                }
            }
        }
        removeSigns(context);
        m_signs = best;
    } else {
        removeSigns(context);
    }
}
