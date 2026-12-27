#ifndef CGPRFENGINE_H
#define CGPRFENGINE_H

#pragma interface

#include "CGPRFont.h"

inline int isSingleByte(const CHBString &text) { return static_cast<unsigned>(text.size()) <= static_cast<unsigned>(text.length()); }

class CGPathStepperBase;
class CGFixedValue;
struct CGPathPoint;

class CGPRFObstacle {
public:
    enum { Blocked = 2 };

    virtual ~CGPRFObstacle();
    virtual int test(int left, int top, int right, int bottom, int layer, int first, int last, int, int, int) = 0;
};

class CGPRFEngine {
public:
    enum HorizontalAlignment { AlignLeft = 0, AlignCenter = 1, AlignRight = 2 };
    enum VerticalAlignment { AlignBaseline = 0, AlignMiddle = 16, AlignTop = 32, AlignBottom = 48 };
    enum { Ellipsis = 0x2026, TwoDotLeader = 0x2025 };

    CGPRFEngine();
    void setFont(const CGPRFont *font) __asm__("FUN_08cfb654");
    void setAlignment(HorizontalAlignment horizontal, VerticalAlignment vertical) __asm__("FUN_08cfb664");
    bool layout(const CScreenPoint &position, const int *text, unsigned length, CGPRFGlyph *glyphs) const __asm__("FUN_08cfb678");
    bool layout(const CScreenPoint &position, const CHBString &text, CGPRFGlyph *glyphs) const __asm__("FUN_08cfb840");
    bool createOutlines(const CGPRFont *font, const CGPRFGlyph *glyphs, CGPRFGlyph *outlines, int count) const __asm__("FUN_08cfba30");
    int arrange(CGPRFGlyph *glyphs, int count, const CScreenRect &area, const CScreenPoint &first, const CScreenPoint &last, unsigned flags) const __asm__("FUN_08cfbbac");
    int arrange(const int *text, CGPRFGlyph *glyphs, const CScreenRect &area, unsigned flags, int length) const __asm__("FUN_08cfbf08");
    int arrange(const CHBString &text, CGPRFGlyph *glyphs, const CScreenRect &area, unsigned flags) const __asm__("FUN_08cfc060");
    void getExtent(const CHBString &text, CScreenRect &extent, CScreenPoint *overhang) const __asm__("FUN_08cfc1ec");
    void getExtent(const int *text, unsigned length, CScreenRect &extent, CScreenPoint *overhang, int *ascent) const __asm__("FUN_08cfc458");
    bool layoutPath(const CGPathPoint *points, int count, const int *text, CGPRFGlyph *glyphs, const CGFixedValue &translation, CGPRFObstacle *obstacle, int layer, int offsetFromStart, int isForward, CScreenRect *bounds, UInt16 maximumTurn, int isRotated) const __asm__("FUN_08cfc6e8");
    bool layoutRotated(const CScreenPoint &position, const int *text, CGPRFGlyph *glyphs, int angle, CScreenRect *bounds, CGPRFObstacle *obstacle, int layer, int) const __asm__("FUN_08cfd494");
    bool layoutAlong(const CScreenPoint &from, const CScreenPoint &to, const int *text, CGPRFGlyph *glyphs, CGPRFObstacle *obstacle, int layer, CScreenRect *bounds) const __asm__("FUN_08cfd6b0");

private:
    HorizontalAlignment m_horizontal;
    VerticalAlignment m_vertical;
    CScreenRect m_area;
    const CGPRFont *m_font;
    int m_isDirectionWanted;
    int m_isExact;
    CGPathStepperBase *m_stepper;
};

#endif
