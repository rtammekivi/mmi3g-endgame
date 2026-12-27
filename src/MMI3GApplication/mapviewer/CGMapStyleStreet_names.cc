/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV19CGPathStepperLinear=0x0982e54c _ZN17CGPathStepperBaseD2Ev=0x08d03d40 _ZN16CGMapStyleStreet8nameSizeEPKiR14SGMapStyleSizePii=0x0926a96c _ZN10CGNameRectC1Ev=0x080bbd60 _ZN12CGNameEngineC1Ev=0x08cfc1a0 _ZN19CGPathStepperSplineC1Ev=0x08cff580 _ZN19CGPathStepperSplineD1Ev=0x08cffa58 _ZN19CGPathStepperLinearC1Ev=0x08d0198c */
#include "CGMapStyleStreet.h"
#include "CGPathStepperSpline.h"

class CGNameRect {
public:
    CGNameRect() __asm__("FUN_080bbd60");
    int bottom() const { return m_origin.m_y + m_size.m_height; }

    CGNamePoint m_origin;
    SGMapStyleSize m_size;
};

class CGMapFont {
public:
    void getBounds(unsigned short code, CGNameRect &bounds) const __asm__("FUN_08cff0bc");
};

class CGNameEngine {
public:
    enum { AlignLeft = 0, AlignBaseline = 0, AlignMiddle = 16 };

    CGNameEngine();
    void setFont(const CGMapFont *font) __asm__("FUN_08cfb654");
    void setAlignment(int horizontal, int vertical) __asm__("FUN_08cfb664");
    int arrange(const int *text, CGPRFGlyph *glyphs, const CGNameRect &area, unsigned flags, int length) const __asm__("FUN_08cfbf08");
    void getExtent(const int *text, unsigned length, CGNameRect &extent, CGNamePoint *overhang, int *ascent) const __asm__("FUN_08cfc458");
    int layoutAlong(const CGNamePoint &from, const CGNamePoint &to, const int *text, CGPRFGlyph *glyphs, CGPRFObstacle *obstacle, int layer,
                    CScreenRect *bounds) const __asm__("FUN_08cfd6b0");
    int layoutPath(const CGPathPoint *points, int count, const int *text, CGPRFGlyph *glyphs, const CGFixedValue &offset, CGPRFObstacle *obstacle,
                   int spaces, int layer, int spacing, CScreenRect *bounds, int maximumTurn, int isRotated) const __asm__("FUN_08cfc6e8");
    void setStepper(CGPathStepperBase *stepper) { m_stepper = stepper; }

private:
    int m_0[9];
    CGPathStepperBase *m_stepper;
};

enum { MaximumLength = 1000, MaximumTurn = 30, MotorwayIndex = 9 };

void perpendicular(int deltaX, int deltaY, const CGFixedValue &distance, CGNamePoint &offset) __asm__("FUN_09269a68");

int CGMapStyleStreet::arrangeName(const int *text, CGPRFGlyph *glyphs, int isSelected)
{
    int isArranged = 0;
    const SGMapStreetName *style = nameStyle(isSelected);
    if (((text != 0) & (style != 0)) != 0) {
        const CGMapFont *font = m_context->font(style->m_font);
        if (font) {
            CGNameEngine engine;
            engine.setFont(font);
            engine.setAlignment(CGNameEngine::AlignLeft, CGNameEngine::AlignBaseline);
            CGNameRect area;
            isArranged = engine.arrange(text, glyphs, area, 0, 0x7fffffff) != 0;
        }
    }
    return isArranged;
}

void CGMapStyleStreet::nameOffset(const int *text, CGFixedValue &offset, const CGMapFont *font, int isSelected)
{
    const SGMapStreetName *style = nameStyle(isSelected);
    if (((text != 0) & (style != 0)) != 0) {
        int anchor = style->m_flags & SGMapStreetName::AnchorMask;
        if (anchor == SGMapStreetName::AnchorTop) {
            CGNameRect bounds;
            int bottom = 0;
            for (; *text; text++) {
                font->getBounds(*text, bounds);
                int end = bounds.bottom();
                if (end > bottom)
                    bottom = end;
            }
            offset = CGFixedValue(-bottom / 2);
        } else if (anchor == SGMapStreetName::AnchorCenter) {
            offset = CGFixedValue(lineWidth() / 2);
        } else if (anchor == SGMapStreetName::AnchorCenterOffset) {
            offset = CGFixedValue(style->m_offset) + CGFixedValue(lineWidth() / 2);
        } else if (anchor == SGMapStreetName::AnchorOffset) {
            offset = CGFixedValue(style->m_offset);
        }
    }
}

