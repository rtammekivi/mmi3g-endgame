#ifndef CGMAPSTYLESTREET_H
#define CGMAPSTYLESTREET_H

#pragma interface
#include "CGMapLineStyles.h"
#include "CGMapStylePoint.h"

struct CGPRFGlyph;
class CGPRFObstacle;
class CGNamingTexturedInitializer;
struct CGMapStreetText;
class CGFixedValue;
class CScreenRect;
struct CGPathPoint;

struct SGMapStreetName {
    enum { OutlineDiagonal = 1, OutlineStraight = 2, OutlineShadow = 3, OutlineFont = 4 };
    enum { PathMask = 7, AnchorMask = 56, AnchorTop = 16, AnchorCenter = 24, AnchorOffset = 32, AnchorCenterOffset = 40, AlignmentMask = 192 };
    enum { PathSpline = 1 };

    unsigned m_from;
    unsigned m_to;
    int m_font;
    unsigned m_color;
    int m_outline;
    SGMapStylePosition m_outlineSize;
    unsigned m_outlineColor;
    int m_flags;
    int m_offset;
    int m_outlineFont;
    unsigned m_image;
    int m_48[2];
    SGMapStylePosition m_imageCenter;
};

struct SGMapStreetEnd {
    int m_width;
    unsigned m_color;
    unsigned m_borderColor;
    int m_size;
    int m_points;
    int m_isSecond;
};

struct SGMapStreetPrimitive {
    unsigned m_from;
    unsigned m_to;
    SGMapStreetEnd m_end;
};

struct SGMapStreetPrimitivePoint {
    int m_x;
    int m_y;
};

class CGMapStyleStreet : public CGMapStyle {
public:
    CGMapStyleStreet(CGMapPointContext *context, const char *name, int index, int isIPD);
    virtual ~CGMapStyleStreet();
    virtual int style2();
    virtual int isVisible();
    virtual int isEnabled();
    virtual int setEnabled(int isEnabled);
    virtual int nameSize(const int *text, SGMapStyleSize &size, int *ascent, int isSelected);
    virtual int isLineVisible();
    virtual int isDefined();
    virtual CGMapStyleTexture *acquireTexture(SGMapPointDrawing *drawing);
    virtual void releaseTexture(SGMapPointDrawing *drawing);
    void setRule(unsigned rule) __asm__("FUN_0926a272");
    void update(int isStyleChanged, int scale, bool isForced, int isDefault) __asm__("FUN_0926af54");
    int enableLine(int isEnabled) __asm__("FUN_0926b5e0");
    void drawName(CGNamingTexturedInitializer *initializer, const CGMapStreetText *text, int isSelected) __asm__("FUN_0926aa70");
    int arrangeName(const int *text, CGPRFGlyph *glyphs, int isSelected) __asm__("FUN_0926a498");
    void nameOffset(const int *text, CGFixedValue &offset, const CGMapFont *font, int isSelected) __asm__("FUN_0926a54c");
    int layoutName(const CGPathPoint *points, int count, const int *text, CGPRFGlyph *glyphs, CGPRFObstacle *obstacle, int spacing, int alignment,
                   CScreenRect *bounds, int isSelected) __asm__("FUN_0926a658");
    int layoutName(const CGNamePoint &from, const CGNamePoint &to, const int *text, CGPRFGlyph *glyphs, CGPRFObstacle *obstacle, int alignment,
                   CScreenRect *bounds, int isSelected) __asm__("FUN_0926a828");

private:
    int namePath() const { return m_name ? m_name->m_flags & SGMapStreetName::PathMask : 0; }
    int lineWidth() const __asm__("FUN_09269a46") __attribute__((pure));
    CGMapLineDevice *lineDevice() { return (CGMapLineDevice *)m_context->m_device; }
    const SGMapStreetName *nameStyle(int isSelected) const { return isSelected && m_selectedName ? m_selectedName : m_name; }

    int m_lineStyle;
    unsigned m_lineCount;
    const SGMapStyleTracesEntry *m_lines;
    const SGMapStyleTraces *m_line;
    unsigned m_primitiveCount;
    const SGMapStreetPrimitive *m_primitives;
    const SGMapStreetEnd *m_primitive;
    unsigned m_nameCount;
    const SGMapStreetName *m_names;
    const SGMapStreetName *m_name;
    unsigned m_selectedNameCount;
    const SGMapStreetName *m_selectedNames;
    const SGMapStreetName *m_selectedName;
    int m_hash;
    CGMapStyleTexture m_texture;
    unsigned short m_textureUsers;
    int m_index;
    int m_rule;
    int m_isIPD;
};

#endif
