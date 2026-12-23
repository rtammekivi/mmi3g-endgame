#ifndef CGMAPNAMESTREETSIGN_H
#define CGMAPNAMESTREETSIGN_H

#pragma interface
#include "CGMapName.h"

class CGMapNameTexture {
public:
    CGMapNameTexture(int texture) __asm__("FUN_092afae4");

    int m_texture;
    unsigned short m_x;
    unsigned short m_y;
    unsigned short m_width;
    unsigned short m_height;
};

struct SGMapNameSection {
    int m_element;
    unsigned long long m_tile;
    SGMapNamePoint m_from;
    SGMapNamePoint m_to;
    SGMapNameSection *m_next;
};

class CGMapNameSectionFilter {
public:
    virtual void filter0();
    virtual void filter1();
    virtual void filter2();
    virtual void filter3();
    virtual void filter4();
    virtual void filter5();
    virtual void filter6();
    virtual int contains(unsigned long long tile);
};

class CGMapNameLineBase : public CGMapName {
public:
    void removeSections(CGMapNameSectionFilter *filter) __asm__("FUN_09294088");
    CGMapNameLineBase();
    virtual ~CGMapNameLineBase();
    virtual int indexOf(const SGMapNamePoint &from, const SGMapNamePoint &to) = 0;
    virtual int line19();

protected:
    void clearSections() __asm__("FUN_09294064");

    SGMapNameSection *m_sections;
    unsigned m_id;
};

struct SGMapStreetSign {
    SGMapStreetSign();

    SGMapNamePoint m_geoPosition;
    SGMapNamePoint m_position;
    SGMapNamePoint m_bufferPosition;
    SGMapStreetSign *m_next;
    unsigned long long m_tile;
    unsigned short m_element;
    unsigned short m_vertex;
    unsigned short m_layer;
    int m_isVisible;
    int m_isKept;
    union {
        void *m_image;
        SGMapNameFace *m_face;
    };
};

class CGMapSignShape {
public:
    virtual ~CGMapSignShape();
    virtual const unsigned *text();
    virtual const unsigned *number();
};

class CGMapSignStyle;

struct SGMapStreetSignSource {
    int m_0;
    unsigned m_id;
    int m_type;
    CGMapSignShape *m_shape;
    int m_16;
    CGMapSignStyle *m_style;
    unsigned short m_scale;
};

class CGMapNameStreetSign : public CGMapNameLineBase {
public:
    enum Mode { ModeImage, ModeFace, ModeNone };
    enum { MaxElementDistance = 7 };

    CGMapNameStreetSign(SGMapStreetSignSource &source);
    virtual ~CGMapNameStreetSign();
    virtual void addCollisions(CGMapCollision *collision) __asm__("FUN_0929251c");
    virtual void draw(CGMapNameDrawContext *context, int pass, int isAll, void *target);
    virtual void move(const SGMapNamePoint &offset) __asm__("FUN_092925a0");
    virtual void boundingRect(CGMapNameRect &rect, CGMapNameContext *view);
    virtual int overlaps(CGMapNameContext *context, const CGMapNameRect &rect) __asm__("FUN_0929293c");
    virtual void release(CGMapNameDrawContext *context);
    virtual void resetImages(CGMapNameDrawContext *context);
    virtual int releaseImages(CGMapNameContext *view, const SGMapNamePoint &offset, CGMapNameDrawContext *context, void *target, int mode) __asm__("FUN_09292198");
    virtual int indexOf(const SGMapNamePoint &from, const SGMapNamePoint &to) __asm__("FUN_092928f0");
    virtual int isSame(const SGMapStreetSignSource &source);
    int releaseUnusedImages(CGMapNameDrawContext *context, int pass) __asm__("FUN_09292284");
    void updateScale(CGMapNameContext *const view) __asm__("FUN_09291780");
    void removeSigns(CGMapNameDrawContext *context) __asm__("FUN_09291594");
    void discard(CGMapNameDrawContext *context, SGMapStreetSign *sign) __asm__("FUN_09292868");
    void removeDiscarded(CGMapNameDrawContext *context) __asm__("FUN_09292604");
    void removeWithoutImage() __asm__("FUN_09292138");
    void updateBounds() __asm__("FUN_09292d3c");

private:
    void removeFace(CGMapNameDrawContext *context, SGMapStreetSign *sign)
    {
        if (m_mode == ModeFace && sign->m_face && sign->m_face->m_face) {
            context->removeFace(sign->m_face->m_face);
            delete sign->m_face->m_face;
            delete sign->m_face;
            sign->m_face = 0;
        }
    }

    CGMapSignShape *m_shape;
    SGMapStreetSign *m_signs;
    unsigned short m_signCount;
    signed char m_variant;
    SGMapNameSize m_size;
    SGMapNamePoint m_anchor;
    unsigned short m_scaleLevel;
    int m_mode;
    CGMapNameTexture m_texture;
    float m_faceScale;
    SGMapNameFaceAnchor m_faceAnchor;
    unsigned short m_rotation;
    CGMapSignStyle *m_style;
    CGMapNameRect m_bounds;
};

#endif
