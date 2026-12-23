#ifndef CGCLIENTACCESSORFACTORIES_H
#define CGCLIENTACCESSORFACTORIES_H

#pragma interface

#include "CGClient.h"

enum {
    ContainerGdbTile = 1,
    ContainerGdbRouteTile = 2,
    ContainerGdbRoute = 3,
    ContainerLitTile = 4,
    ContainerAtlasScenery = 8,
    ContainerAtlasImage = 9,
    ContainerAtlasSurface = 10,
    ContainerAtlasSoarTerrain = 11,
    ContainerTerrain = 12,
    ContainerTrail = 13
};

#define CG_ACCESSOR_FACTORY(name) \
    class name : public CGClientAccessorFactory { \
    public: \
        virtual CGClientAccessor *create(const SGSingleContainer &container, void *memory); \
        virtual void slot1(); \
        virtual void destroy(); \
    }

CG_ACCESSOR_FACTORY(CGAtlasSceneryAccessorFactory);
CG_ACCESSOR_FACTORY(CGAtlasImageAccessorFactory);
CG_ACCESSOR_FACTORY(CGAtlasSurfaceAccessorFactory);
CG_ACCESSOR_FACTORY(CGAtlasSoarTerrainAccessorFactory);
CG_ACCESSOR_FACTORY(CGdbTileAccessorFactory);
CG_ACCESSOR_FACTORY(CGdbRouteTileAccessorFactory);
CG_ACCESSOR_FACTORY(CGdbRouteAccessorFactory);
CG_ACCESSOR_FACTORY(CLitTileAccessorFactory);
CG_ACCESSOR_FACTORY(CGTerrainAccessorFactory);
CG_ACCESSOR_FACTORY(CGTrailAccessorFactory);

#endif
