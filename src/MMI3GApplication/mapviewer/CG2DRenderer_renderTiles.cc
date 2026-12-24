/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN11CScreenRectC1ERKS_=0x08121ba0 _ZN11CScreenRectC1Ev=0x080bbd60 _ZN21CGGRInstanceGroupListD2Ev=0x0805f374 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CG3DRectangleSetC1Ev=0x08d0b770 _ZN16CG3DRectangleSetD1Ev=0x08d0b64c _ZN16CG3DRectangleSet3addERK13CG3DRectangle=0x08d0cb90 _ZN13CG3DRectangleC1ERK11CScreenRect=0x08d0b6cc _ZNK13CG3DRectangle4sizeEv=0x08d0bab8 _ZNK7CHBListI13CG3DRectangleEixEi=0x09313a08 _ZN7CHBListIP22CGGRImageInstanceGroupEixEi=0x093080cc _ZNK7CHBListIP22CGGRImageInstanceGroupEixEi=0x0805f3e4 _ZN7CHBListIP22CGGRImageInstanceGroupE6insertEiiPKS1_=0x0805f480 _ZN21CGGRInstanceGroupListC2Ei=0x08072908 _ZN8CGAGLQnx11setClippingEP12CGSurfaceQnxRK11CScreenRect=0x08d09500 _ZN8CGAGLQnx15disableClippingEP12CGSurfaceQnx=0x08d09680 _ZN15CGBatchRenderer5startEv=0x08d10964 _ZN15CGBatchRenderer4stopEv=0x08d10e2c */
#include "CG2DRenderer.h"
#include "CGGR2DRenderJob.h"
#include "CGGRTileRenderer.h"
#include "CG3DRectangleSet.h"
#include "CGAGLQnx.h"
#include "CGBatchRenderer.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceDoRender __asm__("d_09d8a3f0");
extern const CHBTraceInfo traceRenderImageInstanceGroupsWithoutRedraw __asm__("d_09d8a3a8");
extern const char textGroups[] __asm__("s_09a0d1bc");

int isOverlapping(CG3DRectangleList &rectangles, const CG3DRectangle &area) __asm__("FUN_09316cf0");
CScreenRect &intersectArea(CScreenRect &area, const CScreenRect &other) __asm__("FUN_08d51ac0");

template <> const CG3DRectangle &CG3DRectangleList::operator[](int index) const;
template <> CGGRImageInstanceGroup *const &CG2DGroupList::operator[](int index) const;

static inline CScreenRect screenRect(const CG3DRectangle &rectangle)
{
    CGPixel size = rectangle.size();
    return CScreenRect(CScreenPoint(rectangle.left(), rectangle.top()), CScreenSize(size.x(), size.y()));
}

static inline CScreenSize screenSize(const CGPixel &size)
{
    return CScreenSize(size.x(), size.y());
}

static inline void setArea(CScreenRect &area, const CG3DRectangle &rectangle)
{
    CGPixel size = rectangle.size();
    area = CScreenRect(CScreenPoint(rectangle.left(), rectangle.top()), CScreenSize(size.x(), size.y()));
}

static inline void append(CG2DGroupList &groups, CGGRImageInstanceGroup *group)
{
    groups.insert(groups.m_count, 1, &group);
}

__attribute__((always_inline)) inline void CG2DRenderer::renderGroupsWithoutRedraw(const CG3DRectangleSet &areas, const CG2DGroupList &groups)
{
    CHBTrace trace(&traceRenderImageInstanceGroupsWithoutRedraw);
    int groupCount = groups.count();
    if (groupCount > 0) {
        const CG3DRectangleList &rectangles = areas.rectangles();
        int count = rectangles.count();
        trace.info(textGroups, groupCount, count);
        m_buffer.beginDrawing(&m_surface);
        for (int i = 0; i < count; i++) {
            CScreenRect area;
            setArea(area, rectangles[i]);
            m_context.graphics()->setClipping(&m_surface, area);
            if (m_context.graphics()->pixelFormat())
                batchRenderer.start();
            for (int j = 0; j < groupCount; j++)
            {
                CGGRImageInstanceGroup *group = groups[j];
                renderGroupShadows(group, area);
            }
            for (int j = 0; j < groupCount; j++)
            {
                CGGRImageInstanceGroup *group = groups[j];
                renderGroup(group, area);
            }
            if (m_context.graphics()->pixelFormat())
                batchRenderer.stop();
        }
        m_context.graphics()->disableClipping(&m_surface);
        if (m_context.m_surface->kind() == 3 || m_context.m_surface->kind() == 0)
            m_painter->unused11();
        m_buffer.endDrawing(&m_surface);
    }
}

