/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __udivdi3_i4=0x0804c428 _ZN33CGAtlasSoarTerrainAccessorFactory6createERK17SGSingleContainerPv=0x0924587c */
#include "CGClientAccessorFactories.h"

class CAtlasSoarTerrainAccessor : public CGClientAccessor {
public:
    static bool create(const void *terrain, unsigned long long baseIndex, unsigned indexAmount,
                       unsigned long long handle, CAtlasSoarTerrainAccessor *&accessor) __asm__("FUN_0924704c");
};

extern const CGnTraceContext traceSoarTerrainAccessor __asm__("d_099f0be8");
extern const char s_creationFailed[] __asm__("s_099f0b28");

CGClientAccessor *CGAtlasSoarTerrainAccessorFactory::create(const SGSingleContainer &container, void *memory)
{
    CGnTraceScope trace(&traceSoarTerrainAccessor);
    if (container.m_type == ContainerAtlasSoarTerrain) {
        CAtlasSoarTerrainAccessor *accessor;
        unsigned long long handle = 0x5000000000000000ULL | container.m_position / container.m_size;
        CAtlasSoarTerrainAccessor::create(static_cast<const char *>(memory) + container.m_offset, container.m_position,
                                          container.m_size, handle, accessor);
        return accessor;
    }
    GN_TRACE(&traceSoarTerrainAccessor, 64, (s_creationFailed));
    return 0;
}
