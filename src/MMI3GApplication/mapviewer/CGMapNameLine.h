#ifndef CGMAPNAMELINE_H
#define CGMAPNAMELINE_H

#pragma interface
#include "CGMapName.h"

class CGMapNameLineText {
public:
    virtual void text0();
    virtual void destroy();
    virtual const unsigned *name();

    unsigned m_length;
};

class CGMapNameLineCandidate;
struct SGMapNameLetter;
struct SGMapNameLineStyle;
class CGMapNameTileSource;
struct SGMapNamePlaces;

void releaseLineCandidates(CGMapNameLineCandidate *candidates) __asm__("FUN_09294000");

struct SGMapNameLineFont {
    int m_0[7];
    float m_scale;
    int isOutlined() const { return m_kind == 2; }
    int isTextured() const { return m_kind == 3; }
    int isFramed() const { return m_kind == 4; }

    unsigned m_kind : 3;
};

class CGMapNameLineFilter {
public:
    virtual int isFree(const CGMapNameRect &bounds, unsigned type, int isExact);
};

class CGMapNameLineFontCache {
public:
    virtual void font0();
    virtual void font1();
    virtual void font2();
    virtual void font3();
    virtual void font4();
    virtual void font5();
    virtual void font6();
    virtual void font7();
    virtual void font8();
    virtual int isRotated();
};

class CGMapStyleLineName {
public:
    virtual void style0();
    virtual void style1();
    virtual int isVisible();
    virtual int isNamed();
    virtual void style4();
    virtual void style5();
    virtual void style6();
    virtual void style7();
    virtual void style8();
    virtual CGMapStyleTexture *iconTexture(CGMapNameDrawContext *context);
    virtual void resetImages(CGMapNameDrawContext *context);
    void textExtent(SGMapNamePoint *from, SGMapNamePoint *size, SGMapNamePoint *anchor) __asm__("FUN_0926a310");
    int countRotated(const SGMapNameLetter *letters, unsigned length, unsigned *rotated, int mode) __asm__("FUN_0926a224");
    int layoutPath(const SGMapNamePoint *points, int count, const unsigned *text, SGMapNameLetter *letters, CGMapCollision *collision, int spacing,
                   int alignment, CGMapNameRect *bounds, int isSelected) __asm__("FUN_0926a658");
    int layoutPath(const SGMapNamePoint &from, const SGMapNamePoint &to, const unsigned *text, SGMapNameLetter *letters, CGMapCollision *collision,
                   int alignment, CGMapNameRect *bounds, int isSelected) __asm__("FUN_0926a828");
    int layoutText(const unsigned *text, SGMapNameLetter *letters, int mode) __asm__("FUN_0926a498");

    int maximumTurn() __asm__("FUN_09269a36");
    int kind() const { return m_font ? m_font->m_kind : 0; }
    int isDecorated() const { return (m_font && m_font->isFramed()) || (m_font && m_font->isTextured()); }

    CGMapNameLineFontCache *m_fonts;
    int m_8[10];
    SGMapNameLineFont *m_font;
};

struct SGMapNameLetter {
    SGMapNameLetter() : m_32(0), m_36(0), m_44(0)
    {
        m_flags.m_all = 0;
        m_56 = 0;
    }
    ~SGMapNameLetter() {}

    SGMapNamePoint m_position;
    SGMapNamePoint m_8;
    SGMapNamePoint m_offset;
    short m_width;
    short m_height;
    int m_28;
    float m_32;
    float m_36;
    int m_40;
    int m_44;
    int m_48;
    short m_52;
    union {
        int isRotated() const { return m_isRotated; }

        unsigned char m_isRotated : 1;
        unsigned char m_all;
    } m_flags;
    int m_56;

    short width() const { return m_flags.isRotated() ? m_height : m_width; }
    short height() const { return m_flags.isRotated() ? m_width : m_height; }
    int right() const { return m_position.x() + width() - 1; }
    int bottom() const { return m_position.y() + height() - 1; }
    void extent(int *left, int *top, int *right, int *bottom) const __asm__("FUN_08cfeed4");
};

struct SGMapNameLineStyle {
    SGMapNameLineStyle() __asm__("FUN_092946d0");
    SGMapNameLineStyle(int isForward, int alignment, int first, int last) : m_0(isForward), m_4(alignment), m_8(first), m_12(last) {}

    int m_0;
    int m_4;
    int m_8;
    int m_12;
};

struct SGMapNameLineElement {
    SGMapNameLineElement();
    ~SGMapNameLineElement();

    SGMapNameLetter *m_letters;
    SGMapNameLineStyle m_style;
    SGMapNamePoint m_20;
    SGMapNamePoint m_28;
    SGMapNamePoint m_36;
    SGMapNameFaceAnchor m_anchor;
    SGMapNamePoint m_center;
    unsigned long long m_tile;
    unsigned short m_element;
    unsigned short m_70;
    CGMapNameRect m_bounds;
    CGMapNameTarget m_target;
    SGMapNameLineElement *m_next;
};

struct CGMapObjectSelection;
struct CGMapPoiInfo;

struct SGMapStreetClass {
    enum { KindFerry = 2, KindTunnel = 3 };

    int kind() const { return m_kind; }
    int m_0[3];
    unsigned m_minimumPriority;
    int m_16[2];
    short m_24;
    unsigned char m_kind;
};

struct SGMapNameLineSource {
    int m_0;
    unsigned m_id;
    int m_8;
    CGMapNameLineText *m_text;
    CGMapNameLineCandidate *m_candidates;
    CGMapStyleLineName *m_style;
    int m_length;
    int m_28;
    int m_minimumZoom;
};

