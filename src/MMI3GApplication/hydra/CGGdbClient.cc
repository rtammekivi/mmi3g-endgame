/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN16CGdbTileAccessorC1EPKvS1_=0x0924b6b4 _ZN21CGdbRouteTileAccessorC1EPKvS1_S1_S1_=0x0924d734 _ZN17CGdbRouteAccessorC1EPKv=0x0924f074 _Znwj=0x0807e738 _ZN23CGdbTileAccessorFactory6createERK17SGSingleContainerPv=0x09245bd8 _ZN28CGdbRouteTileAccessorFactory6createERK17SGSingleContainerPv=0x09245c24 _ZN24CGdbRouteAccessorFactory6createERK17SGSingleContainerPv=0x09245c7c */
#include "CGClientAccessorFactories.h"

class CGdbTileAccessor : public CGClientAccessor {
public:
    CGdbTileAccessor(const void *tile, const void *elements);

private:
    int m_8[3];
};

class CGdbRouteTileAccessor : public CGClientAccessor {
public:
    CGdbRouteTileAccessor(const void *tile, const void *attributes, const void *routeTile, const void *elements);

private:
    int m_8[5];
};

class CGdbRouteAccessor : public CGClientAccessor {
public:
    CGdbRouteAccessor(const void *route);

private:
    int m_8;
};

CGClientAccessor *CGdbTileAccessorFactory::create(const SGSingleContainer &container, void *memory)
{
    if (container.m_type != ContainerGdbTile)
        return 0;
    CGnTraceNull trace;
    const char *data = static_cast<const char *>(memory);
    return new CGdbTileAccessor(data + container.m_offset, data + container.m_layer);
}

CGClientAccessor *CGdbRouteTileAccessorFactory::create(const SGSingleContainer &container, void *memory)
{
    if (container.m_type != ContainerGdbRouteTile)
        return 0;
    CGnTraceNull trace;
    const char *data = static_cast<const char *>(memory);
    return new CGdbRouteTileAccessor(data + container.m_offset, data + container.m_routeOffsets.m_attributes,
                                     data + container.m_routeOffsets.m_routeTile, data + container.m_size);
}

CGClientAccessor *CGdbRouteAccessorFactory::create(const SGSingleContainer &container, void *memory)
{
    if (container.m_type != ContainerGdbRoute)
        return 0;
    CGnTraceNull trace;
    const char *data = static_cast<const char *>(memory);
    return new CGdbRouteAccessor(data + container.m_offset);
}
