/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI13SGGlobeMarkerEixEi=0x09308118 _ZN7CHBListI19SGGlobeTargetMarkerEixEi=0x0931c310 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 __sdivsi3_i4=0x08048e3c _ZN8CGAGLQnx11renderImageEP12CGSurfaceQnxP7CGImageRK11CScreenRectRK12CScreenPointRK14CGSurfaceColori=0x08d09450 */
#include "CG2DOverlay.h"

extern const CHBTraceInfo traceRenderTemporaryIcons __asm__("d_09d8a5a0");
extern const CHBTraceInfo traceRenderBitmapCarsor __asm__("d_09d8a588");
extern const char textCarsorPosition[] __asm__("s_09a0d9c8");
extern const CScreenSize iconSize __asm__("d_09a64004");

enum { MarkerFirst, MarkerNext, MarkerLast, MarkerTarget, MarkerSelected };

void CGGlobeRendererBase::drawTemporaryIcons(SGGlobeStyles *styles)
{
    CHBTrace trace(&traceRenderTemporaryIcons);
    if (styles) {
        for (int i = 0; i < styles->m_markers.count(); i++) {
            const SGGlobeMarker &marker = styles->m_markers[i];
            CScreenPoint position(marker.m_position.x(), marker.m_position.y());
            convertToScreen(position);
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
        for (int i = 0; i < styles->m_targets.count(); i++) {
            const SGGlobeTargetMarker &target = styles->m_targets[i];
            CScreenPoint position(target.m_position.x(), target.m_position.y());
            convertToScreen(position);
            int kind = MarkerTarget;
            if (target.m_kind == 1)
                kind = MarkerSelected;
            CScreenPoint anchor;
            CGImage *image = styles->m_style->markerIcon(kind, anchor, styles->m_renderer);
            if (image)
                styles->m_renderer->drawImage(image, CScreenPoint(position.x() - anchor.x(), position.y() - anchor.y()), 0, 0, 0, 0);
        }
        if (styles->m_hasCarsor)
            drawCarsor(styles);
    }
}

void CGGlobeRendererBase::drawCarsor(SGGlobeStyles *styles)
{
    CHBTrace trace(&traceRenderBitmapCarsor);
    CScreenPoint position;
    if (styles->m_isCarsorFixed) {
        position = styles->m_carsorPosition;
    } else {
        position = styles->carPosition();
        trace.info(textCarsorPosition, position.x(), position.y());
        convertToScreen(position);
    }
    int count = styles->m_style->carsorCount();
    if (count > 0) {
        int heading = styles->m_camera.pose().heading();
        int angle = styles->m_direction + heading + 180 / count + 180;
        int index = angle * count / 360 % count;
        CScreenPoint anchor;
        CGImage *image = styles->m_style->carsorIcon(index, anchor);
        if (image && styles->m_style->m_carsorCount && styles->m_style->m_isCarsorVisible) {
            CScreenRect area(CScreenPoint(position.x() - anchor.x(), position.y() - anchor.y()), iconSize);
            m_context.graphics()->renderImage((CGSurfaceQnx *)m_context.m_device, image, area, nullScreenPoint, (const CGSurfaceColor &)m_context.m_20, 1);
        }
    }
}
