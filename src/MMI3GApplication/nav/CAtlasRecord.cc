/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: _ZN10CAtlasRootD0Ev=0x08ca7dd4 _ZN10CAtlasRootD1Ev=0x08ca7db8 _ZN11CAtlasImageD0Ev=0x08ca7c98 _ZN11CAtlasImageD1Ev=0x08ca7c7c _ZN12CAtlasObjectC2Ev=0x08cdf6a4 _ZN12CAtlasObjectD2Ev=0x08cdf6c8 _ZN14CAtlasVidTableD0Ev=0x08ca7b68 _ZN14CAtlasVidTableD1Ev=0x08ca7b4c _ZN17CAtlasSoarTerrainD0Ev=0x08ca5898 _ZN17CAtlasSoarTerrainD1Ev=0x08ca587c _ZN9CAtlasMapD0Ev=0x08ca7d34 _ZN9CAtlasMapD1Ev=0x08ca7d18 _ZTV10CAtlasBase=0x0980adf0 _ZTV10CAtlasRoot=0x09819d68 _ZTV11CAtlasImage=0x09817050 _ZTV13CAtlasSurface=0x0980ae00 _ZTV14CAtlasVidTable=0x0981660c _ZTV17CAtlasSoarTerrain=0x098158f8 _ZTV9CAtlasMap=0x09817258 _ZdlPv=0x0807e414 memset=0x0804b7cc */
#include "CAtlasRecord.h"

CAtlasVidTable::~CAtlasVidTable()
{
    CGHydraScope scope;
}

int CAtlasVidTable::create(void *memory)
{
    CAtlasCreateTrace trace;
    new (memory) CAtlasVidTable;
    return 1;
}

int CAtlasBase::create(void *memory)
{
    CAtlasCreateTrace trace;
    new (memory) CAtlasBase;
    return 1;
}

CAtlasImage::~CAtlasImage()
{
}

CAtlasMap::~CAtlasMap()
{
}

CAtlasRoot::~CAtlasRoot()
{
}

int CAtlasSoarTerrain::create(void *memory)
{
    CAtlasCreateTrace trace;
    new (memory) CAtlasSoarTerrain;
    return 1;
}

int CAtlasSurface::create(void *memory)
{
    CAtlasCreateTrace trace;
    new (memory) CAtlasSurface;
    return 1;
}

int CAtlasImage::create(void *memory)
{
    CAtlasCreateTrace trace;
    new (memory) CAtlasImage;
    return 1;
}

int CAtlasMap::create(void *memory)
{
    CAtlasCreateTrace trace;
    new (memory) CAtlasMap;
    return 1;
}

int CAtlasRoot::create(void *memory)
{
    CAtlasCreateTrace trace;
    new (memory) CAtlasRoot;
    return 1;
}

CAtlasSoarTerrain::~CAtlasSoarTerrain()
{
}
