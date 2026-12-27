/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN14CGPathLocationC1Ev=0x08d30fc0 */
#include "CGMapViewerApp.h"

struct CGPathIndex {
    void set(int tile, int object, int index, int level)
    {
        m_tile = tile;
        m_object = object;
        m_index = index;
        m_level = level;
    }

    int m_tile;
    int m_object;
    int m_index;
    int m_level;
};

struct CGPathObjectKey {
    unsigned char type() const { return m_type; }

    CGPathIndex m_index;
    unsigned char m_type;
};

struct CGPathObject : CGPathObjectKey {
    int operator==(const CGPathObject &other) const __asm__("FUN_08d30dae");

    int m_offset;
};

CHBOutputStream &operator<<(CHBOutputStream &stream, const CGPathObjectKey &key) __asm__("FUN_08d30df8");
CHBInputStream &operator>>(CHBInputStream &stream, CGPathObjectKey &key) __asm__("FUN_08d30ea8");

int CGPathObject::operator==(const CGPathObject &other) const
{
    return other.m_type == m_type && other.m_index.m_tile == m_index.m_tile && other.m_index.m_object == m_index.m_object && other.m_index.m_index == m_index.m_index && other.m_index.m_level == m_index.m_level && m_offset == other.m_offset;
}

CHBOutputStream &operator<<(CHBOutputStream &stream, const CGPathObjectKey &key)
{
    unsigned char type = key.type();
    stream << type;
    CGPathIndex index;
    index.m_tile = key.m_index.m_tile;
    index.m_object = key.m_index.m_object;
    index.m_index = key.m_index.m_index;
    index.m_level = key.m_index.m_level;
    const int &object = index.m_object;
    stream << index.m_tile;
    stream << object;
    stream << index.m_index;
    stream << index.m_level;
    return stream;
}

CHBInputStream &operator>>(CHBInputStream &stream, CGPathObjectKey &key)
{
    unsigned char type;
    stream >> type;
    key.m_type = type;
    CGPathIndex index;
    stream >> index.m_tile;
    stream >> index.m_object;
    stream >> index.m_index;
    stream >> index.m_level;
    key.m_index.set(index.m_tile, index.m_object, index.m_index, index.m_level);
    return stream;
}

struct CGPathBlockKey : CGPathObjectKey {
    enum { OffsetMask = 0xffffff, KindMask = 0xff000000 };

    int m_offsetAndKind;
};

CHBInputStream &operator>>(CHBInputStream &stream, long &value) __asm__("FUN_08062310");
CHBInputStream &operator>>(CHBInputStream &stream, CGPathBlockKey &key) __asm__("FUN_08d30f1c");

static inline void setOffset(int &offsetAndKind, int offset)
{
    offsetAndKind = (offsetAndKind & CGPathBlockKey::KindMask) | (offset & CGPathBlockKey::OffsetMask);
}

CHBInputStream &operator>>(CHBInputStream &stream, CGPathBlockKey &key)
{
    stream >> static_cast<CGPathObjectKey &>(key);
    long offset;
    stream >> offset;
    setOffset(key.m_offsetAndKind, offset);
    return stream;
}

class CGPathLocationKey {
public:
    CGPathLocationKey() : m_type(238)
    {
        m_tile = 0;
        m_object = 0;
        m_index = 0;
        m_level = 0;
    }
    CGPathLocationKey &operator=(const CGPathLocationKey &other)
    {
        m_tile = other.m_tile;
        m_object = other.m_object;
        m_index = other.m_index;
        m_level = other.m_level;
        m_type = other.m_type;
        return *this;
    }

private:
    int m_tile;
    int m_object;
    int m_index;
    int m_level;
    unsigned char m_type;
};

class CGPathLocation {
public:
    CGPathLocation();
    CGPathLocation &operator=(const CGPathLocation &other) __asm__("FUN_08d31004");

private:
    CGPathLocationKey m_key;
    int m_offset;
    CGMapPosition m_point;
};

CGPathLocation::CGPathLocation() : m_key(), m_offset(-1), m_point(0.0, 0.0)
{
}

CGPathLocation &CGPathLocation::operator=(const CGPathLocation &other)
{
    if (this != &other) {
        m_key = other.m_key;
        m_offset = other.m_offset;
        m_point = other.m_point;
    }
    return *this;
}

struct CGPathSection {
    int m_id;
    CGPathObjectKey m_key;
    int m_first;
    int m_last;
    int m_start;
    int m_end;
};

CHBInputStream &operator>>(CHBInputStream &stream, CGPathSection &section) __asm__("FUN_08d30428");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CGPathSection &section) __asm__("FUN_08d304bc");

CHBInputStream &operator>>(CHBInputStream &stream, CGPathSection &section)
{
    unsigned char type;
    int tile;
    int object;
    int index;
    int level;
    stream >> type;
    stream >> tile;
    stream >> object;
    stream >> index;
    stream >> level;
    section.m_key.m_index.set(tile, object, index, level);
    section.m_key.m_type = type;
    readEnum(stream, section.m_first);
    readEnum(stream, section.m_last);
    readEnum(stream, section.m_start);
    readEnum(stream, section.m_end);
    return stream;
}

CHBOutputStream &operator<<(CHBOutputStream &stream, const CGPathSection &section)
{
    unsigned char type = section.m_key.type();
    stream << type;
    const CGPathIndex &source = section.m_key.m_index;
    int tile = source.m_tile;
    int object = source.m_object;
    int index = source.m_index;
    int level = source.m_level;
    stream << tile;
    stream << object;
    stream << index;
    stream << level;
    int first = section.m_first;
    writeEnum(stream, first);
    int last = section.m_last;
    writeEnum(stream, last);
    int start = section.m_start;
    writeEnum(stream, start);
    int end = section.m_end;
    writeEnum(stream, end);
    return stream;
}
