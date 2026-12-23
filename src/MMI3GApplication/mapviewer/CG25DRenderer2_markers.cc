/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI13SGGlobeMarkerEixEi=0x09308118 */
#include "CG25DRenderer2.h"

enum { MarkerFirst, MarkerNext, MarkerLast };

void CG25DRenderer2::drawMarkers(SGGlobeStyles *styles)
{
    if (styles) {
        for (int i = 0; i < styles->m_markers.count(); i++) {
            const SGGlobeMarker &marker = styles->m_markers[i];
            CScreenPoint position(marker.m_position.x(), marker.m_position.y());
            convertToScreen(position);
            if (position.y() > m_skyHeight) {
                int kind = MarkerNext;
                if (marker.m_kind == 0)
                    kind = MarkerFirst;
                else if (marker.m_kind == 2)
                    kind = MarkerLast;
                CScreenPoint anchor;
                CGImage *image = styles->m_style->markerIcon(kind, anchor, styles->m_renderer);
                if (image)
                    styles->m_renderer->drawImage(image, CScreenPoint(position.x() - anchor.x(), position.y() - anchor.y()), 0, 0, 0, 0);
            }
        }
    }
}
