/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN11CScreenRectC1Ev=0x080bbd60 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN7CGColorC1Ei=0x08cf939e */
#include "CGMapJVRenderer.h"

class CGMapFontProvider {
public:
    virtual const CGMapFont *font(unsigned char configuration) const;
};

class CGMapSignTexts;

void drawText(const CHBString &text, const CGMapJVOverlay *overlay, const CGMapFont *font, CGLContext &context,
              const CScreenSize &size, int alignment) __asm__("FUN_08cf982c");
void drawSign(CGLContext &context, const CScreenSize &size, CGMapFontProvider &fonts, int style, const CGMapSignTexts *texts)
    __asm__("FUN_08d210f8");
void drawLabel(CGLContext &context, const CScreenSize &size, CGMapFontProvider &fonts, const CScreenPoint &position,
               const CGImage *image, const CGMapJVLabelStyle &style, const CHBString &text) __asm__("FUN_08d52784");

class CGMapSignLabel {
public:
    virtual ~CGMapSignLabel();
    virtual void drawLabel(const CScreenPoint &position, const CGImage *image, const CGMapJVLabelStyle &style,
                           const CHBString &text) const __asm__("FUN_08d528c4");
    virtual void slot3();
    virtual void draw(CGLContext &context, const CScreenSize &size, CGMapFontProvider &fonts) __asm__("FUN_08d4ff64");
    virtual void getTarget(CGLContext **context, const CScreenSize **size, CGMapFontProvider **fonts) const;
    virtual const CGMapSignTexts *texts() const;

private:
    char m_4[0x84];
    int m_style;
};

static inline void drawImageAt(CGLContext &context, const CScreenSize &size, const CGImage *image, const CScreenPoint &position)
{
    CScreenPoint origin;
    origin.m_x = 0;
    origin.m_y = 0;
    context.drawImage(size, image, CScreenRect(position, CScreenSize(image->width(), image->height())), origin,
                      CGColor(0), 1);
}

static inline void drawLabelText(CGLContext &context, const CScreenSize &size, CGMapFontProvider &fonts,
                                 const CScreenPoint &position, const CGMapJVLabelStyle &style, const CHBString &text)
{
    CGMapJVOverlay overlay;
    overlay.m_rect = CScreenRect(style.m_offset + position, style.m_size);
    overlay.m_configuration = style.m_configuration;
    overlay.m_color = style.m_color;
    overlay.m_isColorSet = 1;
    overlay.m_fontSize = 16;
    drawText(text, &overlay, fonts.font(style.m_configuration), context, size, 0);
}

void drawLabel(CGLContext &context, const CScreenSize &size, CGMapFontProvider &fonts, const CScreenPoint &position,
               const CGImage *image, const CGMapJVLabelStyle &style, const CHBString &text)
{
    drawImageAt(context, size, image, position);
    drawLabelText(context, size, fonts, position, style, text);
}

void CGMapSignLabel::drawLabel(const CScreenPoint &position, const CGImage *image, const CGMapJVLabelStyle &style,
                               const CHBString &text) const
{
    CGLContext *context = 0;
    const CScreenSize *size = 0;
    CGMapFontProvider *fonts = 0;
    getTarget(&context, &size, &fonts);
    if (context && size && fonts) {
        context->drawImage(*size, image, CScreenRect(position, CScreenSize(image->width(), image->height())),
                           CScreenPoint(0, 0), CGColor(0), 1);
        CGMapJVOverlay overlay;
        overlay.m_rect = CScreenRect(style.m_offset + position, style.m_size);
        overlay.m_configuration = style.m_configuration;
        overlay.m_color = style.m_color;
        overlay.m_isColorSet = 1;
        overlay.m_fontSize = 16;
        drawText(text, &overlay, fonts->font(overlay.m_configuration), *context, *size, 0);
    }
}

void CGMapSignLabel::draw(CGLContext &context, const CScreenSize &size, CGMapFontProvider &fonts)
{
    drawSign(context, size, fonts, m_style, texts());
}
