#ifndef CGMAPNAMEAREA_H
#define CGMAPNAMEAREA_H

#pragma interface
#include "CGMapName.h"

class CGMapNameShape;
class CGMapNameTileSource;
struct SGMapNameShapePoint;

class CGMapNameAreaText {
public:
    virtual void text0();
    virtual void destroy();
    virtual const unsigned *name();

    int m_length;
};

struct SGMapNameTileHandle {
    SGMapNameTileHandle() : m_low(0), m_high(0) {}
    int isNull() const { return !m_low && !m_high; }
    SGMapNamePoint &position() { return *(SGMapNamePoint *)this; }
    void set(unsigned low, unsigned high)
    {
        m_low = low;
        m_high = high;
    }
    void clear()
    {
        m_low = 0;
        m_high = 0;
    }

    unsigned m_low;
    unsigned m_high;
};

struct SGMapNameAreaElement {
    SGMapNameAreaElement();

    CGMapNameTarget m_target;
    SGMapNameAreaElement *m_next;
    SGMapNameTileHandle m_tile;
    SGMapNamePoint m_position;
};

class CGMapStyleAreaName {
public:
    void measure(const unsigned *text, CGMapNameRect *bounds, int length) __asm__("FUN_0927d4bc");
    void draw(CGMapNameDrawContext *context, SGMapNameAreaElement *element, const SGMapNamePoint &position, const unsigned *text, int length) __asm__("FUN_0927d564");
};

struct SGMapNameAreaSource {
    unsigned m_id;
    int m_4;
    CGMapStyleAreaName *m_style;
    CGMapNameAreaText *m_text;
    CGMapNameShape *m_shape;
};

class CGMapNameArea : public CGMapName {
public:
    CGMapNameArea();
    virtual ~CGMapNameArea();
    virtual void addCollisions(CGMapCollision *collision) __asm__("FUN_0929ee68");
    virtual void draw(CGMapNameDrawContext *context, int pass, int isAll, void *target) __asm__("FUN_0929eee0");
    virtual void move(const SGMapNamePoint &offset) __asm__("FUN_0929ee38");
    virtual void boundingRect(CGMapNameRect &rect, CGMapNameContext *view);
    virtual int overlaps(CGMapNameContext *context, const CGMapNameRect &rect);
    virtual void release(CGMapNameDrawContext *context) __asm__("FUN_0929ed44");
    virtual void resetImages(CGMapNameDrawContext *context);
    virtual int releaseImages(CGMapNameContext *view, const SGMapNamePoint &offset, CGMapNameDrawContext *context, void *target, int mode) __asm__("FUN_0929ed98");
    void set(SGMapNameAreaSource *source) __asm__("FUN_0929eb08");
    void releaseWithoutTile(CGMapNameDrawContext *context) __asm__("FUN_0929eb88");
    int update(CGMapNameContext *view, CGMapNameDrawContext *context, unsigned flags, int mode) __asm__("FUN_0929f830");
    int addElements(CGMapNameContext *view, CGMapNameTileSource *source, int mode) __asm__("FUN_0929f654");
    void addElement(CGMapNameContext *view, const SGMapNamePoint &margin, const SGMapNamePoint *triangle) __asm__("FUN_0929f010");
    void addPoints(CGMapNameContext *view, const SGMapNameShapePoint *points, unsigned short count) __asm__("FUN_0929f1fc");
    void removeEmpty() __asm__("FUN_0929ec14");
    int releaseOutside(CGMapNameContext *view, CGMapNameDrawContext *context, int mode) __asm__("FUN_0929ec80");

private:
    void clear() __asm__("FUN_0929e9e8");

    CGMapStyleAreaName *m_style;
    CGMapNameShape *m_shape;
    CGMapNameAreaText *m_text;
    SGMapNameAreaElement *m_elements;
    unsigned m_id;
    CGMapNameRect m_bounds;
};

#endif
