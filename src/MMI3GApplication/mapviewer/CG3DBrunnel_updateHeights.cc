/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CGBrunnelIndexListC1Ev=0x08099b5c _ZN18CGBrunnelIndexListD1Ev=0x080728e0 */
#include "CG3DBrunnelMgr.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceUpdateHeights __asm__("d_09d89a6c");
extern const char textCircular[] __asm__("s_09a08ae0");
extern const char textOnlyStart[] __asm__("s_09a08af4");
extern const char textEdges[] __asm__("s_09a08b18");
extern const char textDelta[] __asm__("s_09a08b40");
extern const char textDeltaX[] __asm__("s_09a08b4c");
extern const char textDeltaY[] __asm__("s_09a08b60");
extern const char textSizes[] __asm__("s_09a08b74");
extern const char textSetHeight[] __asm__("s_09a08ba4");
extern const char textChecked[] __asm__("s_09a08c04");
extern const char textBefore[] __asm__("s_09a08c80");
extern const char textStored[] __asm__("s_09a08c98");
extern const char textAfter[] __asm__("s_09a08cb8");
extern const char textSecondStep[] __asm__("s_09a08ccc");
extern const char textNoHeight[] __asm__("s_09a08ce4");
extern const char textFirstDirection[] __asm__("s_09a08d10");
extern const char textOtherDirection[] __asm__("s_09a08d30");
extern const char textCombined[] __asm__("s_09a08d50");

enum { DebugLevel = 8 };

struct SGBrunnelExtent {
    int maximumX;
    int maximumY;
    int minimumX;
    int minimumY;
};

