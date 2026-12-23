#ifndef CGMAPSTYLETMCMARKER_H
#define CGMAPSTYLETMCMARKER_H

#pragma interface
#include "CGMapStylePoint.h"
#include "CGPathStepperLinear.h"
#include "CShortPoint.h"
#include "CGMapStyleTMCMarkerLists.h"

template <> const CGMapTmcMarkerEntry &CHBList<CGMapTmcMarkerEntry>::operator[](int index) const;
template <> int CGMapTmcMarkerList::find(const CGMapTmcMarkerEntry &value) const;
template <> int CGMapTmcMarkerList::insertSorted(const CGMapTmcMarkerEntry &value);
template <> CHBList<CShortPoint>::CHBList(const CHBList &other);
template <> CHBList<CShortPoint>::~CHBList();
template <> CShortPoint &CHBList<CShortPoint>::operator[](int index);
template <> void CHBList<CShortPoint>::reserve(int capacity);
template <> void CHBList<CShortPoint>::insert(int index, int count, const CShortPoint *values);

class CGMapLayerColor {
public:
    CGMapLayerColor(unsigned value);

    union {
        unsigned m_value;
        struct {
            unsigned char m_red;
            unsigned char m_green;
            unsigned char m_blue;
            unsigned char m_alpha;
        } m_channels;
    };
};

struct CGMapLineLayer {
    int m_pattern;
    int m_width;
    CGMapLayerColor m_colors[2];
    int m_16;
    int m_20;
    CGFloatValue m_offset;
    int m_28;
};

class CGMapPrimitiveSize {
public:
    CGMapPrimitiveSize(const CGMapPrimitiveSize &other);
    ~CGMapPrimitiveSize();

    signed char m_width;
    signed char m_height;
};

struct CGMapPrimitiveLayer {
    CGMapLayerColor m_color;
    CGMapLayerColor m_outlineColor;
    CHBList<CShortPoint> m_points;
    int m_type;
    short m_raster;
    CGMapPrimitiveSize m_size;
};

struct CGMapLineAppearance {
    CGMapLineAppearance();

    CGMapLineLayer m_base;
    CGMapLineLayer m_line;
    CGMapLineLayer m_overlay;
    CGMapPrimitiveLayer m_primitives[2];
    int m_160;
    unsigned m_164;
};

class CGMapLineTextures {
public:
    virtual void texture0() = 0;
    virtual void texture1() = 0;
    virtual int create(const CGMapLineAppearance &appearance) = 0;
    virtual void texture3() = 0;
    virtual void release(int texture) = 0;
};

class CGMapTmcMarkerTextures : public CGMapTmcMarkerList {
public:
    CGMapTmcMarkerTextures();
    ~CGMapTmcMarkerTextures();
    int indexOf(const SGMapTmcMarkerKey &key) const { return find(CGMapTmcMarkerEntry(key, 0)); }
};

struct SGMapStyleTmcMarker {
    int m_width;
    unsigned m_lineColor;
    int m_primitiveType;
    unsigned m_color;
    unsigned m_outlineColor;
    int m_raster;
    int m_primitiveWidth;
    int m_primitiveHeight;
    int m_points;
};

struct SGMapStyleTmcMarkerEntry {
    unsigned m_from;
    unsigned m_to;
    SGMapStyleTmcMarker m_marker;
};

class CGMapStyleTMCMarker : public CGMapStyle {
public:
    CGMapStyleTMCMarker(CGMapPointContext *context, unsigned name);
    virtual ~CGMapStyleTMCMarker();

    void update(int isStyleChanged, int isScaleChanged, int isForced) __asm__("FUN_09279770");
    int texture(int isLeft, int length) __asm__("FUN_092794e4");

private:
    CGMapLineAppearance endAppearance(int isLeft) __asm__("FUN_09278cdc");
    CGMapLineAppearance appearance(int isLeft, int length) __asm__("FUN_09278a4c");

    unsigned m_entryCount;
    const SGMapStyleTmcMarkerEntry *m_entries;
    const SGMapStyleTmcMarker *m_marker;
    CGMapLineAppearance m_appearance;
    unsigned m_name;
    CGMapTmcMarkerTextures m_textures;
    int m_rightEnd;
    int m_leftEnd;
    int m_isAlignedOnRoad;
};

#endif
