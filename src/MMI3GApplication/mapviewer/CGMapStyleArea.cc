/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: sprintf=0x0804bf58 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CGNameColorC1Ej=0x08cf939e _ZN15CGMapAreaStylesC1Ev=0x0927d3bc _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZN14CGMapStylePath7setHashEij=0x08d1c288 _ZN12CGNameEngineC1Ev=0x08cfc1a0 */
#include "CGMapStyleArea.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceSomethingChanged __asm__("d_09d858e4");
extern const CHBTraceInfo traceDrawText __asm__("d_09d858c0");
extern int areaStyleHashes[17] __asm__("d_09a5f1c4");
extern const char textArea[] __asm__("s_099fd5bc");
extern const char textRendering[] __asm__("s_099fd5c4");
extern const char textHeightFormat[] __asm__("s_099fd5d0");
extern const char textNaming[] __asm__("s_099fd5dc");
extern const char mapStyleAreaFile[] __asm__("s_099fd5a8");

extern "C" int sprintf(char *target, const char *format, ...);
extern "C" int pthread_mutex_lock(void *mutex) __asm__("FUN_0804c770");
extern "C" int pthread_mutex_unlock(void *mutex) __asm__("FUN_0804bd28");

enum { FirstAreaStyle = 16 };

class CGNameOpaqueColor : public CGNameColor {
public:
    CGNameOpaqueColor(const CGNameColor &color) : CGNameColor(color) { m_value |= 0xff000000; }
    ~CGNameOpaqueColor() {}
};

class CGMapNameLabel {
public:
    CGMapNameLabel() : m_scaleX(0.0f), m_scaleY(0.0f), m_glyphs(0), m_isUsed(false), m_width(0) {}

    CGNamePoint m_position;
    CGNamePoint m_center;
    CGNamePoint m_rotatedPosition;
    int m_24[2];
    float m_scaleX;
    float m_scaleY;
    int m_40;
    int m_glyphs;
    int m_48;
    unsigned short m_length;
    bool m_isUsed;
    int m_width;
};

class CGNameFontEngine {
public:
    void construct() __asm__("FUN_08cfa26c");
    int draw(unsigned short length, const CGMapFont *font, unsigned short glyphs, const CGNamePoint &position, CGMapDrawContext *context,
             const CGNameColor &color, int isRotated) __asm__("FUN_08cfb088");
    static CGNameFontEngine &instance();

private:
    int m_0[101];
};

extern bool nameFontEngineReady __asm__("d_09d0b580");
extern CGNameFontEngine nameFontEngine __asm__("d_09d0b588");
extern CGMapNameLabel nameLabels[] __asm__("d_09d83cf8");
extern int nameLabelMutex __asm__("d_09d85468");

inline CGNameFontEngine &CGNameFontEngine::instance()
{
    if (!nameFontEngineReady) {
        nameFontEngine.construct();
        nameFontEngineReady = true;
    }
    return nameFontEngine;
}

class CGNameEngine {
public:
    enum { AlignCenter = 1, AlignMiddle = 16 };

    CGNameEngine();
    void setFont(const CGMapFont *font) __asm__("FUN_08cfb654");
    void setAlignment(int horizontal, int vertical) __asm__("FUN_08cfb664");
    int layout(const CGNamePoint &position, const int *text, int length, CGMapNameLabel *labels) const __asm__("FUN_08cfb678");
    int createOutlines(const CGMapFont *font, const CGMapNameLabel *labels, CGMapNameLabel *outlines, int count) const __asm__("FUN_08cfba30");
    void getExtent(const int *text, unsigned length, CGNameRect *extent, CGNamePoint *overhang, int *ascent) const __asm__("FUN_08cfc458");

private:
    int m_0[10];
};

void CGMapStyleArea::measure(const int *text, CGNameRect *bounds, int length)
{
    if (((m_name != 0) & (text != 0)) != 0) {
        const CGMapFont *font = m_context->font(m_name->m_font);
        if (font) {
            if (m_name->m_outline == SGMapStyleAreaName::OutlineFont) {
                const CGMapFont *outlineFont = m_context->font(m_name->m_outlineFont);
                if (outlineFont)
                    font = outlineFont;
            }
            CGNameEngine engine;
            engine.setFont(font);
            engine.setAlignment(CGNameEngine::AlignCenter, CGNameEngine::AlignMiddle);
            engine.getExtent(text, length, bounds, 0, 0);
        }
    }
}

