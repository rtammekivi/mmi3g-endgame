/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN16CG2DScrollStateC1Ev=0x09314c78 _ZN11CScreenRectC1Ev=0x080bbd60 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN8CGAGLQnx15recreateSurfaceEP12CGSurfaceQnxi=0x08d085b0 _ZNK7CHBListIiEixEi=0x080d3950 _ZN7CHBListIP22CGGRImageInstanceGroupEC1Ev=0x09307304 _ZN7CHBListIP22CGGRImageInstanceGroupED1Ev=0x0930731c _ZN7CHBListIP22CGGRImageInstanceGroupEixEi=0x093080cc _ZN7CHBListIP22CGGRImageInstanceGroupE6resizeEiRKS1_=0x09309954 _ZN7CHBListIP22CGGRImageInstanceGroupE6insertEiiPKS1_=0x0930a588 _ZN11CHBMapEntryIi7CHBListIP22CGGRImageInstanceGroupEEC1ERKiRKS3_=0x09309830 _ZN11CHBMapEntryIi7CHBListIP22CGGRImageInstanceGroupEED1Ev=0x09308100 */
#include "CG2DRenderer.h"

extern const CHBTraceInfo traceSleep __asm__("d_09d8a450");
extern const CHBTraceInfo traceClearValidBufferRect __asm__("d_09d8a3c0");

struct SG2DBuffering {
    int m_0[12];
    int m_isDouble;
};

struct SG2DFactory {
    int m_0[239];
    SG2DBuffering m_buffering;
};

template <> const int &CHBList<int>::operator[](int i) const;

CG2DScrollState::CG2DScrollState()
    : m_bufferArea(CScreenPoint(0, 0), CScreenSize(0, 0)), m_scrolledArea(CScreenPoint(0, 0), CScreenSize(0, 0)), m_offset(0, 0)
{
}

void CG2DRenderer::sleep()
{
    CHBTrace trace(&traceSleep);
    if (((const SG2DFactory *)m_context.m_factory)->m_buffering.m_isDouble) {
        m_surface.m_size = CGSurfaceSize(1, 1);
        CGMemTrackerScope scope(textMap);
        m_buffer.release(this);
        m_buffer.clear();
        int configuration = (*m_configurations)[2];
        m_context.graphics()->setConfiguration(configuration);
        m_context.graphics()->recreateSurface(&m_surface, ((const SG2DFactory *)m_context.m_factory)->m_buffering.m_isDouble ^ 1);
        m_context.graphics()->activate();
        m_buffer.create(this, 0);
    }
    CHBTrace clearTrace(&traceClearValidBufferRect);
    m_validRect = CScreenRect();
}

void CG2DRenderer::setView(const CGGRTransform &view, int isMoved)
{
    m_buffer.lock(m_tileMutex);
    int isSameScale = m_view.hasSameScale(view);
    m_view = view;
    m_inverse = m_view.inverse();
    m_scrollState.m_bufferArea = CScreenRect(CScreenPoint(0, 0), m_surface.size());
    m_scrollState.m_scrolledArea = nullRect;
    m_updateRect = nullRect;
    m_buffer.unlock(m_tileMutex);
    if (isMoved) {
        CScreenRect area = viewArea();
        for (int i = m_groups.count() - 1; i >= 0; i--) {
            CG2DGroupList &groups = m_groups[i].m_value;
            for (int j = groups.count() - 1; j >= 0; j--)
                groups[j]->intersect(area);
        }
    }
    if (!isSameScale)
        m_scroll = viewOffset();
}
