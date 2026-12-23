/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _Znwj=0x0807e738 _ZTV29CGAtlasSceneryAccessorFactory=0x099f0678 _ZN29CGAtlasSceneryAccessorFactory6createERK17SGSingleContainerPv=0x09245798 _ZTV27CGAtlasImageAccessorFactory=0x099f06b4 _ZN27CGAtlasImageAccessorFactory6createERK17SGSingleContainerPv=0x09245930 _ZTV29CGAtlasSurfaceAccessorFactory=0x099f068c _ZN29CGAtlasSurfaceAccessorFactory6createERK17SGSingleContainerPv=0x0924580c _ZTV33CGAtlasSoarTerrainAccessorFactory=0x099f06a0 */
#include "CGClientAccessorFactories.h"

class CAtlasSceneryIterator : public CGClientAccessor {
public:
    static bool create(const void *content, unsigned level, CAtlasSceneryIterator *&accessor) __asm__("FUN_09247f68");
};

class CAtlasSurfaceAccessor : public CGClientAccessor {
public:
    static bool create(const void *content, CAtlasSurfaceAccessor *&accessor) __asm__("FUN_092471b4");
};

class CAtlasImageAccessor : public CGClientAccessor {
public:
    static bool create(const void *content, CAtlasImageAccessor *&accessor) __asm__("FUN_0924a380");
};

extern const CGnTraceContext traceInitialize __asm__("d_099f0bc4");
extern const char s_sceneryNotNull[] __asm__("s_099f099c");
extern const char s_noScenery[] __asm__("s_099f09c0");
extern const char s_imageNotNull[] __asm__("s_099f0a24");
extern const char s_noImage[] __asm__("s_099f09f4");
extern const char s_surfaceNotNull[] __asm__("s_099f0a7c");
extern const char s_noSurface[] __asm__("s_099f0a48");
extern const char s_soarTerrainNotNull[] __asm__("s_099f0ad8");
extern const char s_noSoarTerrain[] __asm__("s_099f0aa0");
extern const CGnTraceContext traceSceneryAccessor __asm__("d_099f0bd0");
extern const CGnTraceContext traceSurfaceAccessor __asm__("d_099f0bdc");
extern const CGnTraceContext traceImageAccessor __asm__("d_099f0bf4");
extern const char s_creationFailed[] __asm__("s_099f0b28");

CGClientAccessor *CGAtlasSceneryAccessorFactory::create(const SGSingleContainer &container, void *memory)
{
    CGnTraceScope trace(&traceSceneryAccessor);
    if (container.m_type == ContainerAtlasScenery) {
        CAtlasSceneryIterator *accessor;
        CAtlasSceneryIterator::create(static_cast<const char *>(memory) + container.m_offset, container.m_layer, accessor);
        return accessor;
    }
    GN_TRACE(&traceSceneryAccessor, 64, (s_creationFailed));
    return 0;
}

CGClientAccessor *CGAtlasImageAccessorFactory::create(const SGSingleContainer &container, void *memory)
{
    CGnTraceScope trace(&traceImageAccessor);
    if (container.m_type == ContainerAtlasImage) {
        CAtlasImageAccessor *accessor;
        CAtlasImageAccessor::create(static_cast<const char *>(memory) + container.m_offset, accessor);
        return accessor;
    }
    GN_TRACE(&traceImageAccessor, 64, (s_creationFailed));
    return 0;
}

CGClientAccessor *CGAtlasSurfaceAccessorFactory::create(const SGSingleContainer &container, void *memory)
{
    CGnTraceScope trace(&traceSurfaceAccessor);
    if (container.m_type == ContainerAtlasSurface) {
        CAtlasSurfaceAccessor *accessor;
        CAtlasSurfaceAccessor::create(static_cast<const char *>(memory) + container.m_offset, accessor);
        return accessor;
    }
    GN_TRACE(&traceSurfaceAccessor, 64, (s_creationFailed));
    return 0;
}

void initializeAtlasClient(CGClient &client) __asm__("FUN_09245600");
void initializeAtlasClient(CGClient &client)
{
    CGnTraceScope trace(&traceInitialize);
    CGAtlasSceneryAccessorFactory *sceneryFactory = new CGAtlasSceneryAccessorFactory;
    if (sceneryFactory)
        client.registerAccessorFactory(ContainerAtlasScenery, sceneryFactory);
    else
        GN_ASSERT(&traceInitialize, GnError, 114, s_sceneryNotNull, (s_noScenery));
    CGAtlasImageAccessorFactory *imageFactory = new CGAtlasImageAccessorFactory;
    if (imageFactory)
        client.registerAccessorFactory(ContainerAtlasImage, imageFactory);
    else
        GN_ASSERT(&traceInitialize, GnError, 131, s_imageNotNull, (s_noImage));
    CGAtlasSurfaceAccessorFactory *surfaceFactory = new CGAtlasSurfaceAccessorFactory;
    if (surfaceFactory)
        client.registerAccessorFactory(ContainerAtlasSurface, surfaceFactory);
    else
        GN_ASSERT(&traceInitialize, GnError, 148, s_surfaceNotNull, (s_noSurface));
    CGAtlasSoarTerrainAccessorFactory *soarTerrainFactory = new CGAtlasSoarTerrainAccessorFactory;
    if (soarTerrainFactory)
        client.registerAccessorFactory(ContainerAtlasSoarTerrain, soarTerrainFactory);
    else
        GN_ASSERT(&traceInitialize, GnError, 165, s_soarTerrainNotNull, (s_noSoarTerrain));
}
