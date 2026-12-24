/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __movstrSI12_i4=0x0804d180 __fpscr_values=0x09a61230 memset=0x0804b7cc */
#include "CHBTrace.h"
#include "CG3DBrunnelMgr.h"

template <> SGBrunnelCorner &CHBList<SGBrunnelCorner>::operator[](int index) __asm__("FUN_092daa10");

extern const CHBTraceInfo traceCreateLayers __asm__("d_09d899a0");
extern const char textStartPoint[] __asm__("s_09a0825c");
extern const char textEndPoint[] __asm__("s_09a0827c");
extern const char textRoute[] __asm__("s_09a08298");
extern const char textNormalStyle[] __asm__("s_09a082cc");
extern const char textBackwardStyle[] __asm__("s_09a082e0");
extern const char textRouteStyle[] __asm__("s_09a082f8");
extern const char textAmplification[] __asm__("s_09a08304");
extern const char textWidths[] __asm__("s_09a0832c");
extern const char textFirstColor[] __asm__("s_09a0833c");
extern const char textSecondColor[] __asm__("s_09a08354");
extern const char textThirdColor[] __asm__("s_09a0836c");

union CGBrunnelLineColor {
    void setComponents(UInt8 red, UInt8 green, UInt8 blue, UInt8 alpha) __asm__("FUN_08cf93ae");
    UInt8 red() const { return m_components[2]; }
    UInt8 green() const { return m_components[1]; }
    UInt8 blue() const { return m_components[0]; }
    UInt8 alpha() const { return m_components[3]; }

    unsigned m_value;
    UInt8 m_components[4];
};

struct SGBrunnelLineStyle {
    int m_0;
    int m_width;
    int m_8;
    CGBrunnelLineColor m_color;
    int m_16[4];
};

class CGGRLineStyle {
public:
    const SGBrunnelLineStyle *lines() const __asm__("FUN_092d1cc0");
};

struct SGBrunnelStreetStyle {
    int m_0[3];
    const CGGRLineStyle *m_lineStyle;
};

class CGBrunnelStreetStyles {
public:
    const SGBrunnelStreetStyle *style(const SGBrunnelStripInfo &info) const __asm__("FUN_09268db4");
};

struct SGBrunnelMapStyle {
    int m_0[247];
    float m_lightRatio;
    int m_992[89];
    CGBrunnelStreetStyles m_streets;
};

enum { DebugLevel = 8, LineCount = 3 };

void CGBrunnelRouteSegment::createLayers(int isRoute, float scale, int isCarmine)
{
    CHBTrace trace(&traceCreateLayers);
    if (trace.isEnabled(DebugLevel) && isRoute) {
        trace.info(textStartPoint, m_start.x(), m_start.y(), m_start.z());
        trace.info(textEndPoint, m_end.x(), m_end.y(), m_end.z());
    }
    SGBrunnelVertex offset;
    const CGGRLineStyle *style;
    if (isRoute) {
        trace.info(textRoute, m_isRoute, m_hasBeenPassed, m_style);
        if (!m_isRoute || (m_hasBeenPassed && !m_style)) {
            style = static_cast<const SGBrunnelMapStyle *>(m_buffer.m_textures)->m_streets.style(m_strip.m_info)->m_lineStyle;
            trace.info(textNormalStyle);
        } else if (m_hasBeenPassed) {
            style = m_style;
            trace.info(textBackwardStyle);
        } else {
            style = m_routeStyle;
            trace.info(textRouteStyle);
        }
    } else {
        style = static_cast<const SGBrunnelMapStyle *>(m_buffer.m_textures)->m_streets.style(m_strip.m_info)->m_lineStyle;
    }
    float amplification = static_cast<const SGBrunnelMapStyle *>(m_buffer.m_textures)->m_lightRatio;
    trace.info(textAmplification, isCarmine, amplification);
    if (style) {
        const SGBrunnelLineStyle *lines = style->lines();
        CGBrunnelLineColor colors[LineCount];
        colors[0] = lines[0].m_color;
        colors[1] = lines[1].m_color;
        colors[2] = lines[2].m_color;
        int i;
        int line;
        for (line = 0; line < LineCount; line++) {
            if (isCarmine)
                colors[line].setComponents((UInt8)(colors[line].green() / amplification), (UInt8)(colors[line].blue() / amplification), colors[line].alpha(), (UInt8)(colors[line].red() / amplification));
            else
                colors[line].setComponents((UInt8)(colors[line].blue() / amplification), (UInt8)(colors[line].green() / amplification), (UInt8)(colors[line].red() / amplification), colors[line].alpha());
        }
        int widths[LineCount] = {0};
        widths[0] = lines[0].m_width;
        widths[1] = lines[1].m_width;
        widths[2] = lines[2].m_width;
        trace.info(textWidths, widths[0], widths[1], widths[2]);
        trace.info(textFirstColor, colors[0].red(), colors[0].green(), colors[0].blue(), colors[0].alpha());
        trace.info(textSecondColor, colors[0].red(), colors[0].green(), colors[0].blue(), colors[0].alpha());
        do {
            trace.info(textThirdColor, colors[0].red(), colors[0].green(), colors[0].blue(), colors[0].alpha());
        } while (0);
        int first = 0;
        if (isRoute)
            first = LineCount;
        for (line = 0; line < LineCount; line++) {
            for (i = 0; i < m_layers[line].count() * 0.5; i++) {
                offset = m_strip.m_right[i];
                offset *= widths[line] / scale;
                m_layers[line + first][i * 2].m_position = m_strip.m_left[i] + offset;
                m_layers[line + first][i * 2].m_color.m_value = *(const unsigned *)&colors[line];
                m_layers[line + first][i * 2 + 1].m_position = m_strip.m_left[i] - offset;
                m_layers[line + first][i * 2 + 1].m_color.m_value = *(const unsigned *)&colors[line];
            }
            setTextureCoords(line + first, widths[line]);
        }
    }
}
