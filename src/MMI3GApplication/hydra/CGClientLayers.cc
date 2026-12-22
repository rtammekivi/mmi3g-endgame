/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN13CHBStringListC1Ev=0x080642b0 _ZN13CHBStringListD1Ev=0x0804d4b0 _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 _ZN13CGClientLayerC2Ev=0x08c87218 _ZN13CGClientLayerD2Ev=0x08c8722c _ZN13CGClientLayerD0Ev=0x08c87254 _ZN13CGClientLayer7destroyEv=0x08c87274 _ZTV13CGClientLayer=0x0980a690 _ZTV17CGClientTileLayer=0x09809dd0 _ZN17CGClientTileLayerC1Ev=0x08c86788 _ZN17CGClientTileLayerC2Ev=0x08c867e0 _ZN17CGClientTileLayerD0Ev=0x08c86838 _ZN17CGClientTileLayerD1Ev=0x08c8690c _ZN17CGClientTileLayerD2Ev=0x08c869d8 _ZTV20CGClientSurfaceLayer=0x09809f58 _ZN20CGClientSurfaceLayerC1Ev=0x08c86c14 _ZTV24CGClientSoarTerrainLayer=0x0980a120 _ZN24CGClientSoarTerrainLayerC1Ev=0x08c86d04 _ZN24CGClientSoarTerrainLayerD0Ev=0x08c86d78 _ZTV20CGClientSceneryLayer=0x0980a310 _ZN20CGClientSceneryLayerC1Ev=0x08c86f24 _ZTV22CGClientRouteTileLayer=0x0980a4ac _ZN22CGClientRouteTileLayerC1Ev=0x08c87018 _ZTV18CGClientImageLayer=0x0980a6bc _ZN18CGClientImageLayerC1Ev=0x08c872bc _ZN18CGClientImageLayerD0Ev=0x08c872f8 _ZN18CGClientImageLayerD1Ev=0x08c872dc */
#include "CGClientLayers.h"

extern const CGnTraceContext traceTileCreate __asm__("d_09809f4c");
extern const char s_tileNotNull[] __asm__("s_09809f18");
extern const char s_noTile[] __asm__("s_09809f2c");
extern const CGnTraceContext traceSurfaceCreate __asm__("d_0980a114");
extern const char s_surfaceNotNull[] __asm__("s_0980a0d8");
extern const char s_noSurface[] __asm__("s_0980a0f0");
extern const CGnTraceContext traceSoarTerrainCreate __asm__("d_0980a304");
extern const char s_soarTerrainNotNull[] __asm__("s_0980a274");
extern const char s_noSoarTerrain[] __asm__("s_0980a290");
extern const CGnTraceContext traceSceneryCreate __asm__("d_0980a4a0");
extern const char s_sceneryNotNull[] __asm__("s_0980a464");
extern const char s_noScenery[] __asm__("s_0980a47c");
extern const char s_routeTileNotNull[] __asm__("s_0980a644");
extern const CGnTraceContext traceImageCreate __asm__("d_0980a830");
extern const char s_imageNotNull[] __asm__("s_0980a7c0");
extern const char s_noImage[] __asm__("s_0980a7d4");

CGClientTileLayer::CGClientTileLayer() : m_tileType(0), m_minimumScale(0), m_maximumScale(0), m_36(0)
{
    CGnTraceNull trace;
    m_bounding.m_left = 0;
    m_bounding.m_top = 0;
    m_bounding.m_right = 0;
    m_bounding.m_bottom = 0;
}

CGClientTileLayer::~CGClientTileLayer()
{
    CGnTraceNull trace;
    m_tileType = 0;
    m_bounding.m_left = 0;
    m_bounding.m_top = 0;
    m_bounding.m_right = 0;
    m_bounding.m_bottom = 0;
    m_minimumScale = 0;
    m_maximumScale = 0;
    m_36 = 0;
    m_40.clear();
    m_56.clear();
    m_72.clear();
    m_88.clear();
}

bool CGClientTileLayer::create(const SGLayer &info, CGClientTileLayer *&layer)
{
    CGnTraceScope trace(&traceTileCreate);
    layer = new CGClientTileLayer;
    if (!layer) {
        GN_ASSERT(&traceTileCreate, GnError, 87, s_tileNotNull, (s_noTile));
        return false;
    }
    layer->m_handle = info.m_handle;
    layer->m_tileType = info.m_tileType;
    layer->m_bounding = info.m_tileBounding;
    layer->m_minimumScale = info.m_tileMinimumScale;
    layer->m_maximumScale = info.m_tileMaximumScale;
    layer->m_36 = info.m_36;
    layer->m_40 = info.m_72;
    layer->m_56 = info.m_56;
    layer->m_72 = info.m_40;
    layer->m_88 = info.m_88;
    return true;
}

CGClientBounds CGClientSurfaceLayer::bounding() const
{
    CGnTraceNull trace;
    return m_bounding;
}

CGClientSurfaceLayer::CGClientSurfaceLayer() : m_level(0)
{
}

