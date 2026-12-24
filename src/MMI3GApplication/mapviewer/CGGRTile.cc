/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znwj=0x0807e738 _ZN18CGGRPatternAreaJobC1EjP8CGGRTilePK13CGGRAreaStyle=0x09320674 _ZN17CGGRSmoothAreaJobC1EjP8CGGRTilePK13CGGRAreaStyle=0x0932008c _ZN11CGGRAreaJobC1EjP8CGGRTilePK13CGGRAreaStyle=0x09320a8c _ZN18CGGRSmoothColorJobC1EjP8CGGRTilej=0x092ecbc0 _ZN12CGGRColorJobC1EjP8CGGRTilej=0x092f22dc _ZN9SGGRColorC1Ej=0x092cf2fa _ZN9CGGRStripC1EPK10SGGRVertexjiP12CGGRColorJobRK9SGGRColor=0x092f4544 */
#include "CGGRTile.h"

enum { GL_TRIANGLES = 4, GL_TRIANGLE_STRIP = 5, GL_TRIANGLE_FAN = 6, GL_SHORT = 0x1402, GL_FLOAT = 0x1406 };

void glVertexPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_0804b5b8");
void glTexCoordPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_08048c44");
double squareRoot(double value) __asm__("FUN_08048dcc");

SGGRPosition CGGRTransform::operator*(const SGGRPosition &position) const
{
    return SGGRPosition((int)(m_values[0][0] * position.m_x + m_values[0][1] * position.m_y + m_values[0][2]),
                        (int)(m_values[1][0] * position.m_x + m_values[1][1] * position.m_y + m_values[1][2]));
}

double CGGRTransform::scale() const
{
    double x = m_values[0][0] * m_values[0][0] + m_values[1][0] * m_values[1][0];
    double y = m_values[0][1] * m_values[0][1] + m_values[1][1] * m_values[1][1];
    if (y > x)
        return squareRoot(x);
    return squareRoot(y);
}

void CGGRTile::releaseJobs()
{
    while (m_jobs) {
        CGGRTileJob *next = m_jobs->next();
        delete m_jobs;
        m_jobs = next;
    }
    m_lastJob = 0;
}

int CGGRTile::addVertex(int, unsigned short x, unsigned short y, unsigned short flags)
{
    unsigned short *vertex = &m_vertices->m_x;
    if (vertex) {
        *vertex++ = x;
        *vertex++ = y;
        *vertex = flags;
        m_vertices++;
    }
    return 1;
}

CGGRAreaJob *CGGRTile::areaJob(const CGGRAreaStyle *style, unsigned priority)
{
    if (!m_areaJob || m_areaJob->style() != style || m_areaJob->priority() != priority) {
        CGGRAreaJob *job;
        if (m_context->isSmooth()) {
            if (style->hasPattern())
                job = new CGGRPatternAreaJob(priority, this, style);
            else
                job = new CGGRSmoothAreaJob(priority, this, style);
        } else {
            job = new CGGRAreaJob(priority, this, style);
        }
        job->setData(m_data);
        addJob(job);
        m_areaJob = job;
        m_colorJob = 0;
    }
    return m_areaJob;
}

CGGRColorJob *CGGRTile::colorJob(unsigned color, unsigned priority)
{
    if (!m_colorJob || m_colorJob->color() != color || m_colorJob->priority() != priority) {
        CGGRColorJob *job;
        if (m_context->isSmooth())
            job = new CGGRSmoothColorJob(priority, this, color);
        else
            job = new CGGRColorJob(priority, this, color);
        addJob(job);
        m_colorJob = job;
        m_areaJob = 0;
    }
    return m_colorJob;
}

int CGGRTile::isUpToDate(float scale)
{
    return m_data->m_owner->state()->m_kind || !m_context->isSmooth() || scale == m_scale;
}

SGGRPosition SGGRLimits::corner(unsigned corner) const
{
    return SGGRPosition((corner >> 1) & 1 ? m_to.m_x : m_from.m_x, corner & 1 ? m_to.m_y : m_from.m_y);
}

