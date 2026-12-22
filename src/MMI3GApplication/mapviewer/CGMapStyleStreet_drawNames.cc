/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN11CGNameColorC1Ej=0x08cf939e _ZN13CGNameOutlineC1Ev=0x08cfc1a0 */
#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char mapStyleStreetFile[] __asm__("s_099fae30");

class CGNamePoint {
public:
    CGNamePoint() : m_x(0), m_y(0) {}
    CGNamePoint(int x, int y) : m_x(x), m_y(y) {}
    ~CGNamePoint() {}
    CGNamePoint operator+(const CGNamePoint &other) const { return CGNamePoint(m_x + other.m_x, m_y + other.m_y); }
    CGNamePoint operator-(const CGNamePoint &other) const { return CGNamePoint(m_x - other.m_x, m_y - other.m_y); }

    int m_x;
    int m_y;
};

class CGNameColor {
public:
    CGNameColor(unsigned value);

protected:
    unsigned m_value;
};

class CGNameOpaqueColor : public CGNameColor {
public:
    CGNameOpaqueColor(const CGNameColor &color) : CGNameColor(color) { m_value |= 0xff000000; }
    ~CGNameOpaqueColor() {}
};

class CGNameFont;
class CGNameImage;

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

class CGMapDrawTarget;

class CGMapDrawContext {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual CGMapDrawTarget *begin(int layer) = 0;
    virtual void drawImage(CGNameImage *image, const CGNameColor &color, const CGNamePoint &position, float angle, const CGNamePoint &center = CGNamePoint(), const CGNameColor &background = CGNameColor(0), int left = 0, int top = 0, int right = 0, int bottom = 0, const CGNamePoint &offset = CGNamePoint()) = 0;
    virtual void v38() = 0;
    virtual void end() = 0;
};

class CGNameImageCache {
public:
    CGNameImage *find(int image, CGMapDrawContext *context, void *loader) __asm__("FUN_08d2006c");
};

struct CGNameImageStore {
    int m_0;
    int m_loader[2];
    CGNameImageCache m_cache;
};

class CGMapNameDevice {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual CGNameFont *font(unsigned short id) = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual int isRotated() = 0;

    int m_4[4];
    CGNameImageStore *m_images;
    int m_24[54];
    int m_layer;
};

class CGNameFontEngine {
public:
    void construct() __asm__("FUN_08cfa26c");
    int draw(unsigned short length, CGNameFont *font, unsigned short glyphs, const CGNamePoint &position, CGMapDrawContext *context, const CGNameColor &color, int isRotated) __asm__("FUN_08cfb088");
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

class CGNameOutline {
public:
    CGNameOutline();
    void setFont(CGNameFont *font) __asm__("FUN_08cfb654");
    bool create(CGNameFont *font, const CGMapNameLabel *labels, CGMapNameLabel *outlines, int count) __asm__("FUN_08cfba30");

private:
    int m_0[10];
};

struct CGMapNameStyle {
    enum {
        OUTLINE_DIAGONAL = 1,
        OUTLINE_STRAIGHT = 2,
        OUTLINE_SHADOW = 3,
        OUTLINE_FONT = 4
    };

    int m_0[2];
    int m_font;
    CGNameColor m_color;
    unsigned m_outline;
    CGNamePoint m_outlineOffset;
    CGNameColor m_outlineColor;
    int m_32[2];
    int m_outlineFont;
    int m_image;
    int m_48[2];
    CGNamePoint m_imageCenter;
};

struct CGMapDrawTargetPtr {
    void attach(CGMapDrawTarget *target)
    {
        if (m_target)
            hbAssertFailed(137, mapStyleStreetFile);
        m_isEmpty = target == 0;
        m_target = target;
    }

