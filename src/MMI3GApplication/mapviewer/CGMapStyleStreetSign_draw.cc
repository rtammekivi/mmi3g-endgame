/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN12CGNameEngineC1Ev=0x08cfc1a0 _ZN11CGNameColorC1Ej=0x08cf939e _ZN11CGNameColorC1Effff=0x08cf9324 _ZN15CGMapStyleImageD1Ev=0x08c74f10 */
#include "CGMapStyleStreetSign.h"
#include "CGNamingText.h"

class CGNameOpaqueColor : public CGNameColor {
public:
    CGNameOpaqueColor(const CGNameColor &color) : CGNameColor(color) { m_value |= 0xff000000; }
    ~CGNameOpaqueColor() {}
};

class CGMapNameLabel {
public:
    CGMapNameLabel() : m_scaleX(0.0f), m_scaleY(0.0f), m_glyphs(0), m_isUsed(false), m_width(0) {}
    ~CGMapNameLabel() {}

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
    int arrange(const unsigned *text, CGMapNameLabel *labels, const CScreenRect &area, unsigned flags, int length) const __asm__("FUN_08cfbf08");

private:
    int m_0[10];
};

inline const CGNameColor &colorOf(const SGMapStyleSignIcon *icons, int variant) { return (const CGNameColor &)icons[variant].m_textColor; }
inline int hasIcons(const SGMapStyleSignIcon *icons, int isValid)
{
    int hasIcon = icons != 0;
    return hasIcon & 1;
}

void CGMapStyleRoadSign::addImages(CGMapStyleImageInitializer *initializer, const CGNamingText &text, unsigned char variant)
{
    if (hasIcons(m_icons, true)) {
        const CGMapFont *font = m_context->font(m_icons[variant].m_font);
        if (font) {
            CGMapStyleImage image;
            int format = 0;
            if (m_context->archive()->load(m_icons[variant].m_icon, image, format)) {
                initializer->addImage(m_icons[variant].m_icon, SGMapStylePosition(0, 0));
                initializer->setText(text);
                initializer->addText(font, m_icons[variant].m_textColor, (const CScreenRect &)m_icons[variant].m_textOrigin, CGNameEngine::AlignCenter,
                                     CGNameEngine::AlignMiddle, 0, text.m_length - 1, 1);
            }
        }
    }
}

CGMapDrawTarget *CGMapStyleRoadSign::draw(const unsigned *text, CGMapDrawContext *context, const CGNamePoint &position, unsigned char variant)
{
    selectEntry();
    CGMapDrawTarget *target = 0;
    if (hasIcons(m_icons, true) && text) {
        const CGMapFont *font = m_context->font(m_icons[variant].m_font);
        if (font) {
            target = context->begin(m_context->m_layerTable.layer(LayerSign));
            if (target) {
                CGNamePoint shadowOffset;
                CGNameColor shadowColor(0.0f, 0.0f, 0.0f, 0.5f);
                if (m_shadow && m_entries && *m_shadow && m_entries->m_flags >> ShadowBit & 1) {
                    const CGNamePoint &offset = (*m_shadow)->m_offset;
                    shadowOffset.m_x = offset.m_x;
                    shadowOffset.m_y = offset.m_y;
                    shadowColor = CGNameColor((*m_shadow)->m_color);
                }
                CGMapNameIcon *icon = m_context->m_images->icon(m_icons[variant].m_icon, context);
                if (icon)
                    context->drawImage(icon, CGNameColor(0), relativeTo(position, m_icons[variant].m_textPosition), 0.0f, shadowOffset, shadowColor);
                CGNameEngine engine;
                engine.setFont(font);
                engine.setAlignment(CGNameEngine::AlignCenter, CGNameEngine::AlignMiddle);
                CGMapNameLabel labels[MaximumLength];
                CScreenRect area((const CScreenPoint &)((const CGNamePoint &)m_icons[variant].m_textOrigin + position - (const CGNamePoint &)m_icons[variant].m_textPosition),
                                 m_icons[variant].m_textSize);
                for (int i = engine.arrange(text, labels, area, 0, 0x7fffffff) - 1; i >= 0; i--)
                    CGNameFontEngine::instance().draw(labels[i].m_length, font, labels[i].m_glyphs, labels[i].m_position, context,
                                                      CGNameOpaqueColor(colorOf(m_icons, variant)), 0);
                context->end();
            }
        }
    }
    return target;
}
