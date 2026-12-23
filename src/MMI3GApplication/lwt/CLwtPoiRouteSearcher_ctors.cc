/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN23CLwtPoiRouteGeoSearcherC1EP16CISLitSearchPoolP15CLwtPoiDatabaseP9CRouteWayRK14SLwtPoiRequest=0x08f268bc _ZN20CLwtPoiRouteSearcherC1EP16CISLitSearchPoolP15CLwtPoiDatabaseP9CRouteWayRK14SLwtPoiRequest=0x08f26b9c _ZN24CLwtPoiRouteSearcherBaseC2EP16CISLitSearchPoolP15CLwtPoiDatabaseP9CRouteWayRK14SLwtPoiRequest=0x08f26ebc _ZTV23CLwtPoiRouteGeoSearcher=0x09922a64 _ZTV20CLwtPoiRouteSearcher=0x09922ab0 _ZN13CISLitColumnsC1Ev=0x08ccdc4c */
#include "CLwtPoiRouteSearcher.h"

CLwtPoiRouteGeoSearcher::CLwtPoiRouteGeoSearcher(CISLitSearchPool *pool, CLwtPoiDatabase *database, CRouteWay *way, const SLwtPoiRequest &request)
    : CLwtPoiRouteSearcherBase(pool, database, way, request)
{
}

CLwtPoiRouteSearcher::CLwtPoiRouteSearcher(CISLitSearchPool *pool, CLwtPoiDatabase *database, CRouteWay *way, const SLwtPoiRequest &request)
    : CLwtPoiRouteSearcherBase(pool, database, way, request), m_number(0)
{
}
