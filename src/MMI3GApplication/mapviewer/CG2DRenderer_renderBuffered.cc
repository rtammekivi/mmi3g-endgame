/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc atexit=0x0804bfac __tcf_0=0x09312e50 _ZGVZ12scrollBufferP12CG2DRendererE4none=0x09d8a370 _ZZ12scrollBufferP12CG2DRendererE4none=0x09d8a4c8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZNK7CHBListIiEixEi=0x080d3950 _ZN13CG3DRectangleC1Ev=0x08d0b728 _ZNK13CG3DRectangle4sizeEv=0x08d0bab8 _ZN17SGGRRenderOptionsC1Ev=0x0931fa94 _ZN8CGAGLQnx15recreateSurfaceEP12CGSurfaceQnxi=0x08d085b0 _ZNK12CGSurfaceQnx7isReadyEv=0x08d067f0 .text.FUN_09312e50=0x09312e50 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN11CScreenRectC1Ev=0x080bbd60 _ZN16CG2DTileListBaseC2Ev=0x0805f2ec _ZN16CG2DTileListBaseD2Ev=0x0805f374 */
#include "CG2DRenderer.h"
#include "CGGROpenGL.h"
#include "CGGR2DRenderJob.h"
#include "CGAGLQnx.h"
#include "CHBTrace.h"

extern "C" double sqrt(double value) __asm__("FUN_08048dcc");

extern const CHBTraceInfo traceRender __asm__("d_09d8a4bc");
extern const CHBTraceInfo traceRenderWithBuffer __asm__("d_09d8a4b0");
extern const CHBTraceInfo traceResetBuffer __asm__("d_09d8a468");
extern const CHBTraceInfo traceResetBufferMainPart __asm__("d_09d8a45c");
extern const CHBTraceInfo traceClearValidBufferRect __asm__("d_09d8a3c0");
extern const CHBTraceInfo traceCheckNewTiles __asm__("d_09d8a474");
extern const CHBTraceInfo traceUpdateRenderingNaming __asm__("d_09d8a3b4");
extern const char textTileCount[] __asm__("s_09a0d16c");
extern const char textScale[] __asm__("s_09a0d180");
extern const char textNotScrolling[] __asm__("s_09a0d19c");

template <> const int &CHBList<int>::operator[](int i) const;

struct SG2DFactory {
    int m_0[251];
    int m_isDouble;
    int m_1008[2];
    int m_hasTiles;
};

class CG2DStyleAreas {
public:
    void setPass(int pass) __asm__("FUN_092723c4");
};

struct SG2DStyle {
    int m_0[320];
    CG2DStyleAreas m_areas;
};

struct CG2DTileListBase {
    CG2DTileListBase();
    ~CG2DTileListBase();

    int m_count;
    int m_capacity;
    CGGRTile **m_data;
    CGGRTile *m_default;
};

class CG2DTileList : public CG2DTileListBase {
public:
    CG2DTileList() { m_default = 0; }
    void reserve(int count) __asm__("FUN_08077440");
    void append(CGGRTile *tile) { insert(m_count, 1, &tile); }

private:
    void insert(int index, int count, CGGRTile *const *tiles) __asm__("FUN_0805f480");
};

static inline int isEmpty(const CScreenRect &area)
{
    return !(area.size().width() && area.size().height());
}

static inline int isDifferent(const CScreenPoint &a, const CScreenPoint &b)
{
    return a.x() != b.x() || a.y() != b.y();
}

static inline int isEmpty(const CG3DRectangle &area)
{
    return !(area.left() < area.right() && area.top() < area.bottom());
}

