/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CGNameColorC1Ej=0x08cf939e _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZN14CGMapStylePath7setHashEij=0x08d1c288 _ZN15SGMapLineStylesC1Ev=0x09336a00 _ZN14CGMapLineRangeD1Ev=0x0926a294 _ZN14CGMapLineFlagsD1Ev=0x0926a286 _ZN7CHBListI11CShortPointE7reserveEi=0x0926acec _ZN7CHBListI11CShortPointE6resizeEiRKS0_=0x0926ad94 _ZN7CHBListI11CShortPointE6insertEiiPKS0_=0x0926ae0c memset=0x0804b7cc sprintf=0x0804bf58 */
#include "CGMapStyleStreet.h"

extern template class CHBList<CShortPoint>;

extern const char s_line[] __asm__("s_099fae48");
extern const char s_rendering[] __asm__("s_099fae50");
extern const char s_naming[] __asm__("s_099fae5c");
extern const char s_selectedLine[] __asm__("s_099fae64");
extern const char s_primitive[] __asm__("s_099fae74");
extern const char s_empty[] __asm__("d_099fae80");
extern const char s_points[] __asm__("s_099fae94");

extern "C" {
void *memset(void *target, int value, unsigned size);
int sprintf(char *target, const char *format, ...);
}

struct SGMapStreetPoint : CShortPoint {
    SGMapStreetPoint(short x, short y)
    {
        m_x = x;
        m_y = y;
    }
};

static inline int isDifferent(const void *first, const void *second)
{
    return first != second;
}

static inline void initName(char *name)
{
    name[0] = s_empty[0];
    memset(&name[1], 0, 19);
}

static inline int isEqual(int first, int second)
{
    return first == second;
}

static inline void appendPoint(CHBList<CShortPoint> &points, const CShortPoint &point)
{
    points.insert(points.count(), 1, &point);
}

