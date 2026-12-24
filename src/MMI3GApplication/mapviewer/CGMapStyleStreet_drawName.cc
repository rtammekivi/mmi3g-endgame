/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CGNameRectC1ERK11CGNamePointRK10CGNameSize=0x080bc2a0 */
#include "CGMapStyleStreet.h"

struct CGMapStreetText {
    virtual void text0();

    unsigned m_length;
};

class CGNameSize {
public:
    CGNameSize(int width, int height) : m_width(width), m_height(height) {}
    ~CGNameSize() {}

private:
    int m_width;
    int m_height;
};

class CGNameRect {
public:
    CGNameRect(const CGNamePoint &origin, const CGNameSize &size);

private:
    int m_0[4];
};

class CGNamingTexturedInitializer {
public:
    enum { AlignCenter = 0, AlignTop = 32 };

    void setText(const CGMapStreetText *text) __asm__("FUN_09270b54");
    void addText(const CGMapFont *font, unsigned color, const CGNameRect &area, int horizontal, int vertical, int first, int last, int isFilled)
        __asm__("FUN_09271168");
    void addFilling(const CGMapFont *font, unsigned color, int isOutlined) __asm__("FUN_092711c4");
};

enum { MaximumLength = 90, TextureSize = 1000 };

void CGMapStyleStreet::drawName(CGNamingTexturedInitializer *const initializer, const CGMapStreetText *text, int isSelected)
{
    const SGMapStreetName *style = nameStyle(isSelected);
    int isDrawable = (text->m_length <= MaximumLength) & (style != 0);
    if (isDrawable) {
        const CGMapFont *innerFont = m_context->font(style->m_font);
        const CGMapFont *font = innerFont;
        if (font) {
            initializer->setText(text);
            int outline = style->m_outline;
            const CGMapFont *fillFont = 0;
            unsigned color = style->m_color;
            unsigned outlineColor = style->m_outlineColor;
            if (outline == SGMapStreetName::OutlineFont) {
                fillFont = m_context->font(style->m_outlineFont);
                if (fillFont) {
                    font = fillFont;
                    fillFont = innerFont;
                    unsigned fillColor = color;
                    color = outlineColor;
                    outlineColor = fillColor;
                }
            }
            CGNamePoint offset;
            if (outline && style->m_outline != SGMapStreetName::OutlineFont) {
                offset.set(style->m_outlineSize.m_x, style->m_outlineSize.m_y);
                CGNamePoint corners[4] = {
                    CGNamePoint(-offset.m_x, outline == SGMapStreetName::OutlineDiagonal ? -offset.m_y : 0),
                    CGNamePoint(outline == SGMapStreetName::OutlineDiagonal ? -offset.m_x : 0, offset.m_y),
                    CGNamePoint(offset.m_x, outline == SGMapStreetName::OutlineDiagonal ? offset.m_y : 0),
                    CGNamePoint(outline == SGMapStreetName::OutlineDiagonal ? offset.m_x : 0, -offset.m_y)
                };
                signed char corner = 4;
                if (outline == SGMapStreetName::OutlineShadow) {
                    corners[0].m_x = offset.m_x;
                    corners[0].m_y = offset.m_y;
                    corner = 1;
                }
                while (--corner >= 0)
                    initializer->addText(font, outlineColor, CGNameRect(corners[corner] + offset, CGNameSize(TextureSize, TextureSize)),
                                         CGNamingTexturedInitializer::AlignCenter, CGNamingTexturedInitializer::AlignTop, 0, text->m_length - 1, 0);
            }
            CGNameRect area(offset, CGNameSize(TextureSize, TextureSize));
            initializer->addText(font, color, area, CGNamingTexturedInitializer::AlignCenter, CGNamingTexturedInitializer::AlignTop, 0,
                                 text->m_length - 1, fillFont == 0);
            if (fillFont)
                initializer->addFilling(fillFont, outlineColor, outline != 0);
        }
    }
}
