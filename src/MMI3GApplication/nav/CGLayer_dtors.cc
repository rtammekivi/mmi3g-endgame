/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN7CGLayerD2Ev=0x08c8722c _ZN14CGSceneryLayerD1Ev=0x08c86ef4 _ZN14CGSceneryLayerD0Ev=0x08c86eb4 _ZTV14CGSceneryLayer=0x0980a310 _ZN16CGRouteLayerBaseD2Ev=0x08c869d8 _ZN16CGRouteTileLayerD1Ev=0x08c8705c _ZN16CGRouteTileLayerD0Ev=0x08c87090 _ZTV16CGRouteTileLayer=0x0980a4ac _ZdlPv=0x0807e414 */
#pragma interface
#include "CGHydraScope.h"

class CGLayer {
public:
    virtual ~CGLayer();

private:
    int m_handle;
};

struct SGRange {
    void clear()
    {
        m_begin = 0;
        m_end = 0;
    }

    int m_begin;
    int m_end;
};

struct SGLevelRange {
    void clear()
    {
        m_tiles.clear();
        m_levels.clear();
    }

    SGRange m_tiles;
    SGRange m_levels;
};

class CGSceneryLayer : public CGLayer {
public:
    virtual ~CGSceneryLayer();

private:
    SGLevelRange m_range;
    int m_data;
};

class CGRouteLayerBase {
public:
    virtual ~CGRouteLayerBase();

private:
    char m_layer[100];
};

class CGRouteTileLayer : public CGRouteLayerBase {
public:
    virtual ~CGRouteTileLayer();

private:
    int m_route;
    char m_style[20];
    int m_level;
    long long m_container;
};

CGSceneryLayer::~CGSceneryLayer()
{
    CGHydraScope scope;
    m_data = 0;
    m_range.clear();
}

CGRouteTileLayer::~CGRouteTileLayer()
{
    CGHydraScope scope;
    m_route = 0;
    m_level = 0;
    m_container = -1;
}
