/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znwj=0x0807e738 _ZdlPv=0x0807e414 memcpy=0x08049910 memset=0x0804b7cc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI12SGBrunnelKeyEC1Ev=0x092a61ac _ZN7CHBListI12SGBrunnelKeyED1Ev=0x092a6320 _ZN7CHBListI14SGBrunnelStripEC1Ev=0x092a62c8 _ZN7CHBListI14SGBrunnelStripED1Ev=0x092a6348 _ZN7CHBListI14SGBrunnelStripE6insertEiiPKS0_=0x092a7adc _ZN7CHBListI15SGBrunnelVertexEC1ERKS1_=0x092a647c _ZN7CHBListI15SGBrunnelVertexEC2ERKS1_=0x092a647c _ZN7CHBListI15SGBrunnelVertexED1Ev=0x092a0054 _ZN7CHBListI15SGBrunnelVertexED2Ev=0x092a0054 _ZN19CGBrunnelVertexListC1Ev=0x092a6180 _ZN19CGBrunnelVertexListD1Ev=0x092a0054 _ZN18CGBrunnelIndexListC1Ev=0x08099b5c _ZN18CGBrunnelIndexListD1Ev=0x080728e0 _ZN19CGBrunnelHeightListC1Ev=0x081231d0 _ZN19CGBrunnelHeightListD1Ev=0x08111b1c _ZN19SGBrunnelNamingHintC1Ev=0x093c5544 _ZN11CG3DBrunnelC1Eiiyii15SGBrunnelOffseth14SGBrunnelStripPK13CGGRLineStyle=0x092df048 _ZN11CG3DBrunnelD1Ev=0x092dc6a0 _ZN21CGBrunnelRouteSegmentC1Eiyii15SGBrunnelOffseth14SGBrunnelStripPK13CGGRLineStyle=0x092dc1d8 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBTrace.h"
#include "CG3DBrunnelMgr.h"

extern const CHBTraceInfo traceAddStrip __asm__("d_09d88ff8");
extern int isBrunnelRouteEnabled __asm__("d_09a5f304");
extern const char textScale[] __asm__("s_09a01a74");
extern const char textElement[] __asm__("s_09a01aa8");
extern const char textForm[] __asm__("s_09a01ad0");
extern const char textReference[] __asm__("s_09a01ae4");
extern const char textAdding[] __asm__("s_09a01b18");
extern const char textPoint[] __asm__("s_09a01b44");
extern const char textNewBrunnel[] __asm__("s_09a01b50");
extern const char textAddedSegment[] __asm__("s_09a01b7c");
extern const char textCombine[] __asm__("s_09a01b98");
extern const char textFitting[] __asm__("s_09a01bc8");
extern const char textFittingSegments[] __asm__("s_09a01be0");
extern const char textFirstSegments[] __asm__("s_09a01c04");
extern const char textMovedSegment[] __asm__("s_09a01c2c");
extern const char textFirstCombined[] __asm__("s_09a01c50");
extern const char textCombined[] __asm__("s_09a01c7c");

struct SGBrunnelMapStyle {
    int m_0[599];
    unsigned m_maximumScale;
};

template <> CHBList<SGBrunnelKey>::CHBList();
template <> CHBList<SGBrunnelKey>::~CHBList();
template <> SGBrunnelKey &CHBList<SGBrunnelKey>::operator[](int index) __asm__("FUN_092a66f4");
template <> CHBList<SGBrunnelStrip>::CHBList();
template <> CHBList<SGBrunnelStrip>::~CHBList();
template <> SGBrunnelStrip &CHBList<SGBrunnelStrip>::operator[](int index) __asm__("FUN_092a672c");
template <> void CHBList<SGBrunnelStrip>::insert(int index, int count, const SGBrunnelStrip *values);
template <> CHBList<SGBrunnelVertex>::CHBList(const CHBList<SGBrunnelVertex> &other);
template <> CHBList<SGBrunnelVertex>::~CHBList();
template <> void CHBList<SGBrunnelVertex>::resize(int count, const SGBrunnelVertex &fill) __asm__("FUN_092a707c");
template <> void CHBList<SGBrunnelRoute>::resize(int count, const SGBrunnelRoute &fill) __asm__("FUN_092a7974");

template <class T> static inline void clearList(CHBList<T> &list)
{
    list.resize(0, T());
}

inline void CG3DBrunnel::clear()
{
    clearList(m_segments);
    clearList(m_routes);
}

