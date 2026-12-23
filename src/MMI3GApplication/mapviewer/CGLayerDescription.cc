/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN18CGLayerDescriptionC1ERK17CGClientTileLayer=0x092643b4 memcpy=0x08049910 _ZN13CHBStringListC1ERKS_=0x0806c508 */
#include "CGCollector.h"

class CGClientRouteTileLayer;

class CGClientTileLayer {
public:
    virtual ~CGClientTileLayer();
    virtual void destroy();
    virtual void slot3();
    virtual const CGClientRouteTileLayer *routeLayer() const;

    int m_handle;
    int m_tileType;
    CGBoundingBox m_bounding;
    unsigned m_minimumScale;
    unsigned m_maximumScale;
    unsigned m_flags;
    CHBStringList m_names;
    CHBStringList m_versions;
    CHBStringList m_copyrights;
    CHBStringList m_languages;
};

class CGClientRouteTileLayer : public CGClientTileLayer {
public:
    int m_routeType;
    CGTileGrid m_grid;
    int m_level;
};

enum { Layer_Handles = 0x40000 };
enum { Handle_Static = 0x10, Handle_Route = 0x100, Handle_Trail = 0x200 };
enum { Type_Static, Type_Poi, Type_Route, Type_Trail };

CGLayerDescription::CGLayerDescription(const CGClientTileLayer &source)
    : m_id(source.m_handle), m_tileType(source.m_tileType), m_bounding(source.m_bounding), m_minimumScale(source.m_minimumScale),
      m_maximumScale(source.m_maximumScale), m_flags(source.m_flags), m_names(source.m_names), m_versions(source.m_versions),
      m_copyrights(source.m_copyrights), m_languages(source.m_languages), m_type(Type_Static), m_dataSet(0), m_level(0)
{
    const CGClientRouteTileLayer *route = source.routeLayer();
    if (route) {
        m_dataSet = route->m_routeType;
        m_grid = route->m_grid;
        m_level = route->m_level;
    }
    switch (m_flags & ~Layer_Handles) {
    case Handle_Static:
        m_type = Type_Poi;
        break;
    case Handle_Trail:
        m_type = Type_Trail;
        break;
    case Handle_Route:
        m_type = Type_Route;
        break;
    }
}
