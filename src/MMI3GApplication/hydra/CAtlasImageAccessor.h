#ifndef CATLASIMAGEACCESSOR_H
#define CATLASIMAGEACCESSOR_H

#pragma interface

#include "CAtlasFields.h"

typedef __SIZE_TYPE__ size_t;

struct SAtlasImageContainerHeader {
    int m_0[9];
    int m_pixelOffset;
    int m_40[98];
    int m_imageTable;
    int m_436[1];
    SAtlasField m_width;
    SAtlasField m_height;
    SAtlasField m_format;
    SAtlasField m_size;
    SAtlasField m_offset;
};

struct SAtlasImageHeader {
    unsigned short m_width;
    unsigned short m_height;
    unsigned m_format;
};

class CImageAccessor : public CAtlasAccessorBase {
public:
    CImageAccessor();
    virtual ~CImageAccessor();
};

class CAtlasImageAccessor : public CImageAccessor {
public:
    CAtlasImageAccessor(const SAtlasImageContainerHeader &container);
    virtual ~CAtlasImageAccessor();
    static bool create(const SAtlasImageContainerHeader &container, CAtlasImageAccessor *&accessor)
        __asm__("FUN_0924a380");
    void getHeader(unsigned index, SAtlasImageHeader &header) const __asm__("FUN_0924a430");
    void getData(unsigned index, void *data) const __asm__("FUN_0924a4dc");

    const SAtlasImageContainerHeader *m_container;
};

#endif