int CG3DBrunnelMgr::addStrip(const CGGRLineStyle *style, const CGBrunnelTile &tile, int element, float scale)
{
    enum { Bridge = 2, Tunnel = 3, NotFound = -1 };

    CHBTrace trace(&traceAddStrip);
    if (!isBrunnelRouteEnabled)
        return 0;
    if (m_maximumScale < 1.0f) {
        if (style)
            m_maximumScale = ((const SGBrunnelMapStyle *)style)->m_maximumScale;
        else
            m_maximumScale = 20000.0f;
    }
    int result = 0;
    trace.info(textScale, m_is3D, scale, m_maximumScale);
    if (m_is3D) if (style && scale < m_maximumScale) {
        SGBrunnelOffset offset;
        unsigned char shift;
        tile.content()->origin((SGBrunnelOrigin *)&offset, &shift);
        SGBrunnelAttributes attributes;
        const unsigned short index = element;
        tile.content()->attributes(index, &attributes);
        int level = tile.level();
        unsigned long long id = tile.id();
        trace.info(textElement, level, id, element, offset.m_0[0], offset.m_0[1], shift);
        trace.info(textForm, attributes.m_form == Bridge, attributes.m_form == Tunnel);
        int i = 0;
        if (attributes.m_form == Bridge || attributes.m_form == Tunnel) {
            int isKnown = 0;
            CHBList<SGBrunnelKey> keys;
            for (i = 0; i < m_brunnels.count(); i++) {
                m_brunnels[i]->collectKeys(keys);
                for (int j = 0; j < keys.count(); j++) {
                    if (keys[j].m_level == level && keys[j].m_tile == id && keys[j].m_element == element) {
                        m_brunnels[i]->segmentAt(j)->m_useCount++;
                        isKnown = 1;
                        result = 1;
                        trace.info(textReference, i, j);
                    }
                }
            }
            if (!isKnown) {
                trace.info(textAdding);
                SGBrunnelStrip strip;
                clearList(strip.m_left);
                strip.m_info = (const SGBrunnelStripInfo &)attributes;
                clearList(m_points);
                tile.content()->points(index, 0, 1, this);
                int j;
                for (j = 0; j < m_points.count(); j++) {
                    m_points[j].m_x = ((int)m_points[j].m_x << shift) + offset.m_0[0];
                    m_points[j].m_y = ((int)m_points[j].m_y << shift) + offset.m_0[1];
                    m_points[j].m_z = 0;
                    trace.info(textPoint, m_points[j].m_x, m_points[j].m_y);
                }
                strip.m_left = (CGBrunnelVertexList &)m_points;
                CHBList<SGBrunnelStrip> strips;
                strips.insert(strips.count(), 1, &strip);
                draw(strips, level);
                CGBrunnelIndexList fitting;
                for (int k = 0; k < strips.count(); k++) {
                    fitting.resize(0, 0);
                    strip = strips[k];
                    for (i = 0; i < m_brunnels.count(); i++) {
                        CG3DBrunnel *brunnel = m_brunnels[i];
                        int isConnected = brunnel->isConnected(strip, attributes.m_form == Bridge);
                        if (isConnected && fitting.indexOf(i) == NotFound)
                            fitting.append(i);
                    }
                    if (fitting.count() == 0) {
                        m_brunnels.append(new CG3DBrunnel((int)m_context, level, id, element, attributes.m_form == Bridge, offset, shift, strip, style));
                        trace.info(textNewBrunnel, m_brunnels.count());
                    } else {
                        CG3DBrunnel *first = m_brunnels[fitting[0]];
                        first->addSegment(
                            new CGBrunnelRouteSegment(level, id, element, attributes.m_form == Bridge, offset, shift, strip, style));
                        trace.info(textAddedSegment, fitting[0]);
                        if (fitting.count() > 1) {
                            trace.info(textCombine, m_brunnels.count());
                            for (i = 1; i < fitting.count(); i++) {
                                trace.info(textFitting, i, fitting.at(i), m_brunnels.count());
                                int segmentCount = m_brunnels[fitting[i]]->segmentCount();
                                trace.info(textFittingSegments, i, m_brunnels[fitting[i]]->segmentCount());
                                trace.info(textFirstSegments, m_brunnels[fitting[0]]->segmentCount());
                                for (j = 0; j < segmentCount; j++) {
                                    CG3DBrunnel *first = m_brunnels[fitting[0]];
                                    first->addSegment(m_brunnels[fitting[i]]->segmentAt(j));
                                    trace.info(textMovedSegment, i, fitting.at(i), m_brunnels[fitting[i]]->segmentCount());
                                }
                                m_brunnels[fitting[i]]->clear();
                                trace.info(textFirstCombined, m_brunnels[fitting[0]]->segmentCount());
                            }
                            for (i = 0; i < m_brunnels.count(); i++) {
                                if (m_brunnels[i]->segmentCount() == 0) {
                                    delete m_brunnels[i];
                                    m_brunnels.remove(i, i);
                                    i--;
                                }
                            }
                            trace.info(textCombined, m_brunnels.count());
                        }
                    }
                }
                result = 1;
            }
        }
    }
    return result;
}
