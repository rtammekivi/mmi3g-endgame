#ifndef CGSCENERYGEOMETRY_H
#define CGSCENERYGEOMETRY_H

#include "CHBSortedList.h"

struct CGSceneryNormal {
    CGSceneryNormal() {}

    int m_words[3];
};

struct CGSceneryVertex {
    CGSceneryVertex() {}

    int m_words[3];
};

struct CGSceneryTextureCoordinate {
    float m_u;
    float m_v;
};

template <> CHBList<CGSceneryTextureCoordinate>::CHBList();

struct CGSceneryLight {
    CGSceneryLight() {}

    int m_words[5];
};

struct CGSceneryPoint;

struct CGSceneryBox {
    CGSceneryBox() __asm__("FUN_093c6244");
    CGSceneryPoint size() const __asm__("FUN_093c6360");
    CGSceneryPoint centre() const __asm__("FUN_093c6324");
    CGSceneryPoint &minimum() { return reinterpret_cast<CGSceneryPoint &>(m_minimum); }
    CGSceneryPoint &maximum() { return reinterpret_cast<CGSceneryPoint &>(m_maximum); }
    const CGSceneryPoint &minimum() const { return reinterpret_cast<const CGSceneryPoint &>(m_minimum); }
    const CGSceneryPoint &maximum() const { return reinterpret_cast<const CGSceneryPoint &>(m_maximum); }
    void include(const CGSceneryPoint &point) __asm__("FUN_093c6288");
    void add(const CGSceneryBox &other) __asm__("FUN_093c62f4");

    float m_minimum[3];
    float m_maximum[3];
};

struct CGSceneryBuffer {
    CGSceneryBuffer() {}

    unsigned long long m_id;
    unsigned char m_level;
    unsigned char m_alternateLevel;
    CGSceneryBox m_box;
};

