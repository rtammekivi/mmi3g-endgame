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

extern AtlasByteReader atlasByteReaders[] __asm__("d_09a5a07c");
extern AtlasIntReader atlasIntReaders[] __asm__("d_09a5a2cc");
extern AtlasIntReader atlasCoordinateReaders[] __asm__("d_09a5a3f4");
extern AtlasLongReader atlasLongReaders[] __asm__("d_09a5d300");
extern AtlasShortReader atlasShortReaders[] __asm__("d_09a5d7a0");
extern AtlasIndexReader atlasIndexReaders[] __asm__("d_09a5d1d8");
extern AtlasArrayReader atlasFloatArrayReaders[] __asm__("d_09a5d550");
extern AtlasArrayReader atlasByteArrayReaders[] __asm__("d_09a5d678");
extern AtlasArrayReader atlasShortArrayReaders[] __asm__("d_09a5d428");

template <typename Container, typename Element = Container>
struct SAtlasPointerData {
    const Container *m_container;
    const char *m_data;
};

template <typename Container, typename Element = Container>
class CAtlasPointer : public SAtlasPointerData<Container, Element> {
public:
    using SAtlasPointerData<Container, Element>::m_container;
    using SAtlasPointerData<Container, Element>::m_data;

    CAtlasPointer()
    {
        m_data = 0;
        m_container = 0;
    }
    CAtlasPointer(const CAtlasPointer &other) : SAtlasPointerData<Container, Element>(other) {}
    CAtlasPointer(const Container *container, const char *data)
    {
        m_container = container;
        m_data = data;
    }
    CAtlasPointer(const Container *container, int Container::*table, unsigned index)
    {
        const char *start = reinterpret_cast<const char *>(container);
        const char *data = start + reinterpret_cast<const int *>(start + container->*table)[index];
        m_container = container;
        m_data = data;
    }
    CAtlasPointer &operator=(const CAtlasPointer &other)
    {
        SAtlasPointerData<Container, Element>::operator=(other);
        return *this;
    }

    void assign(const Container *container, int Container::*table, unsigned index)
    {
        m_container = container;
        const char *start = reinterpret_cast<const char *>(m_container);
        m_data = start + reinterpret_cast<const int *>(start + m_container->*table)[index];
    }

    const char *field(const SAtlasField &field) const
    {
        return reinterpret_cast<const char *>(m_container) + field.m_offset;
    }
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
        const char *data = m_data + *reinterpret_cast<const int *>(m_data + array.m_dataOffset);
        return atlasIndexReaders[array.m_type](data, index,
                                               reinterpret_cast<const char *>(m_container) + array.m_offset);
    }
    unsigned readInt(SAtlasField Container::*description) const { return readInt(m_container->*description); }
    int readCoordinate(SAtlasField Container::*description) const { return readCoordinate(m_container->*description); }
    unsigned char readByte(SAtlasField Container::*description) const { return readByte(m_container->*description); }
    unsigned short readShort(SAtlasField Container::*description) const { return readShort(m_container->*description); }
    unsigned long long readLong(SAtlasField Container::*description) const
    {
        return readLong(m_container->*description);
    }
    void readArray(const char *data, unsigned stride, const AtlasArrayReader *readers, const SAtlasField &description,
                   unsigned count, void *target, int targetStride) const
    {
        readers[description.m_type](data, stride, description.m_width, field(description), count, target, targetStride);
    }
    template <typename Part> CAtlasPointer<Container, Part> getPart(int Container::*offset) const
    {
        return CAtlasPointer<Container, Part>(m_container, m_data + m_container->*offset);
    }
    template <typename Item> CAtlasPointer<Container, Item> getItem(const SAtlasArray &array, unsigned index) const
    {
        return CAtlasPointer<Container, Item>(m_container, getElement(array, index));
    }
    const char *getElement(const SAtlasArray &array, unsigned index) const
    {
        return m_data + *reinterpret_cast<const int *>(m_data + array.m_dataOffset) + index * array.m_stride;
    }
};

class CAtlasAccessorBase {
public:
    CAtlasAccessorBase();
    virtual ~CAtlasAccessorBase();

    int m_4;
};

#endif