void CGMapStyleStreet::update(int isStyleChanged, int scale, bool isForced, int isDefault)
{
    if (isStyleChanged || isForced) {
        m_lines = 0;
        m_context->m_path.set(s_line, 3);
        m_context->m_path.setHash(m_hash, 5);
        m_context->m_path.set(s_rendering, 6);
        m_lineCount = m_context->m_properties.traces(m_context->m_path, &m_lines);
        m_context->m_path.set(s_naming, 6);
        m_names = 0;
        m_nameCount = m_context->m_properties.streetNames(m_context->m_path, &m_names);
        m_context->m_path.set(s_selectedLine, 3);
        m_selectedNames = 0;
        m_selectedNameCount = m_context->m_properties.streetNames(m_context->m_path, &m_selectedNames);
        m_context->m_path.set(s_line, 3);
        m_context->m_path.set(s_primitive, 6);
        m_primitives = 0;
        m_primitiveCount = m_context->m_properties.streetPrimitives(m_context->m_path, &m_primitives);
    }
    if (m_nameCount && m_names) {
        m_name = 0;
        for (unsigned i = 0; i < m_nameCount; i++) {
            if (m_context->m_scale >= m_names[i].m_from && m_context->m_scale <= m_names[i].m_to) {
                m_name = &m_names[i];
                break;
            }
        }
    } else {
        m_name = 0;
    }
    if (m_selectedNameCount && m_selectedNames) {
        m_selectedName = 0;
        for (unsigned i = 0; i < m_selectedNameCount; i++) {
            if (m_context->m_scale >= m_selectedNames[i].m_from && m_context->m_scale <= m_selectedNames[i].m_to) {
                m_selectedName = &m_selectedNames[i];
                break;
            }
        }
    } else {
        m_selectedName = 0;
    }
    if (m_primitiveCount && m_primitives) {
        m_primitive = 0;
        for (unsigned i = 0; i < m_primitiveCount; i++) {
            if (m_context->m_scale >= m_primitives[i].m_from && m_context->m_scale <= m_primitives[i].m_to) {
                m_primitive = &m_primitives[i].m_end;
                break;
            }
        }
    } else {
        m_primitive = 0;
    }
    if (m_lines) {
        const SGMapStyleTraces *previous = isForced ? 0 : m_line;
        unsigned i = 0;
        m_line = 0;
        for (; i < m_lineCount; i++) {
            if (m_context->m_scale >= m_lines[i].m_from && m_context->m_scale <= m_lines[i].m_to) {
                m_line = &m_lines[i].m_traces;
                break;
            }
        }
        if (isDifferent(m_line, previous) | isEqual(isDefault, 1)) {
            SGMapLineStyles styles;
            if (!m_line) {
                styles.m_middleLine.m_isEnabled = 0;
                styles.m_topLine.m_isEnabled = 0;
                styles.m_bottomLine.m_isEnabled = 0;
            } else {
                styles.m_middleLine.m_width = m_line->m_line.m_width;
                styles.m_middleLine.m_borderWidth = m_line->m_line.m_borderWidth;
                styles.m_middleLine.m_colors[0] = CGNameColor(m_line->m_line.m_color);
                styles.m_middleLine.m_colors[1] = CGNameColor(m_line->m_line.m_borderColor);
                m_context->adjustColor((unsigned &)styles.m_middleLine.m_colors[0], 1);
                m_context->adjustColor((unsigned &)styles.m_middleLine.m_colors[1], 1);
                styles.m_middleLine.m_pattern = 0;
                if (m_line->m_line.m_flags >> 3 & 1)
                    styles.m_middleLine.m_pattern = m_context->pattern(m_line->m_line.m_pattern);
                styles.m_middleLine.m_isEnabled = m_isEnabled;
                if (m_line->m_line.m_flags & 1)
                    styles.m_middleLine.m_direction = CGMapLineDirection(0.0f);
                if (m_line->m_line.m_flags >> 1 & 1)
                    styles.m_middleLine.m_direction = CGMapLineDirection(1.0f);
                if (m_line->m_line.m_flags >> 2 & 1)
                    styles.m_middleLine.m_direction = CGMapLineDirection(-1.0f);
                styles.m_middleLine.m_isRounded = (m_line->m_line.m_flags & 22) >> 4;
                styles.m_bottomLine.m_width = m_line->m_background.m_width;
                styles.m_bottomLine.m_borderWidth = m_line->m_background.m_borderWidth;
                styles.m_bottomLine.m_colors[0] = CGNameColor(m_line->m_background.m_color);
                styles.m_bottomLine.m_colors[1] = CGNameColor(m_line->m_background.m_borderColor);
                m_context->adjustColor((unsigned &)styles.m_bottomLine.m_colors[0], 1);
                m_context->adjustColor((unsigned &)styles.m_bottomLine.m_colors[1], 1);
                styles.m_bottomLine.m_isEnabled = m_isEnabled;
                styles.m_bottomLine.m_pattern = 0;
                if (m_line->m_background.m_flags >> 3 & 1)
                    styles.m_bottomLine.m_pattern = m_context->pattern(m_line->m_background.m_pattern);
                if (m_line->m_background.m_flags & 1)
                    styles.m_bottomLine.m_direction = CGMapLineDirection(0.0f);
                if (m_line->m_background.m_flags >> 1 & 1)
                    styles.m_bottomLine.m_direction = CGMapLineDirection(1.0f);
                if (m_line->m_background.m_flags >> 2 & 1)
                    styles.m_bottomLine.m_direction = CGMapLineDirection(-1.0f);
                styles.m_bottomLine.m_isRounded = (m_line->m_background.m_flags & 22) >> 4;
                styles.m_topLine.m_width = m_line->m_foreground.m_width;
                styles.m_topLine.m_borderWidth = m_line->m_foreground.m_borderWidth;
                styles.m_topLine.m_colors[0] = CGNameColor(m_line->m_foreground.m_color);
                styles.m_topLine.m_colors[1] = CGNameColor(m_line->m_foreground.m_borderColor);
                m_context->adjustColor((unsigned &)styles.m_topLine.m_colors[0], 1);
                m_context->adjustColor((unsigned &)styles.m_topLine.m_colors[1], 1);
                styles.m_topLine.m_isEnabled = m_isEnabled;
                styles.m_topLine.m_pattern = 0;
                if (m_line->m_foreground.m_flags >> 3 & 1)
                    styles.m_topLine.m_pattern = m_context->pattern(m_line->m_foreground.m_pattern);
                if (m_line->m_foreground.m_flags & 1)
                    styles.m_topLine.m_direction = CGMapLineDirection(0.0f);
                if (m_line->m_foreground.m_flags >> 1 & 1)
                    styles.m_topLine.m_direction = CGMapLineDirection(1.0f);
                if (m_line->m_foreground.m_flags >> 2 & 1)
                    styles.m_topLine.m_direction = CGMapLineDirection(-1.0f);
                styles.m_topLine.m_isRounded = (m_line->m_foreground.m_flags & 22) >> 4;
                if (m_primitive) {
                    int index = m_primitive->m_isSecond != 0;
                    styles.m_ends[index].m_width = m_primitive->m_width;
                    (CGNameColor &)styles.m_ends[index].m_id = CGNameColor(m_primitive->m_color);
                    (CGNameColor &)styles.m_ends[index].m_4 = CGNameColor(m_primitive->m_borderColor);
                    styles.m_ends[index].m_size = m_primitive->m_size;
                    styles.m_ends[index].m_flags.m_value[0] = -1;
                    styles.m_ends[index].m_flags.m_value[1] = 0;
                    styles.m_ends[index].m_range.resize(0, CShortPoint());
                    m_context->m_path.set(s_line, 3);
                    m_context->m_path.setHash(m_hash, 5);
                    char name[20];
                    initName(name);
                    sprintf(name, s_points, m_primitive->m_points);
                    m_context->m_path.set(name, 6);
                    const SGMapStreetPrimitivePoint *points = 0;
                    unsigned count = m_context->m_properties.streetPrimitivePoints(m_context->m_path, &points);
                    if (count && points) {
                        styles.m_ends[index].m_range.reserve(count);
                        for (i = 0; i < count; i++)
                            appendPoint(styles.m_ends[index].m_range, SGMapStreetPoint(points[i].m_x, points[i].m_y));
                    }
                }
            }
            lineDevice()->setLineStyle(m_lineStyle, styles);
        }
    }
    if (!m_lines || !m_line) {
        SGMapLineStyles styles;
        styles.m_topLine.m_isEnabled = 0;
        styles.m_middleLine.m_isEnabled = 0;
        styles.m_bottomLine.m_isEnabled = 0;
        lineDevice()->setLineStyle(m_lineStyle, styles);
        m_line = 0;
    }
}
