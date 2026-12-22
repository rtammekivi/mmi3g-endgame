/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CGMapViewerApp.h"

struct CGMapTileObject {
    int m_tile;
    int m_object;
};

struct CGMapViewTarget {
    int operator==(const CGMapViewTarget &other) const __asm__("FUN_08d310bc");
    CGMapViewTarget &operator=(const CGMapViewTarget &other) __asm__("FUN_08d31104");

    CGMapTileObject m_object;
    int m_category;
    unsigned short m_layer;
    CGMapPoint m_offset;
    int m_kind;
    int m_reserved;
};

struct CGMapObjectReference {
    int operator==(const CGMapObjectReference &other) const __asm__("FUN_08d31294");

    int m_type;
    int m_tile;
    unsigned m_index;
    unsigned short m_layer;
};

int isSameObject(const CGMapViewTarget &left, const CGMapViewTarget &right) __asm__("FUN_08d31098");
int isSamePosition(const CGMapViewTarget &left, const CGMapViewTarget &right) __asm__("FUN_08d31076");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CGMapViewTarget &target) __asm__("FUN_08d31140");
CHBInputStream &operator>>(CHBInputStream &stream, CGMapViewTarget &target) __asm__("FUN_08d311e8");
CHBInputStream &operator>>(CHBInputStream &stream, CGMapObjectReference &reference) __asm__("FUN_08d3131c");

int CGMapViewTarget::operator==(const CGMapViewTarget &other) const
{
    return m_kind == other.m_kind && (m_kind == 0 ? isSameObject(*this, other) : isSamePosition(*this, other));
}

CGMapViewTarget &CGMapViewTarget::operator=(const CGMapViewTarget &other)
{
    if (&other != this) {
        unsigned short &target = m_layer;
        const unsigned short &layer = other.m_layer;
        m_object = other.m_object;
        m_kind = other.m_kind;
        m_category = other.m_category;
        target = layer;
        m_offset = other.m_offset;
        m_reserved = other.m_reserved;
    }
    return *this;
}

CHBOutputStream &operator<<(CHBOutputStream &stream, const CGMapViewTarget &target)
{
    int kind = target.m_kind;
    stream << kind;
    if (target.m_kind == 0) {
        stream << target.m_object.m_tile;
        stream << target.m_object.m_object;
    } else {
        stream << target.m_object.m_tile;
        stream << target.m_object.m_object;
    }
    int category = target.m_category;
    writeEnum(stream, category);
    stream << target.m_layer;
    int x = target.m_offset.x();
    writeEnum(stream, x);
    int y = target.m_offset.y();
    writeEnum(stream, y);
    return stream;
}

CHBInputStream &operator>>(CHBInputStream &stream, CGMapViewTarget &target)
{
    int value = 0;
    int x = 0;
    int y = 0;
    readEnum(stream, value);
    target.m_kind = value;
    if (value == 0) {
        stream >> target.m_object.m_tile;
        stream >> target.m_object.m_object;
    } else {
        stream >> target.m_object.m_tile;
        stream >> target.m_object.m_object;
    }
    readEnum(stream, value);
    stream >> target.m_layer;
    readEnum(stream, x);
    readEnum(stream, y);
    target.m_category = value;
    CGMapPoint &offset = target.m_offset;
    target.m_offset.m_x = x;
    offset.m_y = y;
    return stream;
}

int CGMapObjectReference::operator==(const CGMapObjectReference &other) const
{
    return m_type == other.m_type && m_tile == other.m_tile && m_index == other.m_index && m_layer == other.m_layer;
}

CHBInputStream &operator>>(CHBInputStream &stream, CGMapObjectReference &reference)
{
    readEnum(stream, reference.m_type);
    readEnum(stream, reference.m_tile);
    int index = 0;
    stream >> index;
    reference.m_index = index;
    stream >> reference.m_layer;
    return stream;
}
