/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK7CHBListIiEixEi=0x080d3950 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN11CScreenRectC1Ev=0x080bbd60 _ZN7CHBListIP22CGGRImageInstanceGroupEixEi=0x093080cc */
#include "CG2DRenderer.h"
#include "CGAGLQnx.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceComputeExtension __asm__("d_09d8a48c");
extern const CHBTraceInfo traceHandleSurfaceSize __asm__("d_09d8a480");
extern const CHBTraceInfo traceClearValidBufferRect __asm__("d_09d8a3c0");
extern const CHBTraceInfo traceResetBuffer __asm__("d_09d8a468");
extern const char textScreenSize[] __asm__("s_09a0ce00");
extern const char textSize[] __asm__("s_09a0ce20");
extern const char textRefresh[] __asm__("s_09a0ce30");
extern const char textMoveBuffer[] __asm__("s_09a0ce50");
extern const char textResetBuffer[] __asm__("s_09a0ce5c");

template <> const int &CHBList<int>::operator[](int i) const;

struct SG2DBuffering {
    int m_0[12];
    int m_isDouble;
};

struct SG2DFactory {
    int m_0[239];
    SG2DBuffering m_buffering;
    int m_1008[2];
    int m_hasTiles;
};

static inline int isZero(int value)
{
    if (value)
        return 0;
    return 1;
}

static inline int isEmpty(const CScreenRect &area)
{
    return !(area.size().width() && area.size().height());
}

static inline bool isEqual(const CScreenSize &a, const CScreenSize &b)
{
    return a.width() == b.width() && a.height() == b.height();
}

static inline void setX(CScreenPoint &point, int x)
{
    point.m_x = x;
}

static inline void setY(CScreenPoint &point, int y)
{
    point.m_y = y;
}

static inline int isExceeding(const CScreenSize &size, const CScreenSize &limit)
{
    return size.width() > limit.width() || size.height() > limit.height();
}

static inline void copyPoint(const CScreenPoint &from, CScreenPoint &to)
{
    to = from;
}

static inline CScreenPoint originOf(const CG2DTransform &view)
{
    return CScreenPoint((int)view.x(), (int)view.y());
}

static inline CScreenPoint offsetOf(const CG2DTransform &view, const CG2DTransform &buffer)
{
    return CScreenPoint((int)(buffer.x() - view.x()), (int)(buffer.y() - view.y()));
}

inline void CG2DRenderer::resetBuffer(const CG2DTransform &view)
{
    CHBTrace trace(&traceResetBuffer);
    CG2DTransform previous(m_target);
    m_target = view;
    m_target.m_values[0][2] += m_972.x();
    m_target.m_values[1][2] += m_972.y();
    m_3656 = m_3664 = nullScreenPoint;
    m_3636 = 1;
    int isChanged = 0;
    if (!m_target.hasSameScale(previous) || m_4052)
        isChanged = 1;
    m_hasTiles = isChanged ? ((const SG2DFactory *)m_context.m_factory)->m_hasTiles : 0;
    m_4056 = 0;
}

inline void CG2DRenderer::clearValidBufferRect()
{
    CHBTrace trace(&traceClearValidBufferRect);
    m_validRect = CScreenRect();
}

inline void CG2DRenderer::clipGroups()
{
    CScreenRect area = viewArea();
    for (int i = m_groups.count() - 1; i >= 0; i--) {
        CG2DGroupList &groups = m_groups[i].m_value;
        for (int j = groups.count() - 1; j >= 0; j--)
            groups[j]->intersect(area);
    }
}

inline void CG2DRenderer::activateSurface()
{
    int configuration = (*m_configurations)[2];
    m_context.graphics()->setConfiguration(configuration);
    m_3996 = ((const SG2DFactory *)m_context.m_factory)->m_buffering.m_isDouble || isExceeding(m_surface.size(), reinterpret_cast<const CScreenSize &>(m_surface.m_visibleSize));
    m_context.graphics()->activate();
}

inline void CG2DRenderer::handleSurfaceSize()
{
    CHBTrace trace(&traceHandleSurfaceSize);
    const CScreenSize &screen = m_context.surface()->size();
    CScreenSize size(screen.width() + 2 * m_bufferWidth, screen.height() + 2 * m_bufferWidth);
    trace.info(textSize, size.width(), size.height());
    m_4052 = !isEqual(size, m_surface.size());
    if (m_4052) {
        m_surface.m_size = reinterpret_cast<const CGSurfaceSize &>(size);
        setX(m_972, (m_surface.size().width() - m_context.surface()->size().width()) / 2);
        setY(m_972, (m_surface.size().height() - m_context.surface()->size().height()) / 2);
        clearValidBufferRect();
        activateSurface();
        clipGroups();
    }
}