void CG3DBrunnel::updateHeights(float scale, int zoom, int unused)
{
    CHBTrace trace(&traceUpdateHeights);
    if (m_heightSource) {
        if (scale != 0.0f) {
            CGBrunnelIndexList toBeChecked;
            CGBrunnelIndexList noNewHeight;
            int i;
            int endCount = 0;
            for (i = 0; endCount < 2 && i < m_routes.count(); i++)
                if (m_routes[i].m_edges.count() == 1)
                    endCount++;
            if (endCount == 0)
                trace.warning(textCircular);
            else if (endCount == 1)
                trace.warning(textOnlyStart);
            m_isHeightMissing = 0;
            if (endCount) {
                for (i = 0; i < m_routes.count(); i++) {
                    trace.info(textEdges, m_routes[i].m_position.x(), m_routes[i].m_position.y(), i, m_routes[i].m_edges.count());
                    m_routes[i].m_isUpToDate = 0;
                    if (m_routes[i].m_edges.count() == 1)
                        updateHeight(i, zoom, unused, scale, toBeChecked, noNewHeight);
                }
            } else {
                SGBrunnelExtent extent;
                extent.maximumX = 0;
                extent.maximumY = 0;
                extent.minimumX = 0;
                extent.minimumY = 0;
                for (i = 0; i < m_routes.count(); i++) {
                    m_routes[i].m_isUpToDate = 0;
                    if (m_routes[i].m_position.x() < m_routes[extent.minimumX].m_position.x())
                        extent.minimumX = i;
                    if (m_routes[i].m_position.x() > m_routes[extent.maximumX].m_position.x())
                        extent.maximumX = i;
                    if (m_routes[i].m_position.y() < m_routes[extent.minimumY].m_position.y())
                        extent.minimumY = i;
                    if (m_routes[i].m_position.y() > m_routes[extent.maximumY].m_position.y())
                        extent.maximumY = i;
                }
                trace.info(textDelta, extent.maximumX - extent.minimumX, extent.maximumY - extent.minimumY);
                if (extent.maximumX - extent.minimumX > extent.maximumY - extent.minimumY) {
                    trace.info(textDeltaX);
                    updateHeight(extent.minimumX, zoom, unused, scale, toBeChecked, noNewHeight);
                    updateHeight(extent.maximumX, zoom, unused, scale, toBeChecked, noNewHeight);
                } else {
                    trace.info(textDeltaY);
                    updateHeight(extent.minimumY, zoom, unused, scale, toBeChecked, noNewHeight);
                    updateHeight(extent.maximumY, zoom, unused, scale, toBeChecked, noNewHeight);
                }
            }
            trace.info(textSizes, toBeChecked.count(), noNewHeight.count());
            if (toBeChecked.count() > 0) {
                CGBrunnelIndexList knots;
                for (i = 0; i < noNewHeight.count(); i++) {
                    knots.resize(0, 0);
                    knots.append(noNewHeight[i]);
                    collectKnots(noNewHeight.at(i), knots, m_segments[route(noNewHeight, i).m_edges[0]]);
                    m_routes[knots[0]].m_position.m_z = m_routes[knots[knots.count() - 1]].m_position.m_z;
                    m_routes[knots[0]].m_isUpToDate = 1;
                    trace.info(textSetHeight, m_routes[knots[0]].m_position.x(), m_routes[knots[0]].m_position.y(),
                        m_routes[knots[knots.count() - 1]].m_position.x(), m_routes[knots[knots.count() - 1]].m_position.y(),
                        m_routes[knots[knots.count() - 1]].m_position.z());
                }
                for (i = 0; i < toBeChecked.count(); i++) {
                    if (m_routes[toBeChecked[i]].m_isUpToDate) {
                        knots.resize(0, 0);
                        knots.append(toBeChecked[i]);
                        trace.info(textChecked, i, toBeChecked.count(), m_routes.count(), m_segments.count(), toBeChecked.at(i),
                            route(toBeChecked, i).m_edges[0]);
                        collectKnots(toBeChecked.at(i), knots, edgeOf(toBeChecked[i], 0));
                        if (trace.isEnabled(DebugLevel)) {
                            trace.info(textBefore);
                            for (int j = 0; j < knots.count(); j++)
                                trace.info(textStored, m_routes[knots[j]].m_position.x(), m_routes[knots[j]].m_position.y(),
                                    m_routes[knots[j]].m_position.z(), m_routes[knots[j]].m_isUpToDate);
                        }
                        interpolateHeights(knots);
                        if (trace.isEnabled(DebugLevel)) {
                            trace.info(textAfter);
                            for (int j = 0; j < knots.count(); j++)
                                trace.info(textStored, m_routes[knots[j]].m_position.x(), m_routes[knots[j]].m_position.y(),
                                    m_routes[knots[j]].m_position.z(), m_routes[knots[j]].m_isUpToDate);
                        }
                    }
                }
                toBeChecked.resize(0, 0);
                trace.info(textSecondStep);
                for (i = 0; i < m_routes.count(); i++) {
                    if (!m_routes[i].m_isUpToDate) {
                        trace.info(textNoHeight, m_routes[i].m_position.x(), m_routes[i].m_position.y(), m_routes[i].m_position.z());
                        knots.resize(0, 0);
                        knots.append(i);
                        collectKnots(i, knots, edgeOf(i, 0));
                        if (trace.isEnabled(DebugLevel)) {
                            trace.info(textFirstDirection);
                            for (int j = 0; j < knots.count(); j++)
                                trace.info(textStored, m_routes[knots[j]].m_position.x(), m_routes[knots[j]].m_position.y(),
                                    m_routes[knots[j]].m_position.z(), m_routes[knots[j]].m_isUpToDate);
                        }
                        toBeChecked.resize(0, 0);
                        toBeChecked.append(i);
                        collectKnots(i, toBeChecked, edgeOf(i, 1));
                        if (trace.isEnabled(DebugLevel)) {
                            trace.info(textOtherDirection);
                            for (int j = 0; j < toBeChecked.count(); j++)
                                trace.info(textStored, m_routes[toBeChecked[j]].m_position.x(), m_routes[toBeChecked[j]].m_position.y(),
                                    m_routes[toBeChecked[j]].m_position.z(), m_routes[toBeChecked[j]].m_isUpToDate);
                        }
                        for (int j = 1; j < toBeChecked.count(); j++)
                            knots.insert(0, 1, &toBeChecked[j]);
                        if (trace.isEnabled(DebugLevel)) {
                            trace.info(textCombined);
                            for (int j = 0; j < knots.count(); j++)
                                trace.info(textStored, m_routes[knots[j]].m_position.x(), m_routes[knots[j]].m_position.y(),
                                    m_routes[knots[j]].m_position.z(), m_routes[knots[j]].m_isUpToDate);
                        }
                        interpolateHeights(knots);
                    }
                }
            }
        } else {
            m_isHeightMissing = 1;
            for (int i = 0; i < m_routes.count(); i++) {
                m_routes[i].m_isUpToDate = 1;
                m_routes[i].m_position.m_z = 0;
            }
        }
    }
}

static inline const SGBrunnelVertex &positionOf(CHBList<SGBrunnelRoute> &routes, int knot)
{
    return routes[knot].m_position;
}

void CG3DBrunnel::prepare(float scale, float height, int layer, int isLayerUnchanged, int isCarmine)
{
    updateHeights(height, layer, isLayerUnchanged);
    for (int i = 0; i < m_segments.count(); i++) {
        CGBrunnelRouteSegment *segment = m_segments[i].m_segment;
        segment->prepare(positionOf(m_routes, m_segments[i].m_first), positionOf(m_routes, m_segments[i].m_last), scale,
                         m_isHeightMissing, isCarmine);
    }
}