void CGMapStyleArea::draw(CGMapDrawContext *const context, CGMapDrawTargetPtr &result, const CGNamePoint &position, const int *text, int length)
{
    CHBTrace trace(&traceDrawText);
    if (((m_name != 0) & (text != 0)) != 0) {
        const CGMapFont *font = m_context->font(m_name->m_font);
        if (font) {
            CGMapDrawTarget *target = context->begin(m_context->m_layerTable.layer(5));
            if (target) {
                CGNameEngine engine;
                engine.setFont(font);
                engine.setAlignment(CGNameEngine::AlignCenter, CGNameEngine::AlignMiddle);
                pthread_mutex_lock(&nameLabelMutex);
                if (engine.layout(position, text, length, nameLabels)) {
                    if (m_name->m_outline == SGMapStyleAreaName::OutlineDiagonal || m_name->m_outline == SGMapStyleAreaName::OutlineStraight) {
                        CGNamePoint offsets[4] = {
                            CGNamePoint(-m_name->m_outlineOffset.x(), m_name->m_outline == SGMapStyleAreaName::OutlineDiagonal ? -m_name->m_outlineOffset.y() : 0),
                            CGNamePoint(m_name->m_outline == SGMapStyleAreaName::OutlineDiagonal ? -m_name->m_outlineOffset.x() : 0, m_name->m_outlineOffset.y()),
                            CGNamePoint(m_name->m_outlineOffset.x(), m_name->m_outline == SGMapStyleAreaName::OutlineDiagonal ? m_name->m_outlineOffset.y() : 0),
                            CGNamePoint(m_name->m_outline == SGMapStyleAreaName::OutlineDiagonal ? m_name->m_outlineOffset.x() : 0, -m_name->m_outlineOffset.y())
                        };
                        for (signed char side = 3; side >= 0; side--) {
                            for (int i = length - 1; i > -1; i--)
                                CGNameFontEngine::instance().draw(nameLabels[i].m_length, font, nameLabels[i].m_glyphs, nameLabels[i].m_position + offsets[side],
                                                                  context, CGNameOpaqueColor((const CGNameColor &)m_name->m_outlineColor), 0);
                        }
                    }
                    if (m_name->m_outline == SGMapStyleAreaName::OutlineFont) {
                        const CGMapFont *outlineFont = m_context->font(m_name->m_outlineFont);
                        if (outlineFont) {
                            CGMapNameLabel outline;
                            for (int i = length - 1; i > -1; i--) {
                                if (engine.createOutlines(outlineFont, &nameLabels[i], &outline, 1))
                                    CGNameFontEngine::instance().draw(outline.m_length, outlineFont, outline.m_glyphs, outline.m_position, context,
                                                                      CGNameOpaqueColor((const CGNameColor &)m_name->m_outlineColor), 0);
                            }
                        }
                    }
                    for (int i = length - 1; i >= 0; i--)
                        CGNameFontEngine::instance().draw(nameLabels[i].m_length, font, nameLabels[i].m_glyphs, nameLabels[i].m_position, context,
                                                          CGNameOpaqueColor((const CGNameColor &)m_name->m_color), 0);
                }
                pthread_mutex_unlock(&nameLabelMutex);
                context->end();
                result.attachImage(target, mapStyleAreaFile);
            }
        }
    }
}

void CGMapStyleArea::apply()
{
    if (m_fill) {
        CGMapAreaStyles styles;
        styles.m_color = CGNameColor(m_fill->m_color);
        styles.m_borderColor = CGNameColor(m_fill->m_borderColor);
        styles.m_lineColor = CGNameColor(m_fill->m_lineColor);
        m_context->adjustColor((unsigned &)styles.m_color, 1);
        m_context->adjustColor((unsigned &)styles.m_borderColor, 1);
        m_context->adjustColor((unsigned &)styles.m_lineColor, 1);
        styles.m_isEnabled = m_isEnabled;
        styles.m_borderWidth = m_fill->m_borderWidth;
        styles.m_isFilled = m_fill->flag(0);
        styles.m_hasBorder = m_fill->flag(1);
        styles.m_isRaised = m_fill->flag(2);
        styles.m_hasShadow = m_fill->flag(4);
        styles.m_pattern = 0;
        if (m_fill->flag(SGMapStyleAreaFill::FlagPattern))
            styles.m_pattern = m_context->pattern(m_fill->m_pattern);
        areaDevice()->setAreaStyle(m_areaStyle, styles);
    } else {
        hide();
    }
}

void CGMapStyleArea::load(int isStyleChanged, int scale, bool isForced, int mode)
{
    CHBTrace trace(&traceSomethingChanged);
    if (isStyleChanged || isForced) {
        m_entries = 0;
        m_context->m_path.set(textArea, 3);
        m_context->m_path.set(textRendering, 6);
        if (m_isHeight) {
            char name[12];
            sprintf(name, textHeightFormat, m_type);
            m_context->m_path.set(name, 5);
        } else {
            m_context->m_path.setHash(areaStyleHashes[m_type - FirstAreaStyle], 5);
        }
        m_entryCount = m_context->m_properties.areaFills(m_context->m_path, &m_entries);
        m_context->m_path.set(textNaming, 6);
        m_nameCount = m_context->m_properties.areaNames(m_context->m_path, &m_names);
    }
    if (m_entries) {
        const SGMapStyleAreaFill *previous = isForced ? 0 : m_fill;
        unsigned i = 0;
        m_fill = 0;
        for (; i < m_entryCount; i++) {
            if (m_context->m_scale >= m_entries[i].m_from && m_context->m_scale <= m_entries[i].m_to) {
                m_fill = &m_entries[i].m_fill;
                break;
            }
        }
        if ((m_fill != previous || mode == 1) != 0) {
            if (m_fill)
                apply();
            else
                hide();
        }
    } else {
        m_fill = 0;
        hide();
    }
    if (m_names) {
        unsigned i = 0;
        m_name = 0;
        for (; i < m_nameCount; i++) {
            if (m_context->m_scale >= m_names[i].m_from && m_context->m_scale <= m_names[i].m_to) {
                m_name = &m_names[i].m_name;
                break;
            }
        }
    } else {
        m_name = 0;
    }
}

int CGMapStyleArea::setNaming(int isEnabled)
{
    int isChanged = 0;
    if (m_isEnabled != isEnabled && m_fill) {
        m_isEnabled = isEnabled;
        isChanged = 1;
        load(0, 0, 1, 0);
    }
    return isChanged;
}
