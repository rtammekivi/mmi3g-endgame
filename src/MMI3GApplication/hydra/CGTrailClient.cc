/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN15CGTrailAccessorC1EPKvS1_jj=0x09255bb8 _Znwj=0x0807e738 _ZTV22CGTrailAccessorFactory=0x099f117c _ZN22CGTrailAccessorFactory6createERK17SGSingleContainerPv=0x09246098 */
#include "CGClientAccessorFactories.h"

class CGTrailAccessor : public CGClientAccessor {
public:
    CGTrailAccessor(const void *header, const void *points, unsigned pointAmount, unsigned size);


private:
    int m_8[4];
};

extern const CGnTraceContext traceInitialize __asm__("d_099f12a0");
extern const char s_trailNotNull[] __asm__("s_099f11f8");
extern const char s_noTrail[] __asm__("s_099f1218");

CGClientAccessor *CGTrailAccessorFactory::create(const SGSingleContainer &container, void *memory)
{
    if (container.m_type != ContainerTrail)
        return 0;
    CGnTraceNull trace;
    const char *data = static_cast<const char *>(memory);
    return new CGTrailAccessor(data + container.m_offset, data + container.m_routeOffsets.m_attributes, container.m_size,
                               container.m_routeOffsets.m_routeTile);
}

void initializeTrailClient(CGClient &client) __asm__("FUN_09246010");
void initializeTrailClient(CGClient &client)
{
    CGnTraceScope trace(&traceInitialize);
    CGTrailAccessorFactory *factory = new CGTrailAccessorFactory;
    if (!factory)
        GN_ASSERT(&traceInitialize, GnError, 42, s_trailNotNull, (s_noTrail));
    else
        client.registerAccessorFactory(ContainerTrail, factory);
}
