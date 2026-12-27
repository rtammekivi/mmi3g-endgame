/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdlPv=0x0807e414 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9SGGRColorC1Ev=0x092cf2e8 _ZN10SGGRLimitsC1ERK12SGGRPositionS2_=0x08d0b784 _ZN15CGGRDisplayListC1Ev=0x092ee908 _ZN9CGGRStripC1EPK11CGGRPolygoniP12CGGRColorJobRK9SGGRColor=0x092f4480 _ZN7CHBListI14TGeometryPointEC1Ei=0x09256c40 _ZN7CHBListI14TGeometryPointED1Ev=0x09256aac _ZN7CHBListI14TGeometryPointE6insertEiiPKS0_=0x09256f60 _ZN7CHBListI14TGeometryPointEixEi=0x09256cc8 _ZNK7CHBListI14TGeometryPointEixEi=0x09256cc8 _ZN8CGGRAreaC1EPK7CHBListI14TGeometryPointEP11CGGRAreaJobRK9SGGRColor=0x092f3ca8 */
#include "CGGRTile.h"
#include "CHBTrace.h"

struct SGGRPrimitiveTypes {
    int m_types[3];
};

extern const SGGRPrimitiveTypes primitiveTypes __asm__("d_09a06db0");

extern template class CHBList<TGeometryPoint>;

extern const CHBTraceInfo tracePrepare __asm__("d_09d8970c");
extern const CHBTraceInfo traceTouch __asm__("d_09d896e8");
extern const char textTouch[] __asm__("s_09a06dbc");

void CGGRTile::begin(SGGRDrawContext *context, int isMatrixLoaded) const
{
    context->m_scaleX = m_scales[0];
    context->m_scaleY = m_scales[1];
    context->m_modelView = m_modelView;
    if (isMatrixLoaded) {
        context->m_device->m_mutex.lock();
        context->m_graphics->pushMatrix();
        context->m_graphics->loadMatrix(context->m_modelView);
        context->m_device->m_mutex.unlock();
    }
    context->m_transform = m_viewTransform;
    context->m_screenTransform = m_screenTransform;
    context->m_indices = m_indices;
}

void CGGRTile::prepare()
{
    CHBTrace trace(&tracePrepare);
    if (m_isPrepared)
        hbAssertFailed(318, fileCGGRTile);
    if (m_data.isValid())
        loadElements();
    m_indices = new unsigned short[m_largestStrip + 1];
    m_isPrepared = 1;
}

void CGGRTile::addPolygon(int type, const CGGRPolygon *polygon, unsigned color, unsigned priority)
{
    if (color) {
        CGGRColorJob *job = colorJob(color, priority);
        if (job) {
            SGGRPrimitiveTypes types = primitiveTypes;
            SGGRColor fill;
            CGGRStrip *strip = new CGGRStrip(polygon, types.m_types[type], job, fill);
            m_strips.add(strip);
            if (polygon->m_pointCount > m_largestStrip)
                m_largestStrip = polygon->m_pointCount;
            m_limits.unite(strip->m_limits);
        }
    }
}

void CGGRTile::setTransform(const CGGRTransform &transform, const SGGRLimits &limits)
{
    m_transform = transform;
    CGGRTransform inverse = m_transform.inverse();
    SGGRPosition from = inverse * limits.m_from;
    SGGRPosition to = inverse * limits.m_to;
    m_limits = SGGRLimits(from, to);
}

void CGGRTile::touch(int index, const SGGRPosition &position, int vector, int mode)
{
    CHBTrace trace(&traceTouch);
    int x = position.m_x;
    trace.info(textTouch, index, x, position.m_y, vector);
    CGGRRouteMarker *marker = m_context->routeMarker();
    if (marker) {
        TGeometryPoint touched((const TGeometryPoint &)position);
        CGGRTransform inverse = m_transform.inverse();
        marker->touch(m_info.m_level, m_info.m_tile, index, vector, touched, inverse);
    }
    CGGRTileJob *touchedJob = job(index);
    if (touchedJob)
        touchedJob->touch(position, vector, m_transform, mode);
}

void CGGRTile::draw(SGGRDrawContext *context)
{
    CGGRTileJob *job = m_changedJobs;
    CGGRTransform modelView = *context->m_view * m_transform;
    context->m_modelView = modelView;
    context->m_scaleX = 1.0 / modelView.scaleX();
    context->m_scaleY = 1.0 / modelView.scaleY();
    context->m_transform = *context->m_screen * m_transform;
    while (job) {
        if (!job->pass())
            job->draw(context);
        job = job->next();
    }
}

void CGGRTile::drawTextured(SGGRDrawContext *context)
{
    if (!m_isPrepared)
        hbAssertFailed(447, fileCGGRTile);
    CGGRTransform modelView = *context->m_view * m_transform;
    context->m_modelView = modelView;
    CGGRTileJob *job = m_changedJobs;
    if (job) {
        context->m_indices = m_indices;
        do {
            if (job->pass() == 1)
                job->draw(context);
            job = job->next();
        } while (job);
    }
}

void CGGRTile::buildLists(SGGRDrawContext *context)
{
    drawTextured(context);
    delete m_texturedList;
    m_texturedList = new CGGRDisplayList;
    context->m_graphics->beginList(m_texturedList);
    draw(context);
    delete m_plainList;
    m_plainList = new CGGRDisplayList;
    context->m_graphics->beginList(m_plainList);
    m_scale = context->m_scale;
}

static inline void append(CHBList<TGeometryPoint> &points, const TGeometryPoint &point)
{
    points.insert(points.count(), 1, &point);
}

void CGGRTile::addArea(const CHBList<TGeometryPoint> &points, const CGGRAreaStyle *style, unsigned priority)
{
    int count = points.count();
    if (count == 1)
        hbAssertFailed(619, fileCGGRTile);
    CGGRAreaJob *job = polygonJob(style, priority);
    if ((unsigned)count > 1) {
        CHBList<TGeometryPoint> closed(count + 1);
        append(closed, TGeometryPoint());
        for (unsigned i = 0; i < (unsigned)count; i++)
            append(closed, points[i]);
        SGGRColor color;
        CGGRArea *area = new CGGRArea(&closed, job, color);
        job->add(area);
    }
}