struct CGSceneryScreenPoint {
    CGSceneryScreenPoint() : m_x(0), m_y(0) {}
    CGSceneryScreenPoint(float x, float y) : m_x(x), m_y(y) {}
    float x() const { return m_x; }
    float y() const { return m_y; }
    CGSceneryScreenPoint operator-(const CGSceneryScreenPoint &other) const
    {
        return CGSceneryScreenPoint(m_x - other.m_x, m_y - other.m_y);
    }
    CGSceneryScreenPoint operator*(float factor) const
    {
        return CGSceneryScreenPoint(m_x * factor, m_y * factor);
    }
    CGSceneryScreenPoint(const CGSceneryScreenPoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    ~CGSceneryScreenPoint() {}
    CGSceneryScreenPoint &operator=(const CGSceneryScreenPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    float m_x;
    float m_y;
};

template <> const CGSceneryScreenPoint &CHBList<CGSceneryScreenPoint>::operator[](int index) const;

struct CGSceneryOutline {
    CGSceneryOutline();
    ~CGSceneryOutline() {}

    CHBList<CGSceneryScreenPoint> m_points;
    float m_height;
};

struct CGSceneryPoint {
    CGSceneryPoint() : m_x(0), m_y(0), m_z(0) {}
    CGSceneryPoint(float x, float y, float z) : m_x(x), m_y(y), m_z(z) {}
    float x() const { return m_x; }
    float y() const { return m_y; }
    float z() const { return m_z; }
    int isSame(const CGSceneryPoint &other, float tolerance) const __asm__("FUN_093c73d4");
    CGSceneryPoint operator+(const CGSceneryPoint &other) const __asm__("FUN_093c7390");
    CGSceneryPoint sum(const CGSceneryPoint &other) const __asm__("FUN_093c746c");
    CGSceneryPoint operator*(float factor) const __asm__("FUN_093c7548");
    float length() const __asm__("FUN_093c75c0");
    void set(float x, float y, float z)
    {
        m_x = x;
        m_y = y;
        m_z = z;
    }
    void setProduct(const CGSceneryPoint &point, const CGSceneryPoint &scale)
    {
        set(point.m_x * scale.m_x, point.m_y * scale.m_y, point.m_z * scale.m_z);
    }

    float m_x;
    float m_y;
    float m_z;
};

struct CGSceneryNamingHint {
    CGSceneryNamingHint();
    int isValid() const __asm__("FUN_093c555a");

    int m_name;
    int m_length;
};

struct CGSceneryObject {
    int m_0[3];
    CGSceneryPoint m_centre;
    CGSceneryPoint m_scaledCentre;
    CGSceneryBox m_box;
    float m_radius;
    float m_flatRadius;
    mutable float m_alpha;
    mutable int m_level;
    mutable float m_elevation;
    mutable CGSceneryNamingHint m_hint;
};

template <> const CGSceneryOutline &CHBList<CGSceneryOutline>::operator[](int index) const;

struct CGSceneryOutlines : CHBList<CGSceneryOutline> {
    CGSceneryOutlines();
    ~CGSceneryOutlines();
    CGSceneryOutlines &operator=(const CGSceneryOutlines &other) __asm__("FUN_0936c824");
};

struct CGSceneryBuilding {
    CGSceneryObject m_object;
    int m_type;
    CGSceneryOutlines m_outlines;
};

struct CScreenRect;

struct CGSceneryArea {
    CGSceneryArea();
    ~CGSceneryArea() {}
    CGSceneryArea &operator=(const CGSceneryArea &other) __asm__("FUN_080bbd40");
    CScreenRect intersect(const CScreenRect &other) const __asm__("FUN_08cfd3e4");

    int m_x;
    int m_y;
    int m_width;
    int m_height;
};

struct CGSceneryImage {
    CGSceneryImage() : m_x(0), m_y(0) {}
    int x() const { return m_x; }
    int y() const { return m_y; }

    int m_x;
    int m_y;
    CGSceneryArea m_area;
    int m_texture;
};

struct CGSceneryBufferPart {
    CGSceneryBufferPart();
    CGSceneryBufferPart(int offset, int size, int count);

    int m_words[3];
};

struct CGSceneryTextureId {
    unsigned m_layer;
    unsigned long long m_tile;
    unsigned m_index;
};

static inline void setColor(int &color, const int &other)
{
    color = other;
}

struct CGSceneryMaterial {
    CGSceneryMaterial();
    int isInvisible() const __asm__("FUN_0936b150");
    int compareColors(const CGSceneryMaterial &other) const __asm__("FUN_0936af00");
    int compare(const CGSceneryMaterial &other) const;
    bool operator>(const CGSceneryMaterial &other) const __asm__("FUN_0936af50");
    CGSceneryMaterial &operator=(const CGSceneryMaterial &other)
    {
        setColor(m_ambient, other.m_ambient);
        setColor(m_diffuse, other.m_diffuse);
        setColor(m_specular, other.m_specular);
        m_shininess = other.m_shininess;
        m_texture = other.m_texture;
        m_textureSlot = other.m_textureSlot;
        m_level = other.m_level;
        m_pass = other.m_pass;
        m_landUse = other.m_landUse;
        m_mode = other.m_mode;
        m_flags = other.m_flags;
        return *this;
    }

    int m_ambient;
    int m_diffuse;
    int m_specular;
    unsigned char m_shininess;
    CGSceneryTextureId m_texture;
    mutable int m_textureSlot;
    int m_level;
    int m_pass;
    int m_landUse;
    unsigned char m_mode;
    unsigned char m_flags;
};

struct CGSceneryRange {
    int m_first;
    int m_count;
};

struct CGSceneryRangeEntry {
    CGSceneryRangeEntry();
    CGSceneryRangeEntry(const CGSceneryRangeEntry &other);
    CGSceneryRangeEntry(const int &key, const CGSceneryRange &value);
    ~CGSceneryRangeEntry();
    CGSceneryRangeEntry &operator=(const CGSceneryRangeEntry &other);

    int m_key;
    CGSceneryRange m_value;
};

template <> const CGSceneryRangeEntry &CHBList<CGSceneryRangeEntry>::operator[](int index) const;
template <>
int CHBSortedList<CGSceneryRangeEntry, CHBCompareEntries<CGSceneryRangeEntry, CHBCompareKeys<int> > >::find(
    const CGSceneryRangeEntry &value) const;
template <>
int CHBSortedList<CGSceneryRangeEntry, CHBCompareEntries<CGSceneryRangeEntry, CHBCompareKeys<int> > >::insertSorted(
    const CGSceneryRangeEntry &value);

struct CGSceneryRangeMap
    : CHBSortedList<CGSceneryRangeEntry, CHBCompareEntries<CGSceneryRangeEntry, CHBCompareKeys<int> > > {
    CGSceneryRangeMap();
    ~CGSceneryRangeMap();
    int indexOf(const int &key) const { return find(CGSceneryRangeEntry(key, CGSceneryRange())); }
};

struct CGSceneryMesh {
    CGSceneryMaterial m_material;
    CHBList<CGSceneryNormal> m_normals;
    CHBList<CGSceneryTextureCoordinate> m_textureCoordinates;
    CHBList<CGSceneryVertex> m_vertices;
    CGSceneryRangeMap m_ranges;
};

typedef CHBMapEntry<CGSceneryMaterial, int> CGSceneryMaterialEntry;
template <> CGSceneryMaterialEntry &CGSceneryMaterialEntry::operator=(const CHBMapEntry &other);

#endif
