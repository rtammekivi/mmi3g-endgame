/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _Znwj=0x0807e738 __udivdi3_i4=0x0804c428 _ZTV24CGTerrainAccessorFactory=0x099f0fe0 _ZN24CGTerrainAccessorFactory6createERK17SGSingleContainerPv=0x09245f20 */
#include "CGClientAccessorFactories.h"

struct CGTerrainContainer {
    int m_0;
    unsigned long long m_position;
    unsigned long long m_size;
};

class CGTerrainAccessor : public CGClientAccessor {
public:
    static bool create(const void *terrain, CGTerrainAccessor *&accessor) __asm__("FUN_09255aa0");

    const CGTerrainContainer *m_container;
};

extern const CGnTraceContext traceInitialize __asm__("d_099f1164");
extern const char s_terrainNotNull[] __asm__("s_099f1060");
extern const char s_noTerrain[] __asm__("s_099f1080");
extern const CGnTraceContext traceTerrainAccessor __asm__("d_099f1170");
extern const char s_factoryCreates[] __asm__("s_099f1110");
extern const char s_creationFailed[] __asm__("s_099f1148");

CGClientAccessor *CGTerrainAccessorFactory::create(const SGSingleContainer &container, void *memory)
{
    CGnTraceScope trace(&traceTerrainAccessor);
    if (container.m_type == ContainerTerrain) {
        CGTerrainAccessor *accessor;
        CGTerrainAccessor::create(static_cast<const char *>(memory) + container.m_offset, accessor);
        GN_TRACE(&traceTerrainAccessor, 64,
                 (s_factoryCreates, accessor->m_container->m_position / accessor->m_container->m_size));
        return accessor;
    }
    GN_TRACE(&traceTerrainAccessor, 64, (s_creationFailed));
    return 0;
}

void initializeTerrainClient(CGClient &client) __asm__("FUN_09245e98");
void initializeTerrainClient(CGClient &client)
{
    CGnTraceScope trace(&traceInitialize);
    CGTerrainAccessorFactory *factory = new CGTerrainAccessorFactory;
    if (factory)
        client.registerAccessorFactory(ContainerTerrain, factory);
    else
        GN_ASSERT(&traceInitialize, GnError, 50, s_terrainNotNull, (s_noTerrain));
}
