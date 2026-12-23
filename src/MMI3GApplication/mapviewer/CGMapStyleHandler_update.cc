/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c sprintf=0x0804bf58 __fpscr_values=0x09a61230 _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZN17CGMapStyleHandler10scaleIndexEj=0x0926c90c */
#include "CGMapStyleHandler.h"
#include "CHBTrace.h"

extern "C" int sprintf(char *text, const char *format, ...);

extern const char s_099fb01c[] __asm__("s_099fb01c");
extern const char s_099fb030[] __asm__("s_099fb030");
extern const char s_099fb038[] __asm__("s_099fb038");
extern const char s_099fb040[] __asm__("s_099fb040");
extern const char s_099fb048[] __asm__("s_099fb048");
extern const char s_099fb054[] __asm__("s_099fb054");
extern const char s_099fb058[] __asm__("s_099fb058");
extern const char s_099fb064[] __asm__("s_099fb064");
extern const char s_099fb068[] __asm__("s_099fb068");
extern const char s_099fb074[] __asm__("s_099fb074");
extern const char s_099fb084[] __asm__("s_099fb084");
extern const char s_099fb090[] __asm__("s_099fb090");
extern const char s_099fb09c[] __asm__("s_099fb09c");
extern const char s_099fb0a4[] __asm__("s_099fb0a4");
extern const char s_099fb0b4[] __asm__("s_099fb0b4");
extern const char s_099fb0bc[] __asm__("s_099fb0bc");
extern const char s_099fb0c0[] __asm__("s_099fb0c0");
extern const char s_099fb0c8[] __asm__("s_099fb0c8");
extern const char s_099fb0cc[] __asm__("s_099fb0cc");
extern const char s_099fb0d4[] __asm__("s_099fb0d4");
extern const char s_099fb0d8[] __asm__("s_099fb0d8");
extern const char s_099fb0f4[] __asm__("s_099fb0f4");
extern const char s_099fb104[] __asm__("s_099fb104");
extern const char s_099fb318[] __asm__("s_099fb318");
extern const CHBTraceInfo traceSelectPath __asm__("d_09d85548");
extern const CHBTraceInfo traceScaleIndex __asm__("d_09d85488");
extern const CHBTraceInfo tracePrepare __asm__("d_09d85560");

void CGMapStyleHandler::loadNamingAttributes()
{
    int attributes = 0;
    m_path.set(s_099fb01c, 6);
    m_path.set(s_099fb030, 3);
    if (m_properties.number(m_path, &attributes) == 1)
        m_namingAttributes[NamingArea] = attributes;
    m_path.set(s_099fb038, 3);
    if (m_properties.number(m_path, &attributes) == 1)
        m_namingAttributes[NamingLine] = attributes;
    m_path.set(s_099fb040, 3);
    if (m_properties.number(m_path, &attributes) == 1)
        m_namingAttributes[NamingCity] = attributes;
    m_path.set(s_099fb048, 3);
    if (m_properties.number(m_path, &attributes) == 1)
        m_namingAttributes[NamingTunnel] = attributes;
    m_path.set(s_099fb054, 3);
    if (m_properties.number(m_path, &attributes) == 1) {
        m_namingAttributes[NamingTmc] = attributes;
        m_namingAttributes[NamingTmcOnRoute] = attributes;
    }
    m_path.set(s_099fb058, 3);
    if (m_properties.number(m_path, &attributes) == 1)
        m_namingAttributes[NamingStreetSign] = attributes;
    m_path.set(s_099fb064, 3);
    if (m_properties.number(m_path, &attributes) == 1)
        m_namingAttributes[NamingPOI] = attributes;
    m_path.set(s_099fb068, 3);
    if (m_properties.number(m_path, &attributes) == 1)
        m_namingAttributes[NamingWaterLine] = attributes;
    m_path.set(s_099fb074, 3);
    if (m_properties.number(m_path, &attributes) == 1)
        m_namingAttributes[NamingPresorted] = attributes;
    m_path.set(s_099fb084, 3);
    if (m_properties.number(m_path, &attributes) == 1)
        m_namingAttributes[NamingTopTarget] = attributes;
    m_path.set(s_099fb090, 3);
    if (m_properties.number(m_path, &attributes) == 1)
        m_namingAttributes[NamingManeuver] = attributes;
    m_path.set(s_099fb09c, 3);
    if (m_properties.number(m_path, &attributes) == 1)
        m_namingAttributes[NamingTunnel] = attributes;
    m_path.set(s_099fb0a4, 3);
    if (m_properties.number(m_path, &attributes) == 1)
        m_namingAttributes[NamingMotorwayAccess] = attributes;
}

