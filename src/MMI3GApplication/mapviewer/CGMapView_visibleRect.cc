/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV21CGMapAxisParallelRect=0x09833974 _ZN13CGMapRectBaseD2Ev=0x08d36020 _ZN16CGMapRotatedRectC1ERK21CGMapAxisParallelRect=0x08d38188 _ZN16CGMapRotatedRectD1Ev=0x08d36058 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 __fpscr_values=0x09a61230 */
#include "CGMapView.h"
#include "CHBTrace.h"

template <> const CHBString &CHBList<CHBString>::operator[](int index) const;

extern const CHBTraceInfo selectionTrace __asm__("d_09d0d288");
extern const char areasText[] __asm__("s_09833ce4");
extern const char linesText[] __asm__("s_09833cf0");
extern const char poisText[] __asm__("s_09833cf8");
extern const char signsText[] __asm__("s_09833d00");
extern const char nameFormat[] __asm__("s_09833cec");
extern const char mapViewBaseFile[] __asm__("s_09832808");
void prepareContext(void *context, int stackSize) __asm__("FUN_08d07f44");

void CGMapView::updateVisibleRect()
{
    const CGMapRectPoint &center = m_projection.camera().offset();
    m_visibleRect = CGMapRotatedRect(square(int(m_projection.pixelSize() * m_diagonal.length()), center));
}

void CGMapView::traceSelection()
{
    CHBTrace trace(&selectionTrace);
    const CHBList<CHBString> &areas = m_carTracker->names().areas();
    const CHBList<CHBString> &lines = m_carTracker->names().lines();
    const CHBList<CHBString> &pois = m_carTracker->names().pois();
    const CHBList<CHBString> &signs = m_carTracker->names().signs();
    int i;
    trace.info(areasText);
    for (i = 0; i < areas.count(); i++)
        trace.info(nameFormat, areas[i].c_str());
    trace.info(linesText);
    for (i = 0; i < lines.count(); i++)
        trace.info(nameFormat, lines[i].c_str());
    trace.info(poisText);
    for (i = 0; i < pois.count(); i++)
        trace.info(nameFormat, pois[i].c_str());
    trace.info(signsText);
    for (i = 0; i < signs.count(); i++)
        trace.info(nameFormat, signs[i].c_str());
}

void CGMapScrollControl::updateWindow(int window, int isVisible, void *context, int stackSize)
{
    if (!isVisible)
        prepareContext(context, stackSize);
    if (!m_proxy)
        hbAssertFailed(349, mapViewBaseFile);
    else
        m_proxy->requestDraw(this, window, isVisible);
}
