/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI15SGBrunnelVertexEC1Ev=0x092a6180 _ZN7CHBListI15SGBrunnelVertexEC1ERKS1_=0x092a647c _ZN7CHBListI15SGBrunnelVertexEaSERKS1_=0x092a6e60 _ZN7CHBListI15SGBrunnelVertexED1Ev=0x092a0054 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CG3DBrunnelMgr.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceIsConnected __asm__("d_09d89a48");
extern const char textLineStrip[] __asm__("s_09a087c4");
extern const char textCheckWith[] __asm__("s_09a087e8");
extern const char textEdgeIsMet[] __asm__("s_09a0881c");
extern const char textMetByEdge[] __asm__("s_09a08848");

template <> CHBList<SGBrunnelVertex>::CHBList();
template <> CHBList<SGBrunnelVertex>::CHBList(const CHBList<SGBrunnelVertex> &other);
template <> CHBList<SGBrunnelVertex>::~CHBList();
template <> CHBList<SGBrunnelVertex> &CHBList<SGBrunnelVertex>::operator=(const CHBList<SGBrunnelVertex> &other);

int CG3DBrunnel::isConnected(SGBrunnelStrip edges, int options)
{
    CHBList<SGBrunnelVertex> &points = edges.m_left;
    CHBTrace trace(&traceIsConnected);
    trace.info(textLineStrip, points[0].x(), points[0].y(), points[points.count() - 1].x(), points[points.count() - 1].y());
    CHBList<SGBrunnelVertex> strip;
    for (int i = 0; i < m_segments.count(); i++) {
        if (options == m_segments[i].m_segment->options()) {
            strip = m_segments[i].m_segment->strip();
            trace.info(textCheckWith, strip[0].x(), strip[0].y(), strip[0].z(), strip[strip.count() - 1].x(), strip[strip.count() - 1].y(),
                strip[strip.count() - 1].z());
            int j;
            for (j = 0; j < strip.count(); j++) {
                if ((strip[j].x() == points[0].x() && strip[j].y() == points[0].y())
                    || (strip[j].x() == points[points.count() - 1].x() && strip[j].y() == points[points.count() - 1].y())) {
                    trace.info(textEdgeIsMet, i, j);
                    return 1;
                }
            }
            for (j = 0; j < points.count(); j++) {
                if ((strip[0].x() == points[j].x() && strip[0].y() == points[j].y())
                    || (strip[strip.count() - 1].x() == points[j].x() && strip[strip.count() - 1].y() == points[j].y())) {
                    trace.info(textMetByEdge, i, j);
                    return 1;
                }
            }
        }
    }
    return 0;
}