    CGMapDrawTarget *m_target;
    int m_isEmpty;
};

class CGMapStyleStreet {
public:
    void drawNames(CGMapDrawContext *const context, CGMapDrawTargetPtr &result, CGMapNameLabel *labels, unsigned short count, const CGNamePoint &position, int isSelected) __asm__("FUN_09269be4");

private:
    int m_0;
    CGMapNameDevice *m_device;
    int m_8[10];
    const CGMapNameStyle *m_style;
    int m_52[2];
    const CGMapNameStyle *m_selectedStyle;
};

void CGMapStyleStreet::drawNames(CGMapDrawContext *const context, CGMapDrawTargetPtr &result, CGMapNameLabel *labels, unsigned short count, const CGNamePoint &position, int isSelected)
{
    unsigned labelCount = count;
    const CGMapNameStyle *style = isSelected && m_selectedStyle ? m_selectedStyle : m_style;
    bool hasLabels = labels && labelCount;
    if (!hasLabels || !style)
        return;
    CGNameFont *font = m_device->font(style->m_font);
    if (!font)
        return;
    CGMapDrawTarget *target = context->begin(m_device->m_layer);
    if (!target)
        return;
    if (style->m_image) {
        CGNameImage *image = m_device->m_images->m_cache.find(style->m_image, context, m_device->m_images->m_loader);
        if (image)
            context->drawImage(image, CGNameColor(0), position - style->m_imageCenter, 0.0f);
    }
    unsigned outline = style->m_outline;
    if (outline == CGMapNameStyle::OUTLINE_SHADOW) {
        const CGNamePoint &offset = style->m_outlineOffset;
        for (unsigned i = 0; i < labelCount; i++) {
            CGNameFontEngine::instance().draw(labels[i].m_length, font, labels[i].m_glyphs, (m_device->isRotated() ? labels[i].m_rotatedPosition : labels[i].m_position) + offset, context, CGNameOpaqueColor(style->m_outlineColor), m_device->isRotated());
        }
    }
    if (outline == CGMapNameStyle::OUTLINE_DIAGONAL || outline == CGMapNameStyle::OUTLINE_STRAIGHT) {
        int x = style->m_outlineOffset.m_x;
        int y = style->m_outlineOffset.m_y;
        CGNamePoint offsets[4] = {
            CGNamePoint(-x, outline == CGMapNameStyle::OUTLINE_DIAGONAL ? -y : 0),
            CGNamePoint(outline == CGMapNameStyle::OUTLINE_DIAGONAL ? -x : 0, y),
            CGNamePoint(x, outline == CGMapNameStyle::OUTLINE_DIAGONAL ? y : 0),
            CGNamePoint(outline == CGMapNameStyle::OUTLINE_DIAGONAL ? x : 0, -y)
        };
        for (signed char side = 3; side >= 0; side--) {
            for (unsigned short i = 0; i < labelCount; i++) {
                CGNameFontEngine::instance().draw(labels[i].m_length, font, labels[i].m_glyphs, (m_device->isRotated() ? labels[i].m_rotatedPosition : labels[i].m_position) + offsets[side], context, CGNameOpaqueColor(style->m_outlineColor), m_device->isRotated());
            }
        }
    }
    if (style->m_outline == CGMapNameStyle::OUTLINE_FONT) {
        CGNameFont *outlineFont = m_device->font(style->m_outlineFont);
        if (outlineFont) {
            CGNameOutline generator;
            generator.setFont(font);
            CGMapNameLabel outlineLabel;
            unsigned short i = 0;
            if (m_device->isRotated()) {
                for (i = 0; i < labelCount; i++) {
                    int glyphs = labels[i].m_glyphs;
                    labels[i].m_glyphs = 0;
                    if (generator.create(outlineFont, &labels[i], &outlineLabel, 1)) {
                        CGNameFontEngine::instance().draw(outlineLabel.m_length, outlineFont, glyphs, labels[i].m_rotatedPosition, context, CGNameOpaqueColor(style->m_outlineColor), m_device->isRotated());
                    }
                    labels[i].m_glyphs = glyphs;
                }
            } else {
                for (i = 0; i < labelCount; i++) {
                    if (generator.create(outlineFont, &labels[i], &outlineLabel, 1)) {
                        CGNameFontEngine::instance().draw(outlineLabel.m_length, outlineFont, outlineLabel.m_glyphs, outlineLabel.m_position, context, CGNameOpaqueColor(style->m_outlineColor), m_device->isRotated());
                    }
                }
            }
        }
    }
    for (unsigned short i = 0; i < labelCount; i++) {
        CGNameFontEngine::instance().draw(labels[i].m_length, font, labels[i].m_glyphs, m_device->isRotated() ? labels[i].m_rotatedPosition : labels[i].m_position, context, CGNameOpaqueColor(style->m_color), m_device->isRotated());
    }
    context->end();
    if (target)
        result.attach(target);
}
