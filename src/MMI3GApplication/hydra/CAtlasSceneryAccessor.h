#ifndef CATLASSCENERYACCESSOR_H
#define CATLASSCENERYACCESSOR_H

#pragma interface

#include "CAtlasFields.h"

struct SAtlasSceneryContainerHeader;

class CSceneryAccessor : public CAtlasAccessorBase {
public:
    CSceneryAccessor();
    virtual ~CSceneryAccessor();
};

class CAtlasSceneryAccessor : public CSceneryAccessor {
public:
    CAtlasSceneryAccessor(const SAtlasSceneryContainerHeader &container);
    virtual ~CAtlasSceneryAccessor();
    static bool create(const SAtlasSceneryContainerHeader &container, int level, CAtlasSceneryAccessor *&accessor)
        __asm__("FUN_09247f68");

    const SAtlasSceneryContainerHeader *m_container;
    int m_level;
};

#endif
