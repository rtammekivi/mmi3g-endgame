/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CGNameColorC1Ej=0x08cf939e _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZN14CGMapStylePath7setHashEij=0x08d1c288 _ZN15SGMapLineStylesC1Ev=0x09336a00 _ZN14CGMapLineRangeD1Ev=0x0926a294 _ZN14CGMapLineFlagsD1Ev=0x0926a286 memset=0x0804b7cc sprintf=0x0804bf58 */
#include "CGMapStyleRouteTraces.h"

extern const char s_099fcf54[] __asm__("s_099fcf54");
extern const char s_099fcf5c[] __asm__("s_099fcf5c");
extern const char s_099fcf68[] __asm__("s_099fcf68");

extern "C" {
void *memset(void *target, int value, unsigned size);
int sprintf(char *target, const char *format, ...);
}

void CGMapStyleRouteTraces::update(int isStyleChanged, int scale, bool isForced)
{
    if (isStyleChanged || isForced) {
        m_entries = 0;
        m_context->m_path.set(s_099fcf54, 3);
        m_context->m_path.setHash(m_name, 5);
        char name[10];
        name[0] = s_099fcf5c[0];
        memset(&name[1], 0, 9);
        sprintf(name, s_099fcf68, m_type);
        m_context->m_path.set(name, 6);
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
        if (m_traces != previous && m_traces) {
            SGMapLineStyles styles;
            styles.m_middleLine.m_width = m_traces->m_line.m_width;
            styles.m_middleLine.m_borderWidth = m_traces->m_line.m_borderWidth;
            styles.m_middleLine.m_colors[0] = CGNameColor(m_traces->m_line.m_color);
            styles.m_middleLine.m_colors[1] = CGNameColor(m_traces->m_line.m_borderColor);
            m_context->adjustColor((unsigned &)styles.m_middleLine.m_colors[0], 0);
            m_context->adjustColor((unsigned &)styles.m_middleLine.m_colors[1], 0);
            styles.m_middleLine.m_pattern = 0;
            if (m_traces->m_line.m_flags >> 3 & 1)
                styles.m_middleLine.m_pattern = m_context->pattern(m_traces->m_line.m_pattern);
            styles.m_middleLine.m_isEnabled = m_isEnabled;
            styles.m_bottomLine.m_width = m_traces->m_background.m_width;
            styles.m_bottomLine.m_borderWidth = m_traces->m_background.m_borderWidth;
            styles.m_bottomLine.m_colors[0] = CGNameColor(m_traces->m_background.m_color);
            styles.m_bottomLine.m_colors[1] = CGNameColor(m_traces->m_background.m_borderColor);
            m_context->adjustColor((unsigned &)styles.m_bottomLine.m_colors[0], 0);
            m_context->adjustColor((unsigned &)styles.m_bottomLine.m_colors[1], 0);
            styles.m_bottomLine.m_pattern = 0;
            if (m_traces->m_background.m_flags >> 3 & 1)
                styles.m_bottomLine.m_pattern = m_context->pattern(m_traces->m_background.m_pattern);
            styles.m_bottomLine.m_isEnabled = m_isEnabled;
            styles.m_topLine.m_width = m_traces->m_foreground.m_width;
            styles.m_topLine.m_borderWidth = m_traces->m_foreground.m_borderWidth;
            styles.m_topLine.m_colors[0] = CGNameColor(m_traces->m_foreground.m_color);
            styles.m_topLine.m_colors[1] = CGNameColor(m_traces->m_foreground.m_borderColor);
            m_context->adjustColor((unsigned &)styles.m_topLine.m_colors[0], 0);
            m_context->adjustColor((unsigned &)styles.m_topLine.m_colors[1], 0);
            styles.m_topLine.m_pattern = 0;
            if (m_traces->m_foreground.m_flags >> 3 & 1)
                styles.m_topLine.m_pattern = m_context->pattern(m_traces->m_foreground.m_pattern);
            styles.m_topLine.m_isEnabled = m_isEnabled;
            lineDevice()->setLineStyle(m_lineStyle, styles);
        }
    }
    if (!m_entries || !m_traces) {
        SGMapLineStyles styles;
        styles.m_topLine.m_isEnabled = 0;
        styles.m_middleLine.m_isEnabled = 0;
        styles.m_bottomLine.m_isEnabled = 0;
        lineDevice()->setLineStyle(m_lineStyle, styles);
        m_traces = 0;
    }
}

int CGMapStyleRouteTraces::enable(int isEnabled)
{
    int isChanged = 0;
    if (m_isEnabled != isEnabled && m_traces) {
        m_isEnabled = isEnabled;
        isChanged = 1;
        update(0, 0, true);
    }
    return isChanged;
}
