/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CGBrunnelRoadListC1Ev=0x092a61d0 _ZN17CGBrunnelRoadListD1Ev=0x092a62f8 _ZN13CGBrunnelTileC1Ev=0x0925a5d0 _ZN13CGBrunnelTileD1Ev=0x0925a654 _ZN11CG3DBrunnelD1Ev=0x092dc6a0 _ZdlPv=0x0807e414 */
#include "CHBTrace.h"
#include "CG3DBrunnelMgr.h"

extern const CHBTraceInfo traceRemoveBrunnels __asm__("d_09d88fe0");
extern const char textHandles[] __asm__("s_09a01df0");
extern const char textBefore[] __asm__("s_09a01e18");
extern const char textAfter[] __asm__("s_09a01e68");

template <> void CHBList<SGBrunnelSegment>::remove(int first, int last) __asm__("FUN_092a70f8");
template <> void CHBList<SGBrunnelSegment>::resize(int count, const SGBrunnelSegment &fill) __asm__("FUN_092a8fdc");

static inline void clearSegments(CHBList<SGBrunnelSegment> &segments)
{
    segments.resize(0, SGBrunnelSegment());
}

void CG3DBrunnelMgr::removeBrunnels(float scale, const CGBrunnelTile &tile, int layerHandle, int isTileOnly,
                                    unsigned long long containerHandle)
{
    CHBTrace trace(&traceRemoveBrunnels);
    trace.info(textHandles, layerHandle, containerHandle);
    trace.info(textBefore, m_brunnels.count(), scale, m_maximumScale);
    if (!isTileOnly) {
        CGBrunnelRoadList roads;
        int i;
        for (i = 0; i < m_brunnels.count(); i++)
            brunnel(i)->removeRoads(layerHandle, containerHandle, roads, scale > m_maximumScale);
        for (i = 0; i < m_brunnels.count(); i++) {
            if (m_brunnels[i]->segmentCount() == 0 || scale > m_maximumScale) {
                delete m_brunnels[i];
                m_brunnels.remove(i, i);
                i--;
            }
        }
        if (!(scale > m_maximumScale)) {
            if (roads.count()) {
                for (i = 0; i < roads.count(); i++) {
                    for (int j = 0; j < m_segments.count(); j++) {
                        if (m_segments[j].m_route == roads[i]) {
                            m_segments.remove(j, j);
                            j--;
                        }
                    }
                }
            }
        } else
            clearSegments(m_segments);
    } else
        removeSegments(tile, layerHandle, containerHandle);
    trace.info(textAfter, m_brunnels.count());
}