inline CScreenRect CG2DRenderer::bufferedArea(const CG2DTransform &view, const CScreenPoint &low, const CScreenPoint &high) const
{
    CScreenPoint offset = offsetOf(view, m_target);
    return CScreenRect(offset - low, CScreenSize(m_context.surface()->size().width() + low.x() + high.x(), m_context.surface()->size().height() + low.y() + high.y()));
}

void CG2DRenderer::computeExtension(const CGGlobeCamera &camera, CScreenPoint &low, CScreenPoint &high, int mode)
{
    CHBTrace trace(&traceComputeExtension);
    trace.info(textScreenSize, m_context.surface()->size().width(), m_context.surface()->size().height());
    int isRefreshed = (unsigned)mode >> 11 & 1;
    int isMoving = 0;
    if (((unsigned)mode >> 9 & 1) || m_4056)
        isMoving = 1;
    handleSurfaceSize();
    trace.info(textRefresh, isRefreshed, m_hasTiles);
    if (isRefreshed || m_hasTiles)
        clearValidBufferRect();
    m_3540 = *(const CG2DTransform *)camera.viewMatrix();
    m_3912 = m_target.hasSameScale(m_3540);
    if (!isEmpty(m_validRect) && m_3912) {
        CScreenPoint &delta = m_4088;
        const CG2DTransform &view = m_3540;
        delta = m_3692 - originOf(view);
        if (isZero(isMoving)) {
            CScreenRect area = bufferedArea(view, CScreenPoint(m_bufferKind, m_bufferKind), CScreenPoint(m_bufferKind, m_bufferKind));
            {
                CScreenPoint &margin = m_3656;
                if (isZero(margin.x()) && area.x() < m_validRect.x())
                    setX(margin, m_halfWidth);
            }
            {
                CScreenPoint &margin = m_3664;
                if (isZero(margin.x()) && area.right() > m_validRect.right())
                    setX(margin, m_halfWidth);
            }
            {
                CScreenPoint &margin = m_3656;
                if (isZero(margin.y()) && area.y() < m_validRect.y())
                    setY(margin, m_halfWidth);
            }
            {
                CScreenPoint &margin = m_3664;
                if (isZero(margin.y()) && area.bottom() > m_validRect.bottom())
                    setY(margin, m_halfWidth);
            }
        } else {
            if (m_4088.x() < 0)
                setX(m_3656, m_halfWidth);
            else if (m_4088.x() > 0)
                setX(m_3664, m_halfWidth);
            if (m_4088.y() < 0)
                setY(m_3656, m_halfWidth);
            else if (m_4088.y() > 0)
                setY(m_3664, m_halfWidth);
        }
        CScreenRect area = bufferedArea(m_3540, m_3656, m_3664);
        if (area.x() < 0 || area.y() < 0 || area.right() > m_surface.size().width() || area.bottom() > m_surface.size().height()) {
            CScreenPoint margin(m_margin, m_margin);
            CScreenRect target = bufferedArea(m_3540, margin, margin);
            m_validRect = CScreenRect(CScreenPoint(!m_4088.x() ? target.x() : m_validRect.x(), !m_4088.y() ? target.y() : m_validRect.y()),
                CScreenSize(!m_4088.x() ? target.size().width() : m_validRect.size().width(), !m_4088.y() ? target.size().height() : m_validRect.size().height()));
            int x = 0;
            int y = 0;
            if (m_4088.x() < 0)
                x = (m_surface.size().width() - m_context.surface()->size().width() - 2 * m_halfWidth) / 2;
            else if (m_4088.x() > 0)
                x = (2 * m_halfWidth - (m_surface.size().width() - m_context.surface()->size().width())) / 2;
            if (m_4088.y() < 0)
                y = (m_surface.size().height() - m_context.surface()->size().height() - 2 * m_halfWidth) / 2;
            else if (m_4088.y() > 0)
                y = (2 * m_halfWidth - (m_surface.size().height() - m_context.surface()->size().height())) / 2;
            trace.info(textMoveBuffer);
            copyPoint(m_972 + CScreenPoint(x, y) - (area.origin() + m_3656), m_3640);
            m_target.m_values[0][2] += m_3640.x();
            m_target.m_values[1][2] += m_3640.y();
        }
        low = offsetOf(m_3540, m_target);
        high.m_x = m_surface.size().width() - low.x() - m_context.surface()->size().width();
        high.m_y = m_surface.size().height() - low.y() - m_context.surface()->size().height();
        int width = m_bufferWidth;
        if (m_4088.x() > 0)
            high.m_x += width;
        else if (m_4088.x() < 0)
            low.m_x += width;
        if (m_4088.y() > 0)
            high.m_y += width;
        else if (m_4088.y() < 0)
            low.m_y += width;
    } else {
        trace.info(textResetBuffer);
        resetBuffer(m_3540);
        low = offsetOf(m_3540, m_target);
        high.m_x = m_surface.size().width() - low.x() - m_context.surface()->size().width();
        high.m_y = m_surface.size().height() - low.y() - m_context.surface()->size().height();
    }
    m_3648 = 1;
}
