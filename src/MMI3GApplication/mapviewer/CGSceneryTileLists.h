#ifndef CGSCENERYTILELISTS_H
#define CGSCENERYTILELISTS_H

#pragma interface

#include "CGSceneryContainerPointer.h"
#include "CHBSortedList.h"

struct CGCompareTileIds {
    ~CGCompareTileIds() {}
    int operator()(const CGHydraTileId &a, const CGHydraTileId &b) const
    {
        if (a.m_layer > b.m_layer || (a.m_layer == b.m_layer && a.m_tile > b.m_tile))
            return -1;
        return isGreater(b, a) ? 1 : 0;
    }

private:
    bool isGreater(const CGHydraTileId &a, const CGHydraTileId &b) const
    {
        if (a.m_layer > b.m_layer || (a.m_layer == b.m_layer && a.m_tile > b.m_tile))
            return true;
        return false;
    }
};

struct CGCompareContainerPointers {
    int operator()(const CGSceneryContainerPointer<CGSceneryImageContainer> &a,
                   const CGSceneryContainerPointer<CGSceneryImageContainer> &b) const
    {
        CGSceneryImageContainer *first = a.m_container;
        CGSceneryImageContainer *second = b.m_container;
        int isInvalid = first == 0 || second == 0;
        if (!isInvalid) {
            if (second > first)
                return 1;
            if (first > second)
                return -1;
            return 0;
        }
        hbAssertFailed(475, s_CGSceneryData_cpp);
        return 0;
    }
};

bool isTileIdGreater(const CGSceneryContainerBase &a, const CGSceneryContainerBase &b) __asm__("FUN_08d129a8");

struct CGCompareContainerIds {
    int operator()(CGSceneryImageContainer *const &a, CGSceneryImageContainer *const &b) const
    {
        CGSceneryImageContainer *first = a;
        CGSceneryImageContainer *second = b;
        int isInvalid = first == 0 || second == 0;
        if (!isInvalid) {
            if (isTileIdGreater(*second, *first))
                return 1;
            if (isTileIdGreater(*first, *second))
                return -1;
            return 0;
        }
        hbAssertFailed(487, s_CGSceneryData_cpp);
        return 0;
    }
};

