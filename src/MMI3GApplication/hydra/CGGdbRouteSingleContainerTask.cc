/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CHeapReferenceC1ERKS_=0x08cc4888 _ZN14CHeapReferenceC2ERKS_=0x08cc4888 _ZN14CHeapReferenceaSERKS_=0x08cc4914 _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec memset=0x0804b7cc _ZN6CGTaskC2Ev=0x080b3c50 _ZN6CGTaskD2Ev=0x080b3c60 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN22CGGdbRawRouteReferenceC1ERKS_=0x08cbbe28 _ZTV29CGGdbRouteSingleContainerTask=0x0980f950 _ZN29CGGdbRouteSingleContainerTaskC1EP20CGGdbRouteControlleriijyRK22CGGdbDatabaseReferenceP11CHeapObjectP21CGGdbRouteTileBuilderRK22CGGdbRawRouteReferenceRK10SGRouteKeyPv=0x08c96d60 _ZN29CGGdbRouteSingleContainerTaskD1Ev=0x08c96e08 _ZN29CGGdbRouteSingleContainerTaskD0Ev=0x08c96e44 */
#include "CGGdbRouteTasks.h"
#include "CGGdbHeapContainers.h"

extern const CGnTraceContext traceComplete __asm__("d_0980fcd4");
extern const CGnTraceContext traceExecute __asm__("d_0980fcc8");
extern const char textParametersValid[] __asm__("s_0980faa4");
extern const char textInvalidParameters[] __asm__("s_0980facc");
extern const char textOutdatedRoute[] __asm__("s_0980fae4");
extern const char textConversionFinished[] __asm__("s_0980fb20");
extern const char textObsoleteRoute[] __asm__("s_0980fb78");
extern const char textRetard[] __asm__("s_0980fbc0");
extern const char textResult[] __asm__("s_0980fc0c");
extern const char textController[] __asm__("s_0980fc90");
extern const char textNoController[] __asm__("s_0980fca4");

CGGdbRouteSingleContainerTask::CGGdbRouteSingleContainerTask(
    CGGdbRouteController *controller, int token, int client, unsigned layer, unsigned long long container,
    const CGGdbDatabaseReference &gdb, CHeapObject *administrator, CGGdbRouteTileBuilder *tileBuilder,
    const CGGdbRawRouteReference &rawRoute, const SGRouteKey &key, void *heapBase)
    : m_token(token), m_client(client), m_layer(layer), m_position(container), m_gdb(gdb),
      m_administrator(administrator), m_tileBuilder(tileBuilder), m_rawRoute(rawRoute), m_key(key), m_heapBase(heapBase),
      m_result(0)
{
    CGnTraceNull trace;
    m_controller = controller;
    memset(&m_container, 0, sizeof(m_container));
}

CGGdbRouteSingleContainerTask::~CGGdbRouteSingleContainerTask()
{
    CGnTraceNull trace;
    m_controller = 0;
}

CGGdbRouteSingleContainerTask *CGGdbRouteSingleContainerTask::create(
    CGGdbRouteController *controller, int token, int client, unsigned layer, unsigned long long container,
    const CGGdbDatabaseReference &gdb, CHeapObject *administrator, CGGdbRouteTileBuilder *tileBuilder,
    const CGGdbRawRouteReference &rawRoute, const SGRouteKey &key, void *heapBase)
{
    CGnTraceNull trace;
    return new CGGdbRouteSingleContainerTask(controller, token, client, layer, container, gdb, administrator,
                                             tileBuilder, rawRoute, key, heapBase);
}

void CGGdbRouteSingleContainerTask::complete()
{
    CGnTraceScope trace(&traceComplete);
    GN_DEBUG();
    if (!m_controller)
        GN_ASSERT(&traceComplete, GnError, 279, textController, (textNoController));
    if (m_controller)
        m_controller->responseSingleContainer(m_token, m_client, m_container, m_result);
    m_gdb.release();
    m_rawRoute.release();
}

inline const char *getAddress(CGGdbRawRoute *rawRoute)
{
    return (const char *)&rawRoute->m_path;
}

inline unsigned getRouteId(const CGGdbRawRouteReference &rawRoute)
{
    return rawRoute->m_path.m_routeId;
}

void releaseMemory(CGHydraServer *server, int time) __asm__("FUN_080af970");
double getThreadSeconds() __asm__("FUN_080b554c");

struct SGGdbRouteTile {
    int isComplete() const { return m_isComplete; }
    void setOutdated() { m_isOutdated = 1; }

    int m_0[4];
    int m_isOutdated;
    int m_isComplete;
};

struct CGGdbRouteTile : public CHeapObject {
    CGGdbRouteTile();

    SGGdbRouteTile m_tile;
};

class CGGdbRouteTileReference : public CHeapReference {
public:
    int isValid() const { return m_object != 0; }
    CGGdbRouteTile *get() const { return static_cast<CGGdbRouteTile *>(m_object); }
};

class CGGdbRouteTileCacheReference : public CHeapReference {
public:
    int isValid() const { return m_object != 0; }
};

