/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZN20CMemCalcRoutePointerC1EP23CGrmPrepareMemCalcRoute=0x081fd4a0 _ZN20CMemCalcRoutePointerC1E22SMemCalcRouteReference=0x0820b0d8 _ZN20CMemCalcRoutePointerD1Ev=0x081fd4b0 _ZN20CReorderMemCalcRouteC1EPv=0x0820b0e8 _ZN19CGuidedMemCalcRouteC1EPv=0x0820b158 _ZN21CCorridorMemCalcRouteC1EPv=0x0820b238 _ZN19CSingleMemCalcRouteC1EPv=0x0820b1c8 */
#include "CMemCalcRoutePointer.h"

class CGrmPrepareMemCalcRoute {
private:
    int m_data[7];
};

class CReorderMemCalcRoute : public CGrmPrepareMemCalcRoute {
public:
    CReorderMemCalcRoute(void *pool);

private:
    int m_jobs[129];
};

class CGuidedMemCalcRoute : public CGrmPrepareMemCalcRoute {
public:
    CGuidedMemCalcRoute(void *pool);

private:
    int m_jobs[129];
};

class CCorridorMemCalcRoute : public CGrmPrepareMemCalcRoute {
public:
    CCorridorMemCalcRoute(void *pool);

private:
    int m_jobs[158];
};

class CSingleMemCalcRoute : public CGrmPrepareMemCalcRoute {
public:
    CSingleMemCalcRoute(void *pool);

private:
    int m_jobs[130];
};

CMemCalcRoutePointer CMemCalcRouteFactory::create(int isGuided, int isCorridor, int isReorder)
{
    if (isReorder)
        return CMemCalcRoutePointer(new CReorderMemCalcRoute(m_pool));
    if (isGuided)
        return CMemCalcRoutePointer(new CGuidedMemCalcRoute(m_pool));
    if (isCorridor)
        return CMemCalcRoutePointer(new CCorridorMemCalcRoute(m_pool));
    return CMemCalcRoutePointer(new CSingleMemCalcRoute(m_pool));
}
