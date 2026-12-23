#ifndef CSOARTERRAINACCESSOR_H
#define CSOARTERRAINACCESSOR_H

#pragma interface

#include "CSoarTerrain.h"
#include "CTileElementAccessor.h"

typedef CFileRange CSoarTerrainContent;

class CSoarTerrainAccessor : public CTileElementAccessor {
public:
    explicit CSoarTerrainAccessor(const CSoarTerrainContent &content);
    virtual ~CSoarTerrainAccessor();
    static Bool create(const CSoarTerrainContent &content, CSoarTerrainAccessor *&accessor) __asm__("FUN_09255aa0");

private:
    const CSoarTerrainContent &m_content;
};

#endif
