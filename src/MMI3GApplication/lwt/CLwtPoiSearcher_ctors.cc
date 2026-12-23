/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN15CLwtPoiSearcherC2EPvP16CISLitSearchPoolP15CLwtPoiDatabase=0x08f285fc _ZN19CLwtPoiTypeSearcherC1EPvP16CISLitSearchPoolP15CLwtPoiDatabase=0x08f27b00 _ZN24CLwtPoiAttributeSearcherC1EPvP16CISLitSearchPoolP15CLwtPoiDatabase=0x08f27ce8 _ZN18CLwtPoiGeoSearcherC1EPvP16CISLitSearchPoolP15CLwtPoiDatabase=0x08f27ee8 _ZN19CLwtPoiAreaSearcherC1EPvP16CISLitSearchPoolP15CLwtPoiDatabase=0x08f281a8 _ZN19CLwtPoiSearcherBaseC2Ev=0x08f26dec _ZTV15CLwtPoiSearcher=0x09922e94 _ZTV19CLwtPoiTypeSearcher=0x09922b84 _ZTV24CLwtPoiAttributeSearcher=0x09922d24 _ZTV18CLwtPoiGeoSearcher=0x09922d64 _ZTV19CLwtPoiAreaSearcher=0x09922dd8 _ZN12CLwtIndexSetC1Ejj=0x08f27a0c _ZN13CISLitColumnsC1Ev=0x08ccdc4c */
#include "CLwtPoiSearch.h"

CLwtPoiSearcher::CLwtPoiSearcher(void *source, CISLitSearchPool *pool, CLwtPoiDatabase *database)
    : m_source(source), m_pool(pool), m_database(database), m_target(0), m_scale(1.0f), m_isCancelled(0)
{
    setPosition(0, 0);
    setEntryPosition(0, 0);
}

CLwtPoiTypeSearcher::CLwtPoiTypeSearcher(void *source, CISLitSearchPool *pool, CLwtPoiDatabase *database)
    : CLwtPoiSearcher(source, pool, database)
    , m_superType(-1)
    , m_type(-1)
    , m_width(0)
    , m_country(1)
    , m_number(0)
    , m_isCategory(0)
    , m_isWide(0)
    , m_found(TypeAmount, BucketAmount)
{
}

CLwtPoiAttributeSearcher::CLwtPoiAttributeSearcher(void *source, CISLitSearchPool *pool, CLwtPoiDatabase *database)
    : CLwtPoiSearcher(source, pool, database), m_number(-1), m_isFound(0), m_table(0)
{
}

CLwtPoiGeoSearcher::CLwtPoiGeoSearcher(void *source, CISLitSearchPool *pool, CLwtPoiDatabase *database)
    : CLwtPoiSearcher(source, pool, database), m_width(0), m_range(0), m_distance(0), m_iterator(0)
{
}

CLwtPoiAreaSearcher::CLwtPoiAreaSearcher(void *source, CISLitSearchPool *pool, CLwtPoiDatabase *database)
    : CLwtPoiSearcher(source, pool, database), m_type(-1), m_number(0), m_width(0), m_isWide(0), m_hasCenter(0), m_distance(0)
{
}