bool CGClientSurfaceLayer::create(const SGLayer &info, CGClientSurfaceLayer *&layer)
{
    CGnTraceScope trace(&traceSurfaceCreate);
    layer = new CGClientSurfaceLayer;
    if (!layer) {
        GN_ASSERT(&traceSurfaceCreate, GnError, 65, s_surfaceNotNull, (s_noSurface));
        return false;
    }
    layer->m_handle = info.m_handle;
    layer->m_level = info.m_level;
    layer->m_bounding = (const CGClientBounds &)info.m_surfaceBounding;
    return true;
}

CGClientSoarTerrainLayer::CGClientSoarTerrainLayer() : m_valid(0), m_36(0.0), m_depth(0), m_48(0), m_52(2)
{
    CGnTraceNull trace;
}

CGClientSoarTerrainLayer::~CGClientSoarTerrainLayer()
{
    CGnTraceNull trace;
}

bool CGClientSoarTerrainLayer::create(const SGLayer &info, CGClientSoarTerrainLayer *&layer)
{
    CGnTraceScope trace(&traceSoarTerrainCreate);
    layer = new CGClientSoarTerrainLayer;
    if (!layer) {
        GN_ASSERT(&traceSoarTerrainCreate, GnError, 66, s_soarTerrainNotNull, (s_noSoarTerrain));
        return false;
    }
    layer->m_handle = info.m_handle;
    layer->m_bounding = (const CGClientBounds &)info.m_soarBounding;
    layer->m_28 = (const CGClientPoint &)info.m_soarOriginX;
    layer->m_36 = info.m_284;
    layer->m_depth = info.m_depth;
    layer->m_48 = info.m_296;
    layer->m_52 = info.m_300;
    if (info.m_soarValid)
        layer->m_valid = 1;
    else
        layer->m_valid = 0;
    return true;
}

CGClientSceneryLayer::CGClientSceneryLayer()
{
    CGnTraceNull trace;
    m_lods = 0;
    m_bounding.clear();
}

bool CGClientSceneryLayer::create(const SGLayer &info, CGClientSceneryLayer *&layer)
{
    CGnTraceScope trace(&traceSceneryCreate);
    layer = new CGClientSceneryLayer;
    if (!layer) {
        GN_ASSERT(&traceSceneryCreate, GnError, 66, s_sceneryNotNull, (s_noScenery));
        return false;
    }
    layer->m_handle = info.m_handle;
    layer->m_lods = info.m_lods;
    layer->m_bounding = (const CGSceneryBounds &)info.m_sceneryBounding;
    return true;
}

extern const CGnTraceContext traceRouteTileCreate __asm__("d_0980a684");
extern const char s_noRouteTile[] __asm__("s_0980a65c");
CGClientRouteTileLayer::CGClientRouteTileLayer() : m_routeType(0), m_128(0), m_stamp(-1)
{
    CGnTraceNull trace;
}

bool CGClientRouteTileLayer::create(const SGLayer &info, CGClientRouteTileLayer *&layer)
{
    CGnTraceScope trace(&traceRouteTileCreate);
    layer = new CGClientRouteTileLayer;
    if (!layer) {
        GN_ASSERT(&traceRouteTileCreate, GnError, 69, s_routeTileNotNull, (s_noRouteTile));
        return false;
    }
    layer->m_handle = info.m_handle;
    const CGTileLayer &tile = info.m_routeTile;
    layer->m_tileType = tile.m_0;
    layer->m_bounding = tile.m_bounding;
    layer->m_minimumScale = tile.m_minimumScale;
    layer->m_maximumScale = tile.m_maximumScale;
    layer->m_36 = tile.m_1c;
    layer->m_40 = info.m_72;
    layer->m_56 = info.m_56;
    layer->m_72 = info.m_40;
    layer->m_88 = info.m_88;
    layer->m_routeType = info.m_routeType;
    layer->m_routeKey.set(info.m_routeKeyA, info.m_routeKeyB, info.m_routeKeyC, info.m_routeKeyD);
    layer->m_routeKey.m_index = info.m_routeIndex;
    layer->m_128 = info.m_224;
    layer->m_stamp = info.m_stamp;
    return true;
}

CGClientLayer::CGClientLayer() : m_handle(0)
{
    CGnTraceNull trace;
}

CGClientLayer::~CGClientLayer()
{
    CGnTraceNull trace;
    m_handle = 0;
}

void CGClientLayer::destroy()
{
    CGnTraceNull trace;
    delete this;
}

CGClientImageLayer::CGClientImageLayer()
{
    CGnTraceNull trace;
}

CGClientImageLayer::~CGClientImageLayer()
{
    CGnTraceNull trace;
}

bool CGClientImageLayer::create(const SGLayer &info, CGClientImageLayer *&layer)
{
    CGnTraceScope trace(&traceImageCreate);
    layer = new CGClientImageLayer;
    if (!layer) {
        GN_ASSERT(&traceImageCreate, GnError, 59, s_imageNotNull, (s_noImage));
        return false;
    }
    layer->m_handle = info.m_handle;
    return true;
}
