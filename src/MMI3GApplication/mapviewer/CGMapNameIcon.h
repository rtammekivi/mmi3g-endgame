#ifndef CGMAPNAMEICON_H
#define CGMAPNAMEICON_H

#pragma interface
#include "CGMapName.h"

struct SGMapNameZoomRange {
    unsigned m_minimum;
    unsigned m_maximum;
    int m_8[5];
    int m_isGrouped;
    int m_32[10];
    int m_priority;
};

class CGMapStylePOI {
public:
    virtual void poi0();
    virtual void poi1();
    virtual void poi2();
    virtual int isVisible();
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
    void selectEntry() __asm__("FUN_0927a4c4");
    int maximumIconCount() __asm__("FUN_0927ac6c");
    int isInRange(unsigned zoom) const { return m_range && m_range->m_minimum <= zoom && m_range->m_maximum >= zoom; }
    int isVisibleAt(unsigned zoom)
    {
        selectEntry();
        return m_range && m_range->m_minimum <= zoom && m_range->m_maximum >= zoom;
    }

    int isGrouped()
    {
        selectEntry();
        return m_range && m_range->m_isGrouped;
    }

    int m_4[4];
    const SGMapNameZoomRange *m_range;
};

class CGMapStyleCityIcon : public CGMapStylePOI {
public:
    virtual int textBounds(SGMapNamePoint *size, SGMapNamePoint *anchor, int variant);
    virtual void releaseTextTexture(CGMapNameDrawContext *context);
    int iconHeight() __asm__("FUN_092775ac");
};

class CGMapStyleContainerIcon : public CGMapStylePOI {
public:
    virtual int icon14();
    virtual int iconBounds(SGMapNamePoint *size, SGMapNamePoint *anchor, int variant);
};

class CGMapNameText {
public:
    virtual void text0();
    virtual void destroy();
    virtual const unsigned *name();
    virtual unsigned *buffer();

    int m_length;
};

struct SGMapNameLocation {
    unsigned long long m_tile;
    unsigned short m_element;
    SGMapNamePoint m_position;
    int m_20;
    int m_type;
};

struct SGMapSourceHead {
    int m_0;
};

struct SGMapFoundName {
    unsigned m_id;
    unsigned m_type;
};

struct SGMapNameSource : SGMapSourceHead, SGMapFoundName {
    SGMapNameSource();
    ~SGMapNameSource();

    CGMapStylePOI *m_style;
    CGMapNameText *m_text;
    unsigned m_textPriority;
    int m_image;
    int m_globalLow;
    int m_globalHigh;
    short m_layer;
    void *m_label;
    int m_priority;
    SGMapNamePoint m_position;
    unsigned long long m_tile;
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
    virtual void draw(CGMapNameDrawContext *context, int pass, int isAll, void *target) __asm__("FUN_0929df6c");
    virtual void move(const SGMapNamePoint &offset) __asm__("FUN_0929e188");
    virtual void boundingRect(CGMapNameRect &rect, CGMapNameContext *view) __asm__("FUN_0929e568");
    virtual int overlaps(CGMapNameContext *context, const CGMapNameRect &rect) __asm__("FUN_0929e500");
    virtual void release(CGMapNameDrawContext *context) __asm__("FUN_0929d9f0");
    virtual void resetImages(CGMapNameDrawContext *context) __asm__("FUN_0929da5c");
    virtual int releaseImages(CGMapNameContext *view, const SGMapNamePoint &offset, CGMapNameDrawContext *context, void *target, int mode) __asm__("FUN_0929dadc");
    virtual int collectNames(CGMapObjectSelection *hits, const SGMapNamePoint &point, CGMapNameDrawContext *context, CGMapNameIds *ids) __asm__("FUN_0929e68c");
    virtual void location(SGMapNameLocation &location) __asm__("FUN_0929e45c");
    virtual unsigned id();
    virtual void removeFrom(CGMapCollision *collision, void *names) __asm__("FUN_0929da7c");
    virtual void trace();
    virtual const SGMapNamePoint &position();
    virtual int name17();
    virtual int isSame(const SGMapNameSource &source) __asm__("FUN_0929e3ac");
    virtual void set(CGMapNameContext *view, const SGMapNameSource &source) __asm__("FUN_0929dcfc");
    virtual int place(CGMapNameContext *view, int, int, int mode, int isForced) __asm__("FUN_0929e1ac");
    virtual int update(CGMapNameContext *view, const SGMapNameSource *source, int changes, CGMapNameDrawContext *context, int mode) __asm__("FUN_0929e27c");
    virtual int collect(CGMapNameContext *view, const SGMapNamePoint &point, CGMapNameContext *faceView, int radius, CGMapObjectSelection *hits, CGMapNameDrawContext *context, CGMapNameIds *ids) __asm__("FUN_0929dbc0");
    virtual CGMapNameIcon *container();
    virtual const CGMapNameIcon *container() const;
    virtual void displayBounds(SGMapNamePoint *from, SGMapNamePoint *to) __asm__("FUN_0929ddc4");
    virtual int isElement(unsigned long long tile, unsigned short element) __asm__("FUN_0929e49e");
    virtual void updateBounds(SGMapNameSize *size, SGMapNamePoint *anchor);
    const SGMapNamePoint &geoPosition() const { return m_geoPosition; }
    int shownPriority() __asm__("FUN_0929dbb0");
    int check(CGMapCollision *collision, int ignored, int isExact) __asm__("FUN_0929ddf2");
    void screenRect(CGMapNameRect *rect, CGMapNameDrawContext *context) __asm__("FUN_0929e5fc");

    void contain(CGMapNameContext *view, const SGMapNamePoint &position, unsigned short element, int globalLow, int globalHigh,
                 int priority, unsigned long long tile, CGMapStylePOI *style)
    {
        m_type = TypeContained;
        init(view, position, globalLow, globalHigh, element, priority, tile, style);
        m_flag1 = 1;
    }

protected:
    friend class CGMapNameIconContainer;
    friend class CGMapNameCollection;
    friend class CGMapNameManager;

    int isSameElement(const SGMapNameSource &source) const { return m_element == source.m_element && m_tile == source.m_tile; }
    void init(CGMapNameContext *view, const SGMapNamePoint &position, int globalLow, int globalHigh, unsigned short element, int priority,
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
    SGMapNameSize m_size;
    unsigned short m_element;
    unsigned long long m_tile;
    int m_globalLow;
    int m_globalHigh;
    CGMapNameTarget m_target;
    int m_drawMode;
    CGMapStylePOI *m_style;
    unsigned m_zoom;
    float m_faceScale;
    SGMapNameFaceAnchor m_faceAnchor;
};

#endif
