/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memset=0x0804b7cc sprintf=0x0804bf58 _ZN10CGMapStyleC2EP17CGMapPointContext=0x0926b9c8 _ZTV15CGMapStyleTrail=0x099fc198 _ZN15CGMapStyleTrailC1EP17CGMapPointContexti=0x09271238 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI14TGeometryPointEC1Ev=0x09271760 _ZN7CHBListI14TGeometryPointED1Ev=0x09256aac _ZN7CHBListI14TGeometryPointEC2Ev=0x09271760 _ZN7CHBListI14TGeometryPointED2Ev=0x09256aac memcpy=0x08049910 _ZN11CGNameColorC1Ej=0x08cf939e _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZN15SGMapLineStylesC1Ev=0x09336a00 _ZN14CGMapLineRangeD1Ev=0x0926a294 _ZN14CGMapLineFlagsD1Ev=0x0926a286 */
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
extern const char s_099fc1c0[] __asm__("s_099fc1c0");
extern const char s_099fc1c8[] __asm__("s_099fc1c8");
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

void CGMapStyleTrail::update(int isStyleChanged, int scale, int isForced, int isEnabledChanged)
{
    int isReload = isStyleChanged == 1 || isForced == 1;
    if (isReload) {
        m_context->m_path.set(s_099fc1c0, 3);
        m_context->m_path.set(m_name, 5);
        m_context->m_path.set(s_099fc1c8, 6);
        m_entryCount = m_context->m_properties.traces(m_context->m_path, &m_entries);
    }
    if (m_entries) {
        const SGMapStyleTraces *previous = isForced ? 0 : m_traces;
        unsigned i = 0;
        m_traces = 0;
        for (; i < m_entryCount; i++) {
            if (m_context->m_scale >= m_entries[i].m_from && m_context->m_scale <= m_entries[i].m_to) {
                m_traces = &m_entries[i].m_traces;
                break;
            }
        }
        int isUpdated = m_traces != previous || isEnabledChanged == 1;
        if (isUpdated) {
            SGMapLineStyles styles;
            if (!m_traces) {
                styles.m_middleLine.m_isEnabled = 0;
                styles.m_topLine.m_isEnabled = 0;
                styles.m_bottomLine.m_isEnabled = 0;
            } else {
                styles.m_middleLine.m_width = m_traces->m_line.m_width;
                styles.m_middleLine.m_borderWidth = m_traces->m_line.m_borderWidth;
                styles.m_middleLine.m_colors[0] = CGNameColor(m_traces->m_line.m_color);
                styles.m_middleLine.m_colors[1] = CGNameColor(m_traces->m_line.m_borderColor);
                m_context->adjustColor((unsigned &)styles.m_middleLine.m_colors[0], 1);
                m_context->adjustColor((unsigned &)styles.m_middleLine.m_colors[1], 1);
                styles.m_middleLine.m_pattern = 0;
                if (m_traces->m_line.m_flags >> 3 & 1)
                    styles.m_middleLine.m_pattern = m_context->pattern(m_traces->m_line.m_pattern);
                styles.m_middleLine.m_isEnabled = m_isEnabled;
                if (m_traces->m_line.m_flags & 1)
                    styles.m_middleLine.m_direction = CGMapLineDirection(0.0f);
                if (m_traces->m_line.m_flags >> 1 & 1)
                    styles.m_middleLine.m_direction = CGMapLineDirection(1.0f);
                if (m_traces->m_line.m_flags >> 2 & 1)
                    styles.m_middleLine.m_direction = CGMapLineDirection(-1.0f);
                styles.m_middleLine.m_isRounded = (m_traces->m_line.m_flags & 22) >> 4;

                styles.m_bottomLine.m_width = m_traces->m_background.m_width;
                styles.m_bottomLine.m_borderWidth = m_traces->m_background.m_borderWidth;
                styles.m_bottomLine.m_colors[0] = CGNameColor(m_traces->m_background.m_color);
                styles.m_bottomLine.m_colors[1] = CGNameColor(m_traces->m_background.m_borderColor);
                m_context->adjustColor((unsigned &)styles.m_bottomLine.m_colors[0], 1);
                m_context->adjustColor((unsigned &)styles.m_bottomLine.m_colors[1], 1);
                styles.m_bottomLine.m_isEnabled = m_isEnabled;
                styles.m_bottomLine.m_pattern = 0;
                if (m_traces->m_background.m_flags >> 3 & 1)
                    styles.m_bottomLine.m_pattern = m_context->pattern(m_traces->m_background.m_pattern);
                if (m_traces->m_background.m_flags & 1)
                    styles.m_bottomLine.m_direction = CGMapLineDirection(0.0f);
                if (m_traces->m_background.m_flags >> 1 & 1)
                    styles.m_bottomLine.m_direction = CGMapLineDirection(1.0f);
                if (m_traces->m_background.m_flags >> 2 & 1)
                    styles.m_bottomLine.m_direction = CGMapLineDirection(-1.0f);
                styles.m_bottomLine.m_isRounded = (m_traces->m_background.m_flags & 22) >> 4;

                styles.m_topLine.m_width = m_traces->m_foreground.m_width;
                styles.m_topLine.m_borderWidth = m_traces->m_foreground.m_borderWidth;
                styles.m_topLine.m_colors[0] = CGNameColor(m_traces->m_foreground.m_color);
                styles.m_topLine.m_colors[1] = CGNameColor(m_traces->m_foreground.m_borderColor);
                m_context->adjustColor((unsigned &)styles.m_topLine.m_colors[0], 1);
                m_context->adjustColor((unsigned &)styles.m_topLine.m_colors[1], 1);
                styles.m_topLine.m_isEnabled = m_isEnabled;
                styles.m_topLine.m_pattern = 0;
                if (m_traces->m_foreground.m_flags >> 3 & 1)
                    styles.m_topLine.m_pattern = m_context->pattern(m_traces->m_foreground.m_pattern);
                if (m_traces->m_foreground.m_flags & 1)
                    styles.m_topLine.m_direction = CGMapLineDirection(0.0f);
                if (m_traces->m_foreground.m_flags >> 1 & 1)
                    styles.m_topLine.m_direction = CGMapLineDirection(1.0f);
                if (m_traces->m_foreground.m_flags >> 2 & 1)
                    styles.m_topLine.m_direction = CGMapLineDirection(-1.0f);
                styles.m_topLine.m_isRounded = (m_traces->m_foreground.m_flags & 22) >> 4;
            }
            lineDevice()->setLineStyle(m_lineStyle, styles);
        }
    } else {
        m_traces = 0;
    }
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
