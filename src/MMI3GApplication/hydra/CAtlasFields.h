#ifndef CATLASFIELDS_H
#define CATLASFIELDS_H

#pragma interface

#include "CGnTrace.h"

struct SAtlasField {
    int m_type;
    int m_width;
    int m_offset;
};

struct SAtlasArray {
    int m_dataOffset;
    SAtlasField m_count;
    unsigned m_stride;
};

struct SAtlasIndexArray {
    int m_dataOffset;
    SAtlasField m_count;
    int m_16;
    int m_type;
    int m_offset;
};

typedef int (*AtlasIntReader)(const char *data, int width, const char *field);
typedef unsigned char (*AtlasByteReader)(const char *data, int width, const char *field);
typedef unsigned short (*AtlasShortReader)(const char *data, int width, const char *field);
typedef unsigned long long (*AtlasLongReader)(const char *data, int width, const char *field);
typedef unsigned (*AtlasIndexReader)(const char *data, unsigned index, const char *field);
typedef void (*AtlasArrayReader)(const char *data, unsigned stride, int width, const char *field, unsigned count,
                                 void *target, int targetStride);

extern const AtlasByteReader atlasByteReaders[] __asm__("d_09a5a07c");
extern const AtlasIntReader atlasIntReaders[] __asm__("d_09a5a2cc");
extern const AtlasIntReader atlasCoordinateReaders[] __asm__("d_09a5a3f4");
extern const AtlasLongReader atlasLongReaders[] __asm__("d_09a5d300");
extern const AtlasShortReader atlasShortReaders[] __asm__("d_09a5d7a0");
extern const AtlasIndexReader atlasIndexReaders[] __asm__("d_09a5d1d8");
extern const AtlasArrayReader atlasFloatArrayReaders[] __asm__("d_09a5d550");
extern const AtlasArrayReader atlasByteArrayReaders[] __asm__("d_09a5d678");
extern const AtlasArrayReader atlasShortArrayReaders[] __asm__("d_09a5d428");

template <typename Container>
class CAtlasPointer {
public:
    CAtlasPointer() : m_container(0), m_data(0) {}
    CAtlasPointer(const Container *container, const char *data) : m_container(container), m_data(data) {}
    CAtlasPointer(const Container *container, int tableOffset, unsigned index) : m_container(container), m_data(0)
    {
        const char *start = reinterpret_cast<const char *>(container);
        m_data = start + reinterpret_cast<const int *>(start + tableOffset)[index];
    }

    const char *field(const SAtlasField &field) const { return reinterpret_cast<const char *>(m_container) + field.m_offset; }
    unsigned readInt(const SAtlasField &description) const
    {
        return atlasIntReaders[description.m_type](m_data, description.m_width, field(description));
    }
    int readCoordinate(const SAtlasField &description) const
    {
        return atlasCoordinateReaders[description.m_type](m_data, description.m_width, field(description));
    }
    unsigned char readByte(const SAtlasField &description) const
    {
        return atlasByteReaders[description.m_type](m_data, description.m_width, field(description));
    }
    unsigned short readShort(const SAtlasField &description) const
    {
        return atlasShortReaders[description.m_type](m_data, description.m_width, field(description));
    }
    unsigned long long readLong(const SAtlasField &description) const
    {
        return atlasLongReaders[description.m_type](m_data, description.m_width, field(description));
    }
    unsigned readIndex(const SAtlasIndexArray &array, unsigned index) const
    {
        return atlasIndexReaders[array.m_type](m_data + *reinterpret_cast<const int *>(m_data + array.m_dataOffset), index,
                                               reinterpret_cast<const char *>(m_container) + array.m_offset);
    }
    void readArray(const char *data, unsigned stride, const AtlasArrayReader *readers, const SAtlasField &description,
                   unsigned count, void *target, int targetStride) const
    {
        readers[description.m_type](data, stride, description.m_width, field(description), count, target, targetStride);
    }
    CAtlasPointer getPart(int offset) const { return CAtlasPointer(m_container, m_data + offset); }
    const char *getElement(const SAtlasArray &array, unsigned index) const
    {
        return m_data + *reinterpret_cast<const int *>(m_data + array.m_dataOffset) + array.m_stride * index;
    }
    CAtlasPointer getItem(const SAtlasArray &array, unsigned index) const
    {
        return CAtlasPointer(m_container, getElement(array, index));
    }

    const Container *m_container;
    const char *m_data;
};

class CAtlasAccessorBase {
public:
    CAtlasAccessorBase();
    virtual ~CAtlasAccessorBase();

    int m_4;
};

#endif
