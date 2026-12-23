/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN11CG3DBrunnelD1Ev=0x092dc6a0 _ZN21CGBrunnelRouteSegmentD1Ev=0x092da104 _ZN7CHBListI13SGBrunnelEdgeED1Ev=0x092dc678 _ZN7CHBListI14SGBrunnelRouteED1Ev=0x092dc5f8 memcpy=0x08049910 memset=0x0804b7cc _ZN19SGBrunnelNamingHintC1Ev=0x093c5544 */
#include "CHBTrace.h"
#include "CG3DBrunnelMgr.h"

extern const CHBTraceInfo traceDraw __asm__("d_09d89a78");
extern const CHBTraceInfo traceFind __asm__("d_09d89a0c");
extern const CHBTraceInfo traceCheck __asm__("d_09d89a00");
extern const char textResult[] __asm__("s_09a0876c");
extern const char textPosition[] __asm__("s_09a08798");
extern const char textCheck[] __asm__("s_09a087b4");
extern const CHBTraceInfo traceRemove __asm__("d_09d89a84");
extern const char textEdges[] __asm__("s_09a08e60");
extern const char textReleased[] __asm__("s_09a08e7c");
extern const char textUseCount[] __asm__("s_09a08eac");
extern const char textUsed[] __asm__("s_09a08ec0");
extern const char textErase[] __asm__("s_09a08ee4");

template <> CHBList<SGBrunnelEdge>::~CHBList();
template <> CHBList<SGBrunnelRoute>::~CHBList();
template <> void CHBList<SGBrunnelKey>::resize(int count, const SGBrunnelKey &fill) __asm__("FUN_092df36c");
template <> void CHBList<SGBrunnelKey>::insert(int index, int count, const SGBrunnelKey *values) __asm__("FUN_092df3f4");

CG3DBrunnel::~CG3DBrunnel()
{
    for (int i = 0; i < m_segments.count(); i++)
        delete segment(i);
}

void CG3DBrunnel::collectKeys(CHBList<SGBrunnelKey> &keys)
{
    keys.resize(0, SGBrunnelKey());
    for (int i = 0; i < m_segments.count(); i++) {
        SGBrunnelKey key = segment(i)->key();
        keys.insert(keys.count(), 1, &key);
    }
}

void CG3DBrunnel::draw(CGVertexBufferManager *manager, CGBrunnelRoadList &roads)
{
    CHBTrace trace(&traceDraw);
    for (int i = 0; i < m_segments.count(); i++) {
        if (!segment(i)->isRoute())
            segment(i)->draw(manager);
        else
            roads.append(segment(i));
    }
}

int CG3DBrunnel::findSegment(float x, float y, float angle, const CGBrunnelLimits &limits) const
{
    CHBTrace trace(&traceFind);
    trace.info(textPosition, x, y, angle);
    SGBrunnelPosition position(x, y);
    int result = 0;
    SGBrunnelNamingHint hint;
    for (int i = 0; !result && i < m_segments.count(); i++) {
        if (segment(i)->isRoute() && segment(i)->bounds().contains(position)) {
            trace.info(textCheck, i, m_segments.count());
            result = segment(i)->isOnRoad(x, y, angle, limits, &hint);
        }
    }
    return result;
}

int CG3DBrunnel::checkSegment(unsigned long long tile, int element, const CGBrunnelLimits &limits, SGBrunnelNamingHint *hint, float x, float y) const
{
    CHBTrace trace(&traceCheck);
    SGBrunnelPosition position(x, y);
    int result = 0;
    int i;
    for (i = 0; !result && i < m_segments.count(); i++) {
        SGBrunnelKey key = segment(i)->key();
        if (key.m_tile == tile && key.m_element == element)
            result = segment(i)->isOnRoad(x, y, -1, limits, hint);
    }
    if (result) {
        hint->m_segment = segment(i - 1);
        hint->m_kind = 2;
        trace.info(textResult, result, hint->m_segment);
    } else {
        hint->m_segment = 0;
        hint->m_kind = 1;
        trace.info(textResult, 0, 0);
    }
    return result;
}

void CG3DBrunnel::removeRoads(int level, const unsigned long long tile, CGBrunnelRoadList &roads, int isAll)
{
    CHBTrace trace(&traceRemove);
    trace.info(textEdges, m_segments.count());
    for (int i = 0; i < m_segments.count(); i++) {
        SGBrunnelKey key = segment(i)->key();
        if (key.m_level == level && key.m_tile == tile) {
            CGBrunnelRouteSegment *released = segment(i);
            if (!released->m_isNew)
                released->m_useCount--;
            if (isAll)
                released->m_useCount = 0;
            trace.info(textReleased, i, segment(i)->m_useCount);
        }
    }
    int i;
    for (i = 0; i < m_segments.count(); i++) {
        trace.info(textUseCount, segment(i)->m_useCount);
        if (segment(i)->m_useCount > 0) {
            trace.info(textUsed);
            break;
        }
    }
    if (i == m_segments.count()) {
        trace.info(textErase);
        for (int j = 0; j < m_segments.count(); j++) {
            roads.append(segment(j));
            delete segment(j);
        }
        m_segments.resize(0, SGBrunnelEdge());
    }
}