void CGGRTile::bindTextured(SGGRDrawContext *context)
{
    context->m_device->m_mutex.lock();
    m_context->m_buffer.bind(m_texturedBuffer);
    glVertexPointer(2, GL_FLOAT, 16, m_context->m_buffer.vertices());
    glTexCoordPointer(2, GL_FLOAT, 16, m_context->m_buffer.vertices() + 8);
    context->m_device->m_mutex.unlock();
}

void CGGRTile::bindPlain(SGGRDrawContext *context)
{
    context->m_device->m_mutex.lock();
    m_context->m_buffer.bind(m_plainBuffer);
    glVertexPointer(2, GL_SHORT, 4, m_context->m_buffer.vertices());
    context->m_device->m_mutex.unlock();
}

void CGGRTile::addStrip(int type, unsigned count, const SGGRVertex *vertices, CGGRColorJob *job, const SGGRColor &color)
{
    if (count > 2) {
        CGGRStrip *strip = new CGGRStrip(vertices, count, type, job, color);
        m_strips.add(strip);
        if (count > m_largestStrip)
            m_largestStrip = count;
    }
}

void CGGRTile::addStrips(unsigned color, unsigned count, const SGGRVertex *vertices, const SGGRColor &fill, unsigned priority)
{
    unsigned index = 0;
    CGGRColorJob *job = colorJob(color, priority);
    unsigned start = 0;
    int type = GL_TRIANGLES;
    if (vertices) {
        do {
            if (vertices[index].m_flags & SGGRVertex::IsRestart) {
                if (index)
                    addStrip(type, index - start, vertices + start, job, fill);
                type = GL_TRIANGLES;
                if (vertices[index].m_flags & 1)
                    type = GL_TRIANGLE_FAN;
                else if ((vertices[index].m_flags >> 1) & 1)
                    type = GL_TRIANGLE_STRIP;
                start = index;
            }
            index++;
        } while (index < count);
        addStrip(type, index - start, vertices + start, job, fill);
    }
}

void CGGRTile::addBuilding(unsigned index)
{
    unsigned short element = index;
    SGGRElementAttribute attribute;
    m_data->m_geometry->describe(element, &attribute);
    SGGRColor fill(attribute.m_color);
    int height = m_data->m_geometry->property(element, 4);
    if (attribute.m_class == SGGRElementAttribute::IsBuilding && m_styles) {
        CGGRPolygonStyle &style = m_styles->m_polygons.style(&attribute, height);
        unsigned pointCount = attribute.m_pointCount;
        if (pointCount > 2) {
            const SGGRVertex *vertices = m_vertices;
            m_data->m_geometry->points(element, 0, 1, this);
            addStrips(style.color(), pointCount, vertices, fill, attribute.m_priority);
        }
    }
}

int CGGRTile::isReady() const
{
    if (!m_data.isValid())
        return 1;
    int kind = m_data->m_owner->state()->m_kind;
    return kind == 0 || kind == 2 || kind == 3;
}

CGGRTileJob *CGGRTile::job(unsigned index) const
{
    CGGRTileJob *job = m_jobs;
    for (unsigned i = 0; i < index; i++) {
        if (!job)
            break;
        job = job->next();
    }
    return job;
}

void CGGRTile::highlight(int index, int color, CGGROpenGL *renderer)
{
    CGGRRouteMarker *marker = m_context->routeMarker();
    if (marker)
        marker->setRoute(m_info.m_level, m_info.m_tile, index, color);
    CGGRTileJob *highlighted = job(index);
    if (highlighted)
        highlighted->highlight(color, m_transform, renderer);
}

void CGGRTile::drawBounds(CGGRPainter *painter, SGGRColor color, int width) const
{
    SGGRPosition from = m_transform * m_limits.m_from;
    SGGRPosition to = m_transform * m_limits.m_to;
    painter->drawRectangle(from, to, color, width);
}
