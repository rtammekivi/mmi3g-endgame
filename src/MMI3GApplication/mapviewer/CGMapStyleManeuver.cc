/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 ceilf=0x0804c594 _FSin=0x0804a10c _ZN11CGNameColorC1Ej=0x08cf939e _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZN15SGMapLineStylesC1Ev=0x09336a00 _ZN14CGMapLineRangeD1Ev=0x0926a294 _ZN14CGMapLineFlagsD1Ev=0x0926a286 _ZNK7CHBListI19SGMapManeuverCircleEixEi=0x09273c6c _ZN7CHBListI11CGNamePointEC1Ev=0x09271760 _ZN7CHBListI11CGNamePointED1Ev=0x09256aac _ZN7CHBListI11CGNamePointEixEi=0x09256cc8 _ZN7CHBListI11CGNamePointE6resizeEiRKS0_=0x09256ee4 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGMapStyleManeuver.h"

extern const char s_099fc810[] __asm__("s_099fc810");
extern const char s_099fc828[] __asm__("s_099fc828");

float roundUp(float value) __asm__("ceilf");
extern "C" float _FSin(float angle, unsigned quadrant);

extern template class CHBList<CGNamePoint>;
extern template class CHBList<SGMapManeuverCircle>;

static inline float cosine(float angle)
{
    return _FSin(angle, 1);
}

static inline float sine(float angle)
{
    return _FSin(angle, 0);
}

void CGMapStyleManeuver::draw(CGMapDrawContext *context, CGMapDrawTargetPtr &result, const CGNamePoint &position)
{
    if (m_icon) {
        CGMapNameIcon *icon = m_context->icon(m_icon->m_key, context);
        if (icon) {
            CGMapDrawTarget *target = context->begin(m_context->m_layerTable.m_layers[SGMapLayerTable::LayerManeuver]);
            if (target) {
                CGNamePoint corner(position.m_x, position.m_y);
                if (m_icon) {
                    corner.m_x -= m_icon->m_anchor.m_x;
                    corner.m_y -= m_icon->m_anchor.m_y;
                }
                context->drawImage(icon, CGNameColor(0), corner, 0.0f);
                context->end();
                result.attach(target, s_099fc810);
            }
        }
    }
}

void CGMapStyleManeuver::update(int isStyleChanged)
{
    if (isStyleChanged) {
        m_entries = 0;
        m_context->m_path.set(s_099fc828, 6);
        m_entryCount = m_context->m_properties.maneuvers(m_context->m_path, &m_entries);
    }
    if (m_entries) {
        const SGMapStyleManeuverEntry *previous = m_entry;
        unsigned i = 0;
        m_entry = 0;
        m_icon = 0;
        for (; i < m_entryCount; i++) {
            if (m_context->m_scale >= m_entries[i].m_from && m_context->m_scale <= m_entries[i].m_to) {
                m_entry = &m_entries[i];
                m_icon = &m_entries[i].m_icon;
                break;
            }
        }
        if (m_entry != previous && m_entry) {
            SGMapLineStyles styles;
            styles.m_middleLine.m_width = m_entry->m_arrow.m_width;
            styles.m_middleLine.m_borderWidth = m_entry->m_arrow.m_borderWidth;
            styles.m_middleLine.m_colors[0] = CGNameColor(m_entry->m_arrow.m_color);
            styles.m_middleLine.m_colors[1] = CGNameColor(m_entry->m_arrow.m_borderColor);
            styles.m_middleLine.m_isEnabled = 1;
            styles.m_bottomLine.m_width = m_entry->m_line.m_width;
            styles.m_bottomLine.m_borderWidth = m_entry->m_line.m_borderWidth;
            styles.m_bottomLine.m_colors[0] = CGNameColor(m_entry->m_line.m_color);
            styles.m_bottomLine.m_colors[1] = CGNameColor(m_entry->m_line.m_borderColor);
            styles.m_bottomLine.m_isEnabled = 1;
            styles.m_topLine.m_width = m_entry->m_circle.m_width;
            styles.m_topLine.m_borderWidth = m_entry->m_circle.m_borderWidth;
            styles.m_topLine.m_colors[0] = CGNameColor(m_entry->m_circle.m_color);
            styles.m_topLine.m_colors[1] = CGNameColor(m_entry->m_circle.m_borderColor);
            styles.m_topLine.m_isEnabled = 1;
            lineDevice()->setLineStyle(m_lineStyle, styles);
            m_isLineShown = 1;
            if (!m_entry->m_arrow.m_borderWidth && !m_entry->m_line.m_borderWidth && !m_entry->m_circle.m_borderWidth)
                m_isLineShown = 0;
        }
    } else {
        m_entry = 0;
    }
}

void CGMapStyleManeuver::drawCircles(const CHBList<SGMapManeuverCircle> &circles, const CGNamePoint &origin,
                                     float scale)
{
    if (m_isLineShown) {
        if (scale > 0.0f) {
            for (int i = 0; i < circles.count(); i++) {
                const SGMapManeuverCircle &circle = circles[i];
                int segments = (int)roundUp(circle.m_radius);
                float inverse = 1.0f / scale;
                if (segments > 4) {
                    float step = 3.14159265358979323846 / segments * 2;
                    float radius = circle.m_radius;
                    CHBList<CGNamePoint> points;
                    points.resize(segments + 1, CGNamePoint(0, 0));
                    for (int j = 0; j <= segments; j++) {
                        CGNamePoint &point = points[j];
                        float angle = j * step;
                        int x = (int)((radius * cosine(angle) + circle.m_x - origin.m_x) * inverse);
                        int y = (int)((radius * sine(angle) + circle.m_y - origin.m_y) * inverse);
                        point.m_x = x;
                        point.m_y = y;
                    }
                    lineDevice()->drawLine(points, m_lineStyle, 0);
                }
            }
        }
    }
}