static inline int hasExtent(const CG3DRectangle &area)
{
    return area.left() < area.right() || area.top() < area.bottom();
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

inline void CG2DRenderer::resetBufferMainPart()
{
    CHBTrace trace(&traceResetBufferMainPart);
    clearValidBufferRect();
    m_buffer.reset(this, m_target, m_3912);
}

inline void CG2DRenderer::updateRenderingNaming(const CScreenRect &area, const CScreenRect &shown, const SGGRRenderOptions &options)
{
    CHBTrace trace(&traceUpdateRenderingNaming);
    CG2DTileList tiles;
    CG2DTileList &list = tiles;
    unsigned count = ((CGGROpenGL *)m_context.m_factory)->tileCount();
    list.reserve(count);
    for (unsigned i = 0; i < count; i++) {
        CGGRTile *tile = ((CGGROpenGL *)m_context.m_factory)->tile(i);
        if (tile)
            list.append(tile);
    }
    m_buffer.update(this, tiles, area, shown, options);
}

static inline void growInto(CG3DRectangle &area, CScreenRect &target)
{
    ((SGGRDirtyArea &)area).grow(1);
    CGPixel size = area.size();
    target = CScreenRect(CScreenPoint(area.left(), area.top()), CScreenSize(size.x(), size.y()));
}

inline void CG2DRenderer::checkNewTiles()
{
    if (isEmpty(m_validRect))
        return;
    CHBTrace trace(&traceCheckNewTiles);
    CG3DRectangle ready;
    CG3DRectangle area;
    unsigned changes;
    newTilesArea(ready, area, changes);
    if (!isEmpty(area) || hasExtent(ready)) {
        CScreenRect shown;
        if (!isEmpty(area)) {
            growInto(area, shown);
        }
        CScreenRect updated;
        if (hasExtent(ready)) {
            growInto(ready, updated);
        }
        SGGRRenderOptions options;
        if (m_styles) {
            options.m_flags = m_styles->m_mode;
            options.m_kind = (unsigned)m_styles->m_camera.pose().zoom();
            options.m_layers = changes;
        }
        updateRenderingNaming(updated, shown, options);
        if (!isEmpty(updated))
            m_3532 = 1;
    }
}

inline void CG2DRenderer::recreateBuffer()
{
    CGMemTrackerScope scope(textMap);
    m_buffer.release(this);
    m_buffer.clear();
    int configuration = (*m_configurations)[2];
    m_context.graphics()->setConfiguration(configuration);
    m_context.graphics()->recreateSurface(&m_surface, ((const SG2DFactory *)m_context.m_factory)->m_isDouble ^ 1);
    m_context.graphics()->activate();
    m_buffer.create(this, 0);
    m_3996 = 0;
}

inline void CG2DRenderer::collectTiles()
{
    m_visibleTiles.clear();
    unsigned tileCount = ((CGGROpenGL *)m_context.m_factory)->tileCount();
    for (unsigned i = 0; i < tileCount; i++) {
        CGGRTile *tile = ((CGGROpenGL *)m_context.m_factory)->tile(i);
        if (tile && !tile->m_68)
            m_visibleTiles.append(tile);
    }
}

inline void CG2DRenderer::updateValidRect(const CG2DTransform &view)
{
    if (isEmpty(m_validRect)) {
        m_3640 = nullScreenPoint;
        if (!m_3636)
            resetBuffer(view);
    }
}

static inline void scrollBuffer(CG2DRenderer *renderer)
{
    static const CScreenPoint none(0, 0);
    if (isDifferent(renderer->m_3640, nullScreenPoint)) {
        renderer->m_validRect.m_origin += renderer->m_3640;
        renderer->m_validRect.clip(CScreenRect(nullScreenPoint, renderer->m_surface.size()));
        renderer->m_buffer.scroll(renderer, renderer->m_3640);
        renderer->m_3640 = none;
    }
}

inline void CG2DRenderer::renderWithBuffer(const CG2DTransform &view, unsigned changes)
{
    CHBTrace bufferTrace(&traceRenderWithBuffer);
    bufferTrace.info(textScale, sqrt(view.m_values[0][0] * view.m_values[0][0] + view.m_values[1][0] * view.m_values[1][0]));
    if (m_styles && !m_styles->m_520 && m_4056) {
        bufferTrace.info(textNotScrolling);
        m_styles->setPois(-1);
    }
    m_3536 = 0;
    if (m_3996) {
        recreateBuffer();
    }
    if (!m_surface.isReady())
        return;
    collectTiles();
    m_3540 = view;
    m_3532 = changes;
    updateValidRect(view);
    scrollBuffer(this);
    if (m_3636) {
        resetBufferMainPart();
        m_3636 = 0;
    }
    if (m_styles)
        ((SG2DStyle *)m_styles->m_style)->m_areas.setPass((unsigned)m_hasTiles >> 6 & 1);
    checkNewTiles();
    renderChanges();
}

int CG2DRenderer::render(CGGRTile *const *tiles, unsigned count, const CGGlobeCamera &camera, unsigned changes, int isForced, SGGlobeStyles *styles)
{
    CHBTrace trace(&traceRender);
    trace.info(textTileCount, count);
    m_redrawDelay = m_hasTiles ? 60 : 0;
    m_styles = styles;
    int isMapStyleMissing = !m_mapStyle && styles;
    if (isMapStyleMissing)
        m_mapStyle = styles->m_mapStyle;
    int isStyleMissing = !m_style && styles;
    if (isStyleMissing)
        m_style = styles->m_style;
    if (styles)
        m_heading = styles->m_camera.pose().heading();
    if (!m_3648)
        hbAssertFailed(245, fileCG2DRenderer);
    m_3648 = 0;
    renderWithBuffer(*(const CG2DTransform *)camera.viewMatrix(), changes);
    CScreenPoint &offset = m_3692;
    offset.m_x = (int)((const CG2DTransform *)camera.viewMatrix())->x();
    offset.m_y = (int)((const CG2DTransform *)camera.viewMatrix())->y();
    int isRendered = 1;
    m_areVerticesEmpty = !isRendered;
    return isRendered;
}
