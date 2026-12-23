#ifndef CATLASSOARTERRAINACCESSOR_H
#define CATLASSOARTERRAINACCESSOR_H

#pragma interface

#include "CAtlasFields.h"

struct SAtlasSoarTerrainContainer {
    int m_0[140];
    int m_format;
};

class CAtlasSoarTerrainAccessor : public CAtlasAccessorBase {
public:
    CAtlasSoarTerrainAccessor(const SAtlasSoarTerrainContainer &container, unsigned long long baseIndex,
                              unsigned indexAmount, unsigned long long handle);
    virtual ~CAtlasSoarTerrainAccessor();
    static bool create(const SAtlasSoarTerrainContainer &container, unsigned long long baseIndex, unsigned indexAmount,
                       unsigned long long handle, CAtlasSoarTerrainAccessor *&accessor) __asm__("FUN_0924704c");

    const SAtlasSoarTerrainContainer *m_container;
    unsigned long long m_baseIndex;
    unsigned m_indexAmount;
    unsigned long long m_handle;
};

#endif