struct CScreenPoint {
    CScreenPoint() : m_x(0), m_y(0) {}
    CScreenPoint(int x, int y) : m_x(x), m_y(y) {}
    CScreenPoint(const CScreenPoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    ~CScreenPoint() {}
    int x() const { return m_x; }
    int y() const { return m_y; }
    CScreenPoint &operator+=(const CScreenPoint &other)
    {
        m_x += other.m_x;
        m_y += other.m_y;
        return *this;
    }
    CScreenPoint operator+(const CScreenPoint &other) const
    {
        return CScreenPoint(m_x + other.m_x, m_y + other.m_y);
    }
    CScreenPoint operator-(const CScreenPoint &other) const
    {
        return CScreenPoint(m_x - other.m_x, m_y - other.m_y);
    }
    float squaredLength() const
    {
        float x = m_x;
        float y = m_y;
        return x * x + y * y;
    }
    CScreenPoint &operator=(const CScreenPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    int m_x;
    int m_y;
};

struct CScreenSize {
    CScreenSize(int width, int height) : m_width(width), m_height(height) {}
    CScreenSize() {}
    ~CScreenSize() {}
    bool isEmpty() const { return m_width == 0 || m_height == 0; }
    int width() const { return m_width; }
    int height() const { return m_height; }
    CScreenSize &operator=(const CScreenSize &other)
    {
        m_width = other.m_width;
        m_height = other.m_height;
        return *this;
    }

    int m_width;
    int m_height;
};

struct CScreenRect {
    CScreenRect &unite(const CScreenRect &other) __asm__("FUN_08cf9dd0");
    CScreenRect &clip(const CScreenRect &other) __asm__("FUN_08d51ac0");
    CScreenRect &normalize() __asm__("FUN_080bc260");
    CScreenRect intersect(const CScreenRect &other) const __asm__("FUN_08cfd3e4");
    const CScreenPoint &origin() const { return m_origin; }
    const CScreenSize &size() const { return m_size; }
    bool isEmpty() const { return m_size.isEmpty(); }
    int x() const { return m_origin.x(); }
    int y() const { return m_origin.y(); }
    int right() const { return m_origin.x() + m_size.width(); }
    int bottom() const { return m_origin.y() + m_size.height(); }
    void setWidth(int width)
    {
        m_size.m_width = width;
        normalize();
    }
    void setHeight(int height)
    {
        CScreenSize &size = m_size;
        size.m_height = height;
        normalize();
    }

    CScreenRect(const CScreenPoint &origin, const CScreenSize &size) __asm__("FUN_080bc2a0");
    CScreenRect() __asm__("FUN_080bbd60");
    CScreenRect(const CScreenRect &other) __asm__("FUN_08121ba0");
    CScreenRect &operator=(const CScreenRect &other) __asm__("FUN_080bbd40");

    CScreenPoint m_origin;
    CScreenSize m_size;
};

struct CGSceneryRequest {
    CGSceneryRequest() : m_type(0) {}
    CGSceneryRequest(const CGHydraTileId &id, int type, const CScreenPoint &centre, const CScreenRect &bounds)
        : m_id(id), m_type(type), m_centre(centre), m_bounds(bounds)
    {
    }
    ~CGSceneryRequest() {}

    const CGHydraTileId &id() const { return m_id; }
    const CScreenPoint &centre() const { return m_centre; }
    int right() const { return m_bounds.x() + m_bounds.m_size.m_width; }
    int bottom() const { return m_bounds.y() + m_bounds.m_size.m_height; }
    const int &type() const { return m_type; }
    const CScreenRect &bounds() const { return m_bounds; }

    CGHydraTileId m_id;
    int m_type;
    CScreenPoint m_centre;
    CScreenRect m_bounds;
};

struct CGSceneryRequestList : CHBList<CGSceneryRequest> {
    int find(const CGSceneryRequest &request) const;
};

struct CGSceneryMapPoint {
    CGSceneryMapPoint() {}
    int longitude() const { return m_longitude; }
    int latitude() const { return m_latitude; }
    CGSceneryMapPoint(int longitude, int latitude) : m_longitude(longitude), m_latitude(latitude) {}

    int m_longitude;
    int m_latitude;
};

typedef CHBSortedList<CGHydraTileId, CGCompareTileIds> CGHydraTileIdList;
typedef CHBSortedList<CGSceneryContainerPointer<CGSceneryImageContainer>, CGCompareContainerPointers>
    CGSceneryImageContainerSet;
typedef CHBSortedList<CGSceneryImageContainer *, CGCompareContainerIds> CGSceneryImageContainerIndex;

struct CGSceneryTileCoverage {
    CGSceneryTileCoverage(int priority = 0);
    CGSceneryTileCoverage(const CGSceneryTileCoverage &other) : m_bounds(other.m_bounds), m_priority(other.m_priority)
    {
    }

    CScreenRect m_bounds;
    int m_priority;
};

struct CGSceneryTileImages {
    CGSceneryTileImages();
    ~CGSceneryTileImages();
    CGSceneryTileImages(const CGSceneryTileImages &other)
        : m_images(other.m_images), m_bounds(other.m_bounds), m_priority(other.m_priority)
    {
    }

    CGSceneryImageContainerSet m_images;
    CScreenRect m_bounds;
    int m_priority;
};

typedef CHBMapEntry<CGHydraTileId, CGSceneryTileCoverage> CGSceneryCoverageEntry;
typedef CHBSortedList<CGSceneryCoverageEntry, CHBCompareEntries<CGSceneryCoverageEntry, CGCompareTileIds> >
    CGSceneryCoverageMap;
typedef CHBMapEntry<CGHydraTileId, CGSceneryTileImages> CGSceneryImagesEntry;
typedef CHBSortedList<CGSceneryImagesEntry, CHBCompareEntries<CGSceneryImagesEntry, CGCompareTileIds> >
    CGSceneryImagesMap;

#endif
