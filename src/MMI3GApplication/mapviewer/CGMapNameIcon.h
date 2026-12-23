#ifndef CGMAPNAMEICON_H
#define CGMAPNAMEICON_H

#pragma interface
#include "CGMapName.h"

class CGMapStylePOI {
public:
    virtual void poi0();
    virtual void poi1();
    virtual void poi2();
    virtual void poi3();
    virtual void poi4();
    virtual void poi5();
    virtual void poi6();
    virtual void poi7();
    virtual void poi8();
    virtual void releaseTexture(CGMapNameDrawContext *context, int isSingle);
    virtual void poi10();
    virtual void poi11();
    virtual void poi12();
    virtual int layout();
    virtual int textBounds(SGMapNamePoint *size, SGMapNamePoint *anchor, int variant);
    virtual int iconBounds(SGMapNamePoint *size, SGMapNamePoint *anchor, int variant);
};

struct SGMapNameLocation {
    unsigned long long m_tile __attribute__((packed, aligned(4)));
    unsigned short m_element;
    SGMapNamePoint m_position;
    int m_20;
    int m_type;
};

struct SGMapNameSource {
    int m_0;
    unsigned m_id;
    unsigned m_type;
    CGMapStylePOI *m_style;
    int m_16;
    int m_20;
    int m_image;
    int m_globalLow;
    int m_globalHigh;
    short m_layer;
    void *m_label;
    int m_priority;
    SGMapNamePoint m_position;
    unsigned long long m_tile __attribute__((packed, aligned(4)));
    unsigned short m_element;
    int m_isWithoutFace;
    int m_state;
};

class CGMapNameIcon : public CGMapName {
public:
    enum { StateNone, StateDrawn, StateHidden };

    CGMapNameIcon();
    virtual ~CGMapNameIcon();
    virtual void addCollisions(CGMapCollision *collision) __asm__("FUN_0929de78");
    virtual void draw(CGMapNameDrawContext *context, int pass, void *target);
    virtual void move(const SGMapNamePoint &offset) __asm__("FUN_0929e188");
    virtual void boundingRect(CGMapNameRect &rect, CGMapNameContext *view) __asm__("FUN_0929e568");
    virtual int overlaps(CGMapNameContext *context, const CGMapNameRect &rect) __asm__("FUN_0929e500");
    virtual int release(CGMapNameDrawContext *context) __asm__("FUN_0929d9f0");
    virtual void resetImages(CGMapNameDrawContext *context) __asm__("FUN_0929da5c");
    virtual int releaseImages(CGMapNameContext *view, int pass, CGMapNameDrawContext *context, void *target, int mode) __asm__("FUN_0929dadc");
    virtual int name11();
    virtual void location(SGMapNameLocation &location) __asm__("FUN_0929e45c");
    virtual unsigned id();
    virtual void removeFrom(CGMapCollision *collision, void *names) __asm__("FUN_0929da7c");
    virtual void trace();
    virtual const SGMapNamePoint &position();
    virtual int name17();
    virtual int isSame(const SGMapNameSource &source) __asm__("FUN_0929e3ac");
    virtual void set(CGMapNameContext *view, const SGMapNameSource &source) __asm__("FUN_0929dcfc");
    virtual int icon20();
    virtual int icon21();
    virtual int collect(CGMapNameContext *view, const SGMapNamePoint &from, CGMapNameDrawContext *context, const SGMapNamePoint &to, int kinds, int limit, void *result) __asm__("FUN_0929dbc0");
    virtual CGMapNameIcon *container();
    virtual const CGMapNameIcon *container() const;
    virtual void displayBounds(SGMapNamePoint *from, SGMapNamePoint *to);
    virtual int isElement(unsigned long long tile, unsigned short element) __asm__("FUN_0929e49e");
    virtual void updateBounds(SGMapNamePoint *size, SGMapNamePoint *anchor);

protected:
    int isSameElement(const SGMapNameSource &source) const { return m_element == source.m_element && m_tile == source.m_tile; }
    void init(CGMapNameContext *view, const SGMapNamePoint &position, unsigned short element, int globalLow, int globalHigh, int priority,
              unsigned long long tile, CGMapStylePOI *style)
    {
        m_priority = priority;
        m_kind = m_type;
        if (m_type == TypeText) {
            m_kind = TypeContained;
            m_priority = 1;
        }
        m_style = style;
        m_element = element;
        m_tile = tile;
        m_globalLow = globalLow;
        m_globalHigh = globalHigh;
        m_state = StateNone;
        m_position = m_geoPosition = position;
        view->toDisplay(m_position);
        if (m_style)
            m_target.setLayout(m_style->layout(), 229);
    }

    int m_state;
    int m_priority;
    int m_kind;
    short m_layer;
    SGMapNamePoint m_geoPosition;
    SGMapNamePoint m_position;
    SGMapNamePoint m_anchor;
    SGMapNamePoint m_size;
    unsigned short m_element;
    unsigned long long m_tile __attribute__((packed, aligned(4)));
    int m_globalLow;
    int m_globalHigh;
    CGMapNameTarget m_target;
    int m_drawMode;
    CGMapStylePOI *m_style;
    int m_108;
    float m_faceScale;
    SGMapNameFaceAnchor m_faceAnchor;
};

#endif
