/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGMapView.h"
#include "CHBTrace.h"

extern const CHBTraceInfo updateTrace __asm__("d_09d0d2b8");
extern const char updateFormat[] __asm__("s_09833ed8");
extern const char cancelledText[] __asm__("s_09833f50");
extern const char lastCancellationText[] __asm__("s_09833f2c");
extern const char noCancellationText[] __asm__("s_09833f64");
extern const char defaultCancellationText[] __asm__("s_09833f7c");

void CGMapView::update()
{
    enum { NotCancellable, CancelOnce = 4 };

    CHBTrace trace(&updateTrace);
    if (trace.isEnabled(64)) {
        CHBString text = changesText();
        trace.debug(updateFormat, text.c_str(), m_drawing.m_isDrawing, m_drawing.isSet(CGMapDrawing::Visible), m_drawing.isSet(CGMapDrawing::Enabled));
    }
    if (!m_isSuspended) {
        if (!m_window.isValid())
            hbAssertFailed(2533, mapViewFile);
        if (m_drawing.m_changes) {
            if (!m_drawing.m_isDrawing) {
                if (m_drawing.isSet(CGMapDrawing::Visible)) {
                    if (m_drawState == CancelOnce)
                        m_drawState = NotCancellable;
                    if (m_drawing.m_changes & (ChangedWindow | ChangedSize))
                        updateViewport();
                    if (m_drawing.isSet(CGMapDrawing::Enabled) && m_projection.hasViewport() && m_drawing.m_changes != ChangedWindow) {
                        draw();
                    } else {
                        if (m_drawing.m_changes & 1 && !m_drawing.isSet(CGMapDrawing::Enabled))
                            m_client->mapHidden();
                        m_drawing.m_isDrawing = 1;
                        m_drawing.m_drawnChanges = m_drawing.m_changes;
                        m_drawing.m_changes = 0;
                        if (m_window.isValid()) {
                            if (m_viewMode.m_token.value() != CGMapRequestToken::None)
                                showWindow();
                            m_scrolling.requestDraw(m_window, m_drawing.m_flags & CGMapDrawing::Enabled);
                        }
                    }
                }
            } else {
                switch (m_drawState) {
                case CancelOnce:
                    trace.info(lastCancellationText);
                    m_client->cancel(ChangedContent);
                    m_isInterrupted = 1;
                    trace.info(cancelledText);
                    m_drawState = NotCancellable;
                    break;
                case NotCancellable:
                    trace.info(noCancellationText);
                    break;
                default:
                    trace.info(defaultCancellationText);
                    if (m_drawing.m_changes && m_client->cancel(m_drawing.m_changes)) {
                        trace.info(cancelledText);
                        m_isInterrupted = 1;
                    }
                    break;
                }
            }
        } else if (!m_drawing.m_isDrawing)
            m_scrolling.drawingFinished();
    }
}
