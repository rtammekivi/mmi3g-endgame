/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN16CLitTileAccessorC1EPKvts=0x0925395c _Znwj=0x0807e738 _ZTV23CLitTileAccessorFactory=0x099f0ed0 _ZN23CLitTileAccessorFactory6createERK17SGSingleContainerPv=0x09245e08 */
#include "CGClientAccessorFactories.h"

class CLitTileAccessor : public CGClientAccessor {
public:
    CLitTileAccessor(const void *tile, unsigned short tileIndex, short elementIndex);

private:
    int m_8[2];
};

extern const CGnTraceContext traceInitialize __asm__("d_099f0fd4");
extern const char s_litTileNotNull[] __asm__("s_099f0f68");
extern const char s_noLitTile[] __asm__("s_099f0f88");

CGClientAccessor *CLitTileAccessorFactory::create(const SGSingleContainer &container, void *memory)
{
    if (container.m_type != ContainerLitTile)
        return 0;
    CGnTraceNull trace;
    const char *data = static_cast<const char *>(memory);
    return new CLitTileAccessor(data + container.m_offset, container.m_litPosition.m_tile,
                                container.m_litPosition.m_element);
}

void initializeLitClient(CGClient &client) __asm__("FUN_09245d80");
void initializeLitClient(CGClient &client)
{
    CGnTraceScope trace(&traceInitialize);
    CLitTileAccessorFactory *factory = new CLitTileAccessorFactory;
    if (!factory)
        GN_ASSERT(&traceInitialize, GnError, 33, s_litTileNotNull, (s_noLitTile));
    else
        client.registerAccessorFactory(ContainerLitTile, factory);
}