class CGMapNameLineBase : public CGMapName {
public:
    CGMapNameLineBase();
    virtual ~CGMapNameLineBase() {}
    virtual unsigned id();
    int findPlaces(CGMapNameContext *view, CGMapNameTileSource *source, SGMapNamePlaces *places, int isMostCentral) __asm__("FUN_09294104");
    void clearCandidates() __asm__("FUN_09294064");

protected:
    CGMapNameLineCandidate *m_candidates;
    unsigned m_id;
};

class CGMapNameLine : public CGMapNameLineBase {
public:
    CGMapNameLine(SGMapNameLineSource *source);
    virtual ~CGMapNameLine();
    virtual void addCollisions(CGMapCollision *collision) __asm__("FUN_0929556c");
    virtual void draw(CGMapNameDrawContext *context, int pass, int isAll, void *target) __asm__("FUN_09294f74");
    virtual void move(const SGMapNamePoint &offset) __asm__("FUN_092957c0");
    virtual int name5() __asm__("FUN_092962ec");
    virtual void boundingRect(CGMapNameRect &rect, CGMapNameContext *view) __asm__("FUN_092953cc");
    virtual int overlaps(CGMapNameContext *context, const CGMapNameRect &rect) __asm__("FUN_092958be");
    virtual void release(CGMapNameDrawContext *context) __asm__("FUN_09294884");
    virtual void resetImages(CGMapNameDrawContext *context) __asm__("FUN_09294900");
    virtual int releaseImages(CGMapNameContext *view, const SGMapNamePoint &offset, CGMapNameDrawContext *context, void *target, int mode) __asm__("FUN_0929496c");
    virtual void trace() __asm__("FUN_09294940");
    virtual int elementAt(const SGMapNamePoint &from, const SGMapNamePoint &to) __asm__("FUN_0929645c");
    virtual int isShown(const SGMapStreetClass *street, const CGMapNameContext *view) __asm__("FUN_09294c88");
    virtual void set(const SGMapNameLineSource &source) __asm__("FUN_09294bbc");
    virtual int update(CGMapNameContext *view, CGMapNameTileSource *tiles, SGMapNameLineSource *source, CGMapNameLineFilter *filter, int mode)
        __asm__("FUN_092989e4");
    virtual int refresh(CGMapNameContext *view, CGMapNameDrawContext *context, CGMapNameTileSource *tiles, int mode, int changes, SGMapNameLineSource *source,
                        int isForced) __asm__("FUN_0929806c");
    virtual int describe(CGMapPoiInfo *info, const SGMapNamePoint &point, int index) __asm__("FUN_092959ac");
    virtual int isSame(const SGMapNameLineSource &source) __asm__("FUN_0929589e");
    virtual int collectHits(const SGMapNamePoint &point, int radius, CGMapObjectSelection *hits) __asm__("FUN_09298b14");
    void updateTextured(CGMapNameContext *view, CGMapNameTileSource *source) __asm__("FUN_0929696c");
    void updateFaces(CGMapNameContext *view, CGMapNameTileSource *source) __asm__("FUN_09295cf0");
    int checkCollisions(CGMapCollision *collision) __asm__("FUN_092953e8");
    void updateBounds() __asm__("FUN_09298860");
    int isElementVisible(CGMapNameContext *view, const SGMapNameLineElement &element) __asm__("FUN_09296304");
    int distance(const SGMapNameLineElement *element, const SGMapNamePoint &point) __asm__("FUN_09295928");
    void clearElements(CGMapNameDrawContext *context) __asm__("FUN_09294748");
    void writeOutlines(struct FILE *file, CGMapNameContext *view) __asm__("FUN_09296550");
    int placeCentered(CGMapNameContext *view, SGMapNameLineElement *element, int unused, const SGMapNamePoint &from, const SGMapNamePoint &to)
        __asm__("FUN_09294cf4");
    int moveLetters(CGMapNameContext *view, const SGMapNamePoint &position, const SGMapNameSize &size, const SGMapNamePoint &target,
                    const SGMapNamePoint &origin, SGMapNameLineElement *&element, SGMapNameLetter *&letters) __asm__("FUN_09296718");
    int placeAlong(CGMapNameContext *view, int pointCount, unsigned shape, unsigned long long tile, SGMapNameLineElement *element, int changes,
                    const SGMapNameLineStyle *places, unsigned char placeCount, CGMapNameLineFilter *filter, int isForced, int mode) __asm__("FUN_09296fd4");
    int areLettersShown(CGMapNameContext *view);
    void placeElement(CGMapNameContext *view, CGMapNameTileSource *source, CGMapNameLineFilter *filter) __asm__("FUN_09297748");
    void removeCandidates(CGMapNameTileSource *source) __asm__("FUN_09294088");
    int updateElement(CGMapNameContext *view, CGMapNameDrawContext *context, CGMapNameTileSource *tiles, int isMoved, unsigned changes,
                      SGMapNameLineSource *source, int mode) __asm__("FUN_0929806c");
    void updateScale(CGMapNameContext *view) __asm__("FUN_09295b14");

private:
    CGMapNameLineText *m_text;
    SGMapNameSize m_textSize;
    int m_36;
    SGMapNameLineElement *m_elements;
    CGMapStyleLineName *m_style;
    CGMapStyleTexture m_texture;
    float m_scale;
    float m_offsetY;
    float m_baseline;
    int m_72;
    int m_mode;
    CGMapNameRect m_bounds;
};

#endif
