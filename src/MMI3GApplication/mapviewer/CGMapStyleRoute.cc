/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 memset=0x0804b7cc _ZN7CHBListI14TGeometryPointEC1Ev=0x09271760 _ZN7CHBListI14TGeometryPointED1Ev=0x09256aac _ZN7CHBListI14TGeometryPointEC2Ev=0x09271760 _ZN7CHBListI14TGeometryPointED2Ev=0x09256aac _ZN7CHBListI14TGeometryPointE6resizeEiRKS0_=0x09256ee4 _ZN7CHBListI15SGMapTrailPointE6insertEiiPKS0_=0x0927c4b8 _ZN7CHBListI15SGMapTrailPointE6resizeEiRKS0_=0x0927c2d4 _ZN7CHBListI15SGMapTrailPointEixEi=0x0927be50 _ZN7CHBListI15SGMapTrailPointE7reserveEi=0x0927c260 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGMapStyleRoute.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceToRelative __asm__("d_09d85880");
extern const CHBTraceInfo traceDrawTemp __asm__("d_09d85874");
extern const char s_099fcf80[] __asm__("s_099fcf80");
extern const char s_099fcfa0[] __asm__("s_099fcfa0");
extern const char s_099fcfe4[] __asm__("s_099fcfe4");
extern const char s_099fd000[] __asm__("s_099fd000");
extern const char s_099fd030[] __asm__("s_099fd030");
extern const char s_099fd048[] __asm__("s_099fd048");

template <> void hbListCopy(SGMapTrailPoint *target, const SGMapTrailPoint *source, int count) __asm__("FUN_0927c1e4");
template void CHBList<SGMapTrailPoint>::reserve(int count);

TGeometryPoint CGMapStyleRoute::toRelative(const SGMapTrailPoint &point, const SGMapTrailOrigin &origin)
{
    CHBTrace trace(&traceToRelative);
    return TGeometryPoint((point.m_x - origin.m_x) >> origin.m_shift, (point.m_y - origin.m_y) >> origin.m_shift);
}

void CGMapStyleRoute::append(const SGMapTrailPoint &point, CGMapRoutePointList &points, CGMapRouteElementList &elements, SGMapTrailOrigin origin)
{
    points.append(toRelative(point, origin));
    elements.append(point);
}

void CGMapStyleRoute::drawTemp(unsigned short shape, int style, const SGMapTrailPoint &end, SGMapTrailView &view, const SGMapTrailTilePtr &tile,
                               const SGMapTrailOrigin &origin)
{
    CHBTrace trace(&traceDrawTemp);
    int count = (unsigned short)tile->m_geometry->pointCount(shape);
    if (count <= 1) {
        trace.warning(s_099fcf80, count);
        return;
    }
    SGMapTrailPoint *elements = new SGMapTrailPoint[count];
    unsigned short read = readPoints(tile->geometry(), shape, 0, 0, count, elements);
    trace.info(s_099fcfa0, tile->level(), tile->id(), tile->m_tile, read, count, shape, style);
    CGMapTrailPointList points;
    if (view.m_renderer.m_device->brunnels()) {
        if (view.m_renderer.m_device->brunnels()->addTrail(tile, shape, style, view.camera().scale(), elements, read, m_lineStyle)) {
            trace.info(s_099fcfe4);
            delete[] elements;
            view.m_renderer.m_device->drawLine(points, m_lineStyle, style);
            return;
        }
    }
    SGMapTrailPoint previous;
    previous.m_x = 0;
    previous.m_y = 0;
    previous.m_z = 0;
    previous.m_12 = 0;
    previous.m_14 = 0;
    points.reserve(count + 1);
    int i;
    for (i = 0; i != read; i++) {
        points.append(toRelative(elements[i], origin));
        if (i)
            trace.info(s_099fd000, previous.m_x, previous.m_y, elements[i].m_x, elements[i].m_y, i, points[points.count() - 1].x(),
                       points[points.count() - 1].y());
        else
            trace.info(s_099fd030, points[points.count() - 1].x(), points[points.count() - 1].y());
        previous = elements[i];
    }
    if (end.m_x || end.m_y) {
        points.append(toRelative(end, origin));
        trace.info(s_099fd048, elements[i].m_x, elements[i].m_y, end.m_x, end.m_y);
    }
    delete[] elements;
    view.m_renderer.m_device->drawLine(points, m_lineStyle, style);
}

void CGMapStyleRoute::drawPart(CGMapTrailDevice *device, const SGMapTrailTilePtr &tile, int &shape, int style, CGMapRoutePointList &points,
                               CGMapRouteElementList &elements)
{
    int hasBrunnels = device->brunnels() != 0;
    if (hasBrunnels) {
        int count = elements.count();
        SGMapTrailPoint *copy = new SGMapTrailPoint[count];
        for (int i = 0; i < count; i++)
            copy[i] = elements[i];
        float scale = tile->m_description->info()->m_scale;
        int isDrawn = device->brunnels()->addTrail(tile, shape, style, scale, copy, count, m_lineStyle);
        delete[] copy;
        if (isDrawn)
            points.clear();
    }
    shape++;
    device->drawLine(points, m_lineStyle, style);
    points.clear();
    elements.clear();
}
