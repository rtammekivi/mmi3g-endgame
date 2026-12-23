/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV14CG3DBrunnelMgr=0x09a017c4 _ZN14CG3DBrunnelMgrC1EPv=0x092a6684 _ZN14CG3DBrunnelMgrD0Ev=0x092a6ea0 _ZN14CG3DBrunnelMgrD1Ev=0x092a6f40 _ZN11CG3DBrunnelD1Ev=0x092dc6a0 _ZdlPv=0x0807e414 __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CGBrunnelPointersC2Ev=0x0805f2ec _ZN17CGBrunnelPointersD2Ev=0x0805f374 _ZN17CGBrunnelPointersC1Ev=0x0805f2ec _ZN17CGBrunnelPointersD1Ev=0x0805f374 _ZN7CHBListI15SGBrunnelVertexEC1Ev=0x092a6180 _ZN7CHBListI15SGBrunnelVertexED1Ev=0x092a0054 _ZN7CHBListI16SGBrunnelSegmentEC1Ev=0x092a61e8 _ZN7CHBListI16SGBrunnelSegmentED1Ev=0x092a63b4 */
#include "CHBTrace.h"
#include "CG3DBrunnelMgr.h"

extern const CHBTraceInfo traceBrunnelDraw __asm__("d_09d88fc8");
extern const char textStripsBefore[] __asm__("s_09a017fc");
extern const char textBrunnelCount[] __asm__("s_09a01820");
extern const char textBrunnelLayer[] __asm__("s_09a01834");
extern const char textStripsAfter[] __asm__("s_09a01854");

template <> CHBList<SGBrunnelVertex>::CHBList();
template <> CHBList<SGBrunnelVertex>::~CHBList();
template <> void CHBList<SGBrunnelVertex>::insert(int index, int count, const SGBrunnelVertex *values) __asm__("FUN_092a749c");
template <> CHBList<SGBrunnelSegment>::CHBList();
template <> CHBList<SGBrunnelSegment>::~CHBList();

CG3DBrunnelMgr::CG3DBrunnelMgr(void *context) : m_context(context), m_is3D(0), m_maximumScale(0), m_scale(1), m_previousLayer(0), m_layer(0)
{
}

CG3DBrunnelMgr::~CG3DBrunnelMgr()
{
    for (int i = 0; i < m_brunnels.count(); i++)
        delete m_brunnels[i];
    m_brunnels.resize(0, 0);
    m_context = 0;
}

int CG3DBrunnelMgr::addPoint(int, int x, int y)
{
    SGBrunnelVertex point(x, y, 0);
    m_points.insert(m_points.count(), 1, &point);
    return 1;
}

void CG3DBrunnelMgr::draw(CHBList<SGBrunnelStrip> &strips, int layer)
{
    CHBTrace trace(&traceBrunnelDraw);
    trace.info(textStripsBefore, strips.count());
    trace.info(textBrunnelCount, m_brunnels.count());
    for (int i = 0; i < m_brunnels.count(); i++) {
        int brunnelLayer = m_brunnels[i]->layer();
        trace.info(textBrunnelLayer, layer, i, brunnelLayer);
        if (m_brunnels[i] && layer == m_brunnels[i]->layer())
            m_brunnels[i]->addStrips(strips);
    }
    trace.info(textStripsAfter, strips.count());
}
