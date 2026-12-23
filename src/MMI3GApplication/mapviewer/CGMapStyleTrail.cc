/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memset=0x0804b7cc sprintf=0x0804bf58 _ZN10CGMapStyleC2EP17CGMapPointContext=0x0926b9c8 _ZTV15CGMapStyleTrail=0x099fc198 _ZN15CGMapStyleTrailC1EP17CGMapPointContexti=0x09271238 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI14TGeometryPointEC1Ev=0x09271760 _ZN7CHBListI14TGeometryPointED1Ev=0x09256aac _ZN7CHBListI14TGeometryPointEC2Ev=0x09271760 _ZN7CHBListI14TGeometryPointED2Ev=0x09256aac memcpy=0x08049910 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGMapStyleTrail.h"
#include "CGMapStyleTrailDrawing.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceToRelative __asm__("d_09d8564c");
extern const CHBTraceInfo traceDrawTemp __asm__("d_09d85658");
extern const char s_099fc1e8[] __asm__("s_099fc1e8");
extern const char s_099fc208[] __asm__("s_099fc208");
extern const char s_099fc240[] __asm__("s_099fc240");
extern const char s_099fc25c[] __asm__("s_099fc25c");
extern const char s_099fc28c[] __asm__("s_099fc28c");
extern const char s_099fc1b8[] __asm__("s_099fc1b8");
extern const SGMapLineStyles defaultTrailStyles __asm__("d_09d855a4");

extern "C" int sprintf(char *target, const char *format, ...);

CGMapStyleTrail::CGMapStyleTrail(CGMapPointContext *context, int id) : CGMapStyle(context), m_id(id), m_name()
{
    m_lineStyle = ((CGMapLineDevice *)context->m_device)->allocateLineStyle(defaultTrailStyles);
    m_entryCount = 0;
    m_entries = 0;
    m_traces = 0;
    sprintf(m_name, s_099fc1b8, id);
}

int CGMapStyleTrail::enableLine(int isEnabled)
{
    int isChanged = 0;
    if (m_isEnabled != isEnabled && m_traces) {
        m_isEnabled = isEnabled;
        isChanged = 1;
        update(0, 0, 1, 0);
    }
    return isChanged;
}

TGeometryPoint CGMapStyleTrail::toRelative(const SGMapTrailPoint &point, const SGMapTrailOrigin &origin)
{
    CHBTrace trace(&traceToRelative);
    return TGeometryPoint((point.m_x - origin.m_x) >> origin.m_shift, (point.m_y - origin.m_y) >> origin.m_shift);
}

void CGMapStyleTrail::drawTemp(unsigned short shape, const SGMapTrailPoint &end, SGMapTrailView *view, const SGMapTrailTilePtr &tile,
                               const SGMapTrailOrigin &origin)
{
    CHBTrace trace(&traceDrawTemp);
    int count = (unsigned short)tile->m_geometry->pointCount(shape);
    if (count <= 1) {
        trace.warning(s_099fc1e8, count);
        return;
    }
    SGMapTrailPoint *elements = new SGMapTrailPoint[count];
    unsigned short read = readPoints(tile->geometry(), shape, 0, 0, count, elements);
    trace.info(s_099fc208, tile->level(), tile->id(), tile->m_tile, read, count, shape);
    CGMapTrailPointList points;
    if (view->m_renderer.m_device->brunnels()) {
        float scale = tile->m_description->info()->m_scale;
        if (view->m_renderer.m_device->brunnels()->addTrail(tile, shape, 0, scale, elements, read, m_lineStyle)) {
            trace.info(s_099fc240);
            delete[] elements;
            view->m_renderer.m_device->drawLine(points, m_lineStyle, 0);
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
    for (int i = 0; i != read; i++) {
        points.append(toRelative(elements[i], origin));
        if (i)
            trace.info(s_099fc25c, previous.m_x, previous.m_y, elements[i].m_x, elements[i].m_y, i, points[points.count() - 1].x(),
                       points[points.count() - 1].y());
        else
            trace.info(s_099fc28c, points[points.count() - 1].x(), points[points.count() - 1].y());
        previous = elements[i];
    }
    if (end.m_x || end.m_y)
        points.append(toRelative(end, origin));
    delete[] elements;
    view->m_renderer.m_device->drawLine(points, m_lineStyle, 0);
}