__attribute__((always_inline)) inline int CG2DRenderer::renderOverlapped(CGGRImageInstanceGroup *group, int kind, const CScreenRect &area, CG3DRectangleSet &areas)
{
    int last = m_groups.count() - 1;
    for (int i = kind + 1; i <= last; i++) {
        CG2DGroupList &groups = m_groups[i].m_value;
        int count = groups.count();
        for (int j = 0; j < count; j++) {
            CGGRImageInstanceGroup *other = groups[j];
            if (other) {
                if (other->isRedrawNeeded())
                    break;
                if (other->isOverlapping(*group)) {
                    render(area);
                    areas.subtract(CG3DRectangle(area));
                    return 1;
                }
            }
        }
    }
    return 0;
}

void CG2DRenderer::renderTiles(const CGGRTileList &tiles, CG3DRectangleSet &plain, CG3DRectangleSet &shadowed, const CScreenRect &area,
    const CGGRCancelFlag &cancelFlag, SGGRRenderOptions &options)
{
    CHBTrace trace(&traceDoRender);
    reinterpret_cast<CGGRTileRenderer &>(m_surfaces).setTiles(tiles);
    m_cancelFlag = &cancelFlag;
    const CG3DRectangleList &tileAreas = shadowed.rectangles();
    int tileAreaCount = tileAreas.count();
    for (int i = 0; i < tileAreaCount; i++) {
        CScreenRect tileArea;
        setArea(tileArea, tileAreas[i]);
        doNaming(tiles, options, tileArea);
        options.m_flags &= ~16;
    }
    CG3DRectangleSet remaining;
    CG3DRectangleSet &areas = remaining;
    remaining.add(CG3DRectangle(m_updateRect));
    const CG3DRectangleList &plainAreas = plain.rectangles();
    int plainAreaCount = plainAreas.count();
    for (int i = 0; i < plainAreaCount; i++) {
        CScreenRect plainArea;
        setArea(plainArea, plainAreas[i]);
        render(plainArea);
        remaining.subtract(CG3DRectangle(plainArea));
    }
    if (tileAreaCount > 0 && !cancelFlag.isSet()) {
        CScreenPoint offset = viewOffset();
        CGGRInstanceGroups groups(m_groupCount);
        int kindCount = m_groups.count();
        for (int i = 0; i < kindCount; i++) {
            CG2DGroupList &kindGroups = m_groups[i].m_value;
            int count = kindGroups.count();
            for (int j = 0; j < count; j++) {
                CGGRImageInstanceGroup *group = kindGroups[j];
                if (group && group->isRedrawNeeded()) {
                    CScreenRect groupArea(group->bounds());
                    groupArea.m_origin += offset;
                    intersectArea(groupArea, m_updateRect);
                    if (isOverlapping(remaining, CG3DRectangle(groupArea))) {
                        if (!renderOverlapped(group, i, groupArea, remaining))
                            append(groups, group);
                    }
                    group->clearRedraw();
                }
            }
        }
        renderGroupsWithoutRedraw(areas, groups);
    }
    m_cancelFlag = 0;
    m_buffer.lock(m_tileMutex);
    m_updateRect = area;
    m_scrollState.m_bufferArea = CScreenRect(CScreenPoint(0, 0), *(const CScreenSize *)&m_surface);
    m_buffer.unlock(m_tileMutex);
}