int CGMapStyleStreet::layoutName(const CGPathPoint *points, int count, const int *text, CGPRFGlyph *glyphs, CGPRFObstacle *const obstacle, int spacing,
                                 int alignment, CScreenRect *bounds, int isSelected)
{
    int isPlaced = 0;
    const SGMapStreetName *style = nameStyle(isSelected);
    if (((text != 0) & (style != 0)) != 0) {
        const CGMapFont *font = m_context->font(style->m_font);
        if (font) {
            CGNameEngine engine;
            engine.setFont(font);
            engine.setAlignment(alignment, CGNameEngine::AlignMiddle);
            CGFixedValue offset;
            nameOffset(text, offset, font, isSelected);
            if (namePath() == SGMapStreetName::PathSpline) {
                CGPathStepperSpline stepper;
                stepper.setSmoothing(style->m_flags & SGMapStreetName::AlignmentMask);
                engine.setStepper(&stepper);
                isPlaced = engine.layoutPath(points, count, text, glyphs, offset, obstacle, m_index == MotorwayIndex ? 7 : 3, 0, spacing, bounds,
                                             MaximumTurn, m_context->isRotated());
            } else {
                CGPathStepperLinear stepper;
                stepper.setSmoothing(style->m_flags & SGMapStreetName::AlignmentMask);
                engine.setStepper(&stepper);
                isPlaced = engine.layoutPath(points, count, text, glyphs, offset, obstacle, m_index == MotorwayIndex ? 7 : 3, 0, spacing, bounds,
                                             MaximumTurn, m_context->isRotated());
            }
        }
    }
    return isPlaced;
}

int CGMapStyleStreet::layoutName(const CGNamePoint &from, const CGNamePoint &to, const int *text, CGPRFGlyph *glyphs, CGPRFObstacle *obstacle,
                                 int alignment, CScreenRect *bounds, int isSelected)
{
    int isPlaced = 0;
    const SGMapStreetName *style = nameStyle(isSelected);
    if (((text != 0) & (style != 0)) != 0) {
        const CGMapFont *font = m_context->font(style->m_font);
        if (font) {
            CGNamePoint delta;
            CGNameEngine engine;
            engine.setFont(font);
            engine.setAlignment(alignment, CGNameEngine::AlignMiddle);
            CGFixedValue offset;
            nameOffset(text, offset, font, isSelected);
            int isShifted = offset != CGFixedValue(0) && (from.m_x != to.m_x || from.m_y != to.m_y);
            if (isShifted)
                perpendicular(to.m_x - from.m_x, to.m_y - from.m_y, offset, delta);
            isPlaced = engine.layoutAlong(from + delta, to + delta, text, glyphs, obstacle, 0, bounds);
        }
    }
    return isPlaced;
}

static inline void measure(const CGNameEngine &engine, const int *text, CGNameRect &extent, int *ascent)
{
    engine.getExtent(text, MaximumLength, extent, 0, ascent);
}

int CGMapStyleStreet::nameSize(const int *text, SGMapStyleSize &size, int *ascent, int isSelected)
{
    const SGMapStreetName *style = nameStyle(isSelected);
    int hasSize = 0;
    *ascent = 0;
    if (((style != 0) & (text != 0)) != 0) {
        const CGMapFont *font = m_context->font(style->m_font);
        if (style->m_outline == SGMapStreetName::OutlineFont) {
            const CGMapFont *outlineFont = m_context->font(style->m_outlineFont);
            if (outlineFont)
                font = outlineFont;
        }
        if (font) {
            CGNameEngine engine;
            CGNameRect extent;
            engine.setFont(font);
            engine.setAlignment(CGNameEngine::AlignLeft, CGNameEngine::AlignMiddle);
            measure(engine, text, extent, ascent);
            size.m_width = extent.m_size.m_width;
            size.m_height = extent.m_size.m_height;
            int width = 0;
            int height = 0;
            if (style->m_outline == SGMapStreetName::OutlineShadow) {
                width = style->m_outlineSize.m_x;
                height = style->m_outlineSize.m_y;
            }
            if (style->m_outline == SGMapStreetName::OutlineDiagonal || style->m_outline == SGMapStreetName::OutlineStraight) {
                width = style->m_outlineSize.m_x * 2;
                height = style->m_outlineSize.m_y * 2;
            }
            size.m_width += width;
            size.m_height += height;
            hasSize = 1;
        }
    }
    return hasSize;
}
