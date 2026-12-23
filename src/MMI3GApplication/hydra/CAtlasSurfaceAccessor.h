#ifndef CATLASSURFACEACCESSOR_H
#define CATLASSURFACEACCESSOR_H

#pragma interface

#include "CAtlasFields.h"

struct SAtlasSurfaceKey {
    int m_0[4];
};

struct SAtlasSurfaceContainerHeader {
    int m_0[2];
    SAtlasSurfaceKey m_key;
    unsigned m_level;
};

class CSurfaceAccessor : public CAtlasAccessorBase {
public:
    CSurfaceAccessor();
    virtual ~CSurfaceAccessor();
};

class CAtlasSurfaceAccessor : public CSurfaceAccessor {
public:
    CAtlasSurfaceAccessor(const SAtlasSurfaceContainerHeader &container);
    virtual ~CAtlasSurfaceAccessor();
    static bool create(const SAtlasSurfaceContainerHeader &container, CAtlasSurfaceAccessor *&accessor)
        __asm__("FUN_092471b4");
    void getLevel(void *level) const __asm__("FUN_092472c0");
    void getKey(void *key) const __asm__("FUN_09247308");

    const SAtlasSurfaceContainerHeader *m_container;
};

#endif
