#ifndef CGGRPOLYGONCONTAINER_H
#define CGGRPOLYGONCONTAINER_H

#pragma interface

#include "CGGRDrawContext.h"
#include "CGGRTile.h"
#include "CGColor.h"

class CGGRTextureImage;

class CGGROffset {
public:
    CGGROffset(short x, short y) : m_x(x), m_y(y) {}
    ~CGGROffset() {}
    CGGROffset &operator=(const CGGROffset &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

private:
    short m_x;
    short m_y;
};

struct CGFloatColor : public CGColor {
    CGFloatColor(float red, float green, float blue, float alpha);
};

class CGGRPolygonItem {
public:
    ~CGGRPolygonItem();
    CGGRPolygonItem *next() const { return m_next; }
    CGGRPolygonItem *nextInTile() const { return m_nextInTile; }
    void fill(SGGRDrawContext *context, int isOutline) __asm__("FUN_092f3dc4");
    void draw(SGGRDrawContext *context, const CGColor &fill, const CGColor &border, const CGColor &shadow,
              const CGGROffset &offset) __asm__("FUN_092f407c");

private:
    int m_0;
    CGGRPolygonItem *m_next;
    CGGRPolygonItem *m_nextInTile;
};

struct SGGRPolygonFill {
    CGColor m_color;
    CGGRTextureImage *m_texture;
    CGColor m_outlineColor;
    int m_hasOutline;
    int m_width;
    CGColor m_borderColor;
    int m_24;
    int m_isRaised;
    int m_isFixed;
    int m_emboss;
};

class CGGRPolygonFillStyle {
public:
    const SGGRPolygonFill &fill() const __asm__("FUN_09320fac");
    int passAt(int pass) const __asm__("FUN_09321068");
};

class CGGRPolygonContainerBase {
public:
    virtual ~CGGRPolygonContainerBase();

protected:
    int m_4;
    CGGRPolygonItem *m_first;
    int m_12;
    CGGRPolygonItem *m_firstInTile;
    int m_20[3];
    CGGRTile *m_tile;
    int m_36;
};

class CGGRPolygonContainer : public CGGRPolygonContainerBase {
public:
    virtual ~CGGRPolygonContainer();
    virtual const void *bounds() const;
    virtual int draw(SGGRDrawContext *context) __asm__("FUN_092f2e8c");
    virtual int unused4();
    virtual void unused5();
    virtual void unused6();
    virtual void unused7();
    virtual void unused8();
    virtual void drawItems(SGGRDrawContext *context, const CGColor &color, const CGGROffset &offset) __asm__("FUN_092f2af8");
    virtual void fillItems(SGGRDrawContext *context, int isOutline) __asm__("FUN_092f2b8c");

private:
    void drawShadow(SGGRDrawContext *context) __asm__("FUN_092f2418");
    void drawOutline(SGGRDrawContext *context) __asm__("FUN_092f2618");
    void drawEmbossed(SGGRDrawContext *context) __asm__("FUN_092f2724");
    void drawBorder(SGGRDrawContext *context) __asm__("FUN_092f2924");
    void drawFill(SGGRDrawContext *context) __asm__("FUN_092f2c04");

    CGGRPolygonFillStyle *m_style;
};

#endif
