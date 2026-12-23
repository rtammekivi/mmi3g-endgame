#ifndef CATLASIMAGEACCESSOR_H
#define CATLASIMAGEACCESSOR_H

#pragma interface

#include "CAtlasFields.h"

struct SAtlasImageContainerHeader;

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

    const SAtlasImageContainerHeader *m_container;
};

#endif