CGGdbRouteTileCacheReference getTileCache(CGGdbRawRoute *rawRoute, CHeapObject *gdb) __asm__("FUN_08cbcae8");
CGGdbRouteTileReference findRouteTile(CHeapObject *cache, unsigned index) __asm__("FUN_08cb747c");
void addRouteTile(CHeapObject *cache, const CGGdbRouteTileReference &tile) __asm__("FUN_08cb71d0");
CGGdbRouteTileReference createRouteTile(const SGRouteKey &key, const CGGdbTileReference &tile,
                                        CHeapObject *administrator, CGGdbRouteTileBuilder *builder, CHeapObject *gdb)
    __asm__("FUN_08cb818c");
int getLevel(CGGdbTileContainer *tile) __asm__("FUN_08cac020");
const CGGdbConvertedRouteReference &getConvertedRoute(CGGdbRawRoute *rawRoute, unsigned short level)
    __asm__("FUN_08cbca2c");
int addReference(CGGdbRouteTile *tile) __asm__("FUN_08cb76a0");

bool CGGdbRouteSingleContainerTask::execute()
{
    CGnTraceScope trace(&traceExecute);
    double seconds = getSeconds();
    double threadSeconds = getThreadSeconds();
    if (!(m_rawRoute.isValid() && m_gdb.isValid() && m_controller)) {
        if (!(m_rawRoute.isValid() && m_gdb.isValid() && m_controller))
            GN_ASSERT(&traceExecute, GnError, 131, textParametersValid, (textInvalidParameters));
        return true;
    }
    if (m_rawRoute->m_path.isObsolete()) {
        GN_TRACE(&traceExecute, GnInfo,
                 (textOutdatedRoute, (unsigned)(m_position >> 32), (unsigned)m_position, getRouteId(m_rawRoute)));
        return true;
    }
    if ((long long)m_position >= 0) {
        unsigned index = getLow(m_position);
        unsigned level = getHigh(m_position);
        CGGdbTileReference tile = loadTile(m_gdb.get(), index, 0, level);
        if (!tile.isValid()) {
            releaseMemory(m_controller->m_server, 1000);
            tile = loadTile(m_gdb.get(), index, 1, level);
        }
        if (tile.isValid()) {
            CGGdbTileAttributesReference attributes = createTileAttributes(tile.get(), 1);
            if (attributes.isValid()) {
                if (!attributes.get()->m_attributes.isInitialized())
                    initialize(attributes.get(), tile);
                CGGdbRouteTileReference routeTile;
                CGGdbRouteTileCacheReference cache = getTileCache(m_rawRoute.operator->(), m_gdb.get());
                if (cache.isValid())
                    routeTile = findRouteTile(cache.m_object, index);
                if (!routeTile.isValid()) {
                    routeTile = createRouteTile(m_key, tile, m_administrator, m_tileBuilder, m_gdb.get());
                    if (cache.isValid() && routeTile.isValid()) {
                        CGGdbConvertedRouteReference route =
                            getConvertedRoute(m_rawRoute.operator->(), getLevel(tile.get()));
                        if (route.isValid() && route->m_isComplete && !routeTile.get()->m_tile.isComplete()) {
                            GN_TRACE(&traceExecute, GnInfo, (textConversionFinished));
                            routeTile.get()->m_tile.setOutdated();
                        } else if (m_rawRoute->m_path.isObsolete()) {
                            GN_TRACE(&traceExecute, GnInfo, (textObsoleteRoute));
                            routeTile.get()->m_tile.setOutdated();
                        } else {
                            addRouteTile(cache.m_object, routeTile);
                        }
                    }
                }
                if (routeTile.isValid()) {
                    addReference(tile.get());
                    addReference(attributes.get());
                    addReference(routeTile.get());
                    m_rawRoute->addReference();
                    m_container.m_type = SGGdbContainer::RouteTile;
                    m_container.m_offset = (const char *)tile.get()->m_28 - (const char *)m_heapBase;
                    m_container.m_routeOffsets.m_attributes =
                        (const char *)&attributes.get()->m_attributes - (const char *)m_heapBase;
                    m_container.m_routeOffsets.m_routeTile =
                        (const char *)&routeTile.get()->m_tile - (const char *)m_heapBase;
                    m_container.m_size = getAddress(m_rawRoute.operator->()) - (const char *)m_heapBase;
                    m_result = 1;
                }
            }
        }
    } else {
        m_rawRoute->addReference();
        m_container.m_type = SGGdbContainer::RawRoute;
        m_container.m_offset = getAddress(m_rawRoute.operator->()) - (const char *)m_heapBase;
        m_result = 1;
    }
    if (m_result) {
        CGnTimeText text;
        CGnTimeText threadText;
        seconds = getSeconds() - seconds;
        threadSeconds = getThreadSeconds() - threadSeconds;
        if (m_rawRoute.isValid() && m_rawRoute->m_path.isTransferring()
            && m_container.m_type == SGGdbContainer::RouteTile && seconds < 0.1) {
            unsigned time = (unsigned)((0.1 - seconds) * 1000.0);
            GN_TRACE(&traceExecute, GnInfo, (textRetard, time));
            if (time > 100)
                time = 1;
            delayThread(time);
        }
        GN_TRACE(&traceExecute, GnInfo,
                 (textResult, m_layer, (unsigned)(m_position >> 32), (unsigned)m_position, formatTime(seconds, text),
                  formatTime(threadSeconds, threadText)));
    } else {
        delayThread(500);
    }
    return true;
}