void CGMapStyleHandler::selectPath()
{
    CHBTrace trace(&traceSelectPath);
    char scale[12];
    sprintf(scale, s_099fb0b4, m_scale);
    switch (m_colorScheme) {
    case StyleDay:
        m_path.set(s_099fb0bc, 1);
        break;
    case StyleNight:
        m_path.set(s_099fb0c0, 1);
        break;
    case StyleTmc:
        m_path.set(s_099fb054, 1);
        break;
    }
    m_path.set(m_variant == KindNormal ? s_099fb0c8 : m_variant == KindBird ? s_099fb0cc : s_099fb0d4, 2);
}

unsigned CGMapStyleHandler::scaleIndex(unsigned scale)
{
    CHBTrace trace(&traceScaleIndex);
    unsigned index = 0;
    if (m_scaleCount && m_scales) {
        while (index < m_scaleCount - 1 && scale > m_scales[index] * 100)
            index++;
    }
    trace.info(s_099fb0d8, m_mapScale, index);
    return index;
}

void CGMapStyleHandler::selectKind(int kind, int style)
{
    if (kind != m_variant || m_colorScheme != style) {
        m_variant = kind;
        m_colorScheme = style;
        selectPath();
        m_path.set(s_099fb0f4, 6);
        m_perspectives = 0;
        m_perspectiveCount = m_properties.perspectives(m_path, &m_perspectives);
        m_path.set(s_099fb104, 6);
        unsigned scale = 0;
        if (m_properties.number(m_path, (int *)&scale))
            m_density = scale / 65536.0f;
        m_isReloadNeeded = 1;
    }
}

void CGMapStyleHandler::updateCities(int isStyleChanged, int isForced)
{
    unsigned i = 0;
    if (m_cities) {
        for (; i < m_cityCount; i++)
            m_cities[i].update(isStyleChanged, isForced);
    }
}

void CGMapStyleHandler::prepare(unsigned scale, int kind, int style, int isTrafficVisible, int isMonochrome, int kinds)
{
    CHBTrace trace(&tracePrepare);
    trace.info(s_099fb318, scale, m_variant, kind,
               m_colorScheme, style, isMonochrome);
    if (style != m_colorScheme || kind != m_variant || isTrafficVisible != m_60 || m_isMonochrome != isMonochrome || m_isReloadNeeded == 1) {
        int isStyleChanged = 0;
        m_isReloadNeeded = 0;
        if (style == m_colorScheme || kind == m_variant || isTrafficVisible != m_60)
            isStyleChanged = 1;
        m_colorScheme = style;
        m_60 = isTrafficVisible;
        m_variant = kind;
        m_isGray = (kinds & m_allKinds) != 0;
        int isMonochromeChanged = m_isMonochrome != isMonochrome;
        m_isMonochrome = isMonochrome;
        m_mapScale = scale;
        m_scale = scaleIndex(scale);
        m_isStyleChanged = 1;
        m_isScaleChanged = 1;
        update(1, 1, isStyleChanged, isMonochromeChanged);
    }
    if (m_mapScale != scale) {
        m_isScaleChanged = 1;
        m_mapScale = scale;
        m_scale = scaleIndex(scale);
        update(0, 1, 0, 0);
    }
}
