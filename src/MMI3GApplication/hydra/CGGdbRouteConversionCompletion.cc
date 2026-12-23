/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: memcpy=0x08049910 _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN14CHeapReferenceaSERKS_=0x08cc4914 _ZN22CGGdbRawRouteReferenceC1Ev=0x08c90248 _ZN7CHBListI15SGGdbRouteLayerEixEi=0x08c91274 _ZN7CHBListI20SGGdbRouteConversionEixEi=0x08c9216c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGGdbRouteController.h"

template <> SGGdbRouteLayer &CHBList<SGGdbRouteLayer>::operator[](int i);
template <> SGGdbRouteConversion &CHBList<SGGdbRouteConversion>::operator[](int i);

extern const CGnTraceContext traceCompleteConversion __asm__("d_0980e2f8");
extern const char textConversionRunning[] __asm__("s_0980de9c");
extern const char textNoConversionRunning[] __asm__("s_0980deb4");
extern const char textTaskNotFound[] __asm__("s_0980decc");
extern const char textObsoleteConversion[] __asm__("s_0980df14");
extern const char textConversionCompleted[] __asm__("s_0980df5c");
extern const char textLayersNotFound[] __asm__("s_0980df98");
extern const char textRouteIndex[] __asm__("s_0980dfbc");

class CGRouteTileIndex {
public:
    CGRouteTileIndex() {}

    unsigned m_index;
};

static inline int getLevel(unsigned index)
{
    int level = 0;
    int offset = index & 0xffff;
    if (index & 0x80000000) {
        if (index & 0x40000000)
            level = offset >> 8;
        else
            level = offset >> 12;
    } else if (index & 0x8000) {
        level = 1;
    }
    return level;
}

class CGGdbRouteTileCacheReference : public CHeapReference {
public:
    int isValid() const { return m_object != 0; }
};

CGGdbRouteTileCacheReference getTileCache(CGGdbRawRoute *rawRoute, CHeapObject *gdb) __asm__("FUN_08cbcae8");
int removeRouteTiles(CHeapObject *cache, int isComplete, int amount, CGRouteTileIndex *tiles, SGArea *areas)
    __asm__("FUN_08cb732c");
void setConvertedRoute(CGGdbRawRoute *rawRoute, unsigned short level, const CGGdbConvertedRouteReference &route)
    __asm__("FUN_08cbc984");

void CGGdbRouteController::completeConvertRoute(SGGdbRouteConversion &conversion, CGGdbRawRouteReference &)
{
    enum { MaximumTileAmount = 250 };
    CGnTraceScope trace(&traceCompleteConversion);
    CGnTraceNull startTrace;
    if (!m_isConversionRunning)
        GN_ASSERT(&traceCompleteConversion, GnError, 936, textConversionRunning, (textNoConversionRunning));
    m_isConversionRunning = 0;
    int index;
    for (index = 0; index < m_conversions.count(); index++) {
        if (m_conversions[index].m_rawRouteId == conversion.m_rawRouteId
            && m_conversions[index].m_level == conversion.m_level)
            break;
    }
    if (index >= m_conversions.count()) {
        GN_TRACE(&traceCompleteConversion, GnError,
                 (textTaskNotFound, conversion.m_rawRouteId, conversion.m_level, m_conversions.count()));
    } else {
        CGGdbRawRouteReference rawRoute;
        getRoute(conversion.m_key, rawRoute);
        int route = findRoute(conversion.m_key);
        if (route < 0 || !rawRoute.isValid() || rawRoute->m_path.getRouteId() != conversion.m_rawRouteId) {
            GN_TRACE(&traceCompleteConversion, GnInfo,
                     (textObsoleteConversion, index, conversion.m_level, conversion.m_rawRouteId, route,
                      rawRoute.isValid() ? rawRoute->m_path.getRouteId() : 0, conversion.m_rawRouteId));
            removeConversionTask(index);
        } else {
            m_conversions[index] = conversion;
            if (conversion.m_route.isValid() && conversion.m_route->m_isComplete) {
                GN_TRACE(&traceCompleteConversion, GnInfo,
                         (textConversionCompleted, index, conversion.m_level, conversion.m_rawRouteId,
                          conversion.m_route->getLineAmount()));
                setConvertedRoute(rawRoute.operator->(), conversion.m_level, conversion.m_route);
                removeConversionTask(index);
                int isLast = 1;
                for (int i = 0; i < m_conversions.count() && isLast; i++) {
                    if (m_conversions[i].m_rawRouteId == rawRoute->m_path.getRouteId())
                        isLast = 0;
                }
                if (isLast) {
                    CGGdbRouteTileCacheReference cache = getTileCache(rawRoute.operator->(), 0);
                    if (cache.isValid()) {
                        CGRouteTileIndex tiles[MaximumTileAmount];
                        SGArea areas[MaximumTileAmount];
                        int amount = removeRouteTiles(cache.get(), 1, MaximumTileAmount, tiles, areas);
                        CGnTraceNull tileTrace;
                        int routeIndex = findRoute(conversion.m_key);
                        if (routeIndex >= 0) {
                            for (int i = 0; (i < amount && i < MaximumTileAmount) != 0; i++) {
                                int level = ::getLevel(tiles[i].m_index);
                                SGContainerChange change;
                                change.m_type = 1;
                                change.m_layer = (unsigned short)(level + m_routes[routeIndex].m_firstLayer) | 0x2000000;
                                change.m_last = change.m_first = tiles[i].m_index;
                                change.m_area = areas[i];
                                m_server->sendContainerChange(change);
                            }
                        } else {
                            GN_ASSERT(&traceCompleteConversion, GnError, 1026, textRouteIndex, (textLayersNotFound));
                        }
                    }
                }
            }
        }
    }
    CGnTraceNull endTrace;
    handleConversionTasks();
}
