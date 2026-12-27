/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CHeapReferenceC1ERKS_=0x08cc4888 _ZN14CHeapReferenceC2ERKS_=0x08cc4888 _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN14CHeapReferenceaSERKS_=0x08cc4914 _ZN20SGGdbRouteConversionC1Ev=0x08c907cc _ZN7CHBListI20SGGdbRouteConversionEixEi=0x08c9216c _ZN7CHBListI20SGGdbRouteConversionE7reserveEi=0x08c90d50 _ZN7CHBListI20SGGdbRouteConversionE6insertEiiPKS0_=0x08c92c68 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGGdbRouteController.h"

template <> SGGdbRouteConversion &CHBList<SGGdbRouteConversion>::operator[](int i);
template <> void CHBList<SGGdbRouteConversion>::reserve(int n);
template <> void CHBList<SGGdbRouteConversion>::insert(int index, int n, const SGGdbRouteConversion *values);

extern const CGnTraceContext traceAddConversions __asm__("d_0980e310");
extern const char textEmpty[] __asm__("d_0980d720");
extern const char textRawRoute[] __asm__("s_0980e040");
extern const char textConversionUnknown[] __asm__("s_0980e04c");
extern const char textConversionExists[] __asm__("s_0980e08c");
extern const char textRouteReused[] __asm__("s_0980e0c8");

static inline void copyKey(SGRouteKey &to, const SGRouteKey &from)
{
    unsigned *words = to.m_words;
    const unsigned *others = from.m_words;
    words[0] = others[0];
    words[1] = others[1];
    words[2] = others[2];
    words[3] = others[3];
    to.m_index = from.m_index;
}

int isGrowing(const CGGdbRawPath *path) __asm__("FUN_08c90252");
int getCommonPointAmount(CGGdbRawRoute *first, CGGdbRawRoute *second) __asm__("FUN_08cbc8c4");
const CGGdbConvertedRouteReference &getConvertedRoute(CGGdbRawRoute *rawRoute, unsigned short level)
    __asm__("FUN_08cbca2c");
int findConvertedPoint(CGGdbConvertedRoute *route, int rawPoint, int *point, int *foundRawPoint)
    __asm__("FUN_08cc258c");

void CGGdbRouteController::addConversionTasks(CGGdbDatabase *gdb, const SGRouteKey &key,
                                              const CGGdbRawRouteReference &rawRoute,
                                              const CGGdbRawRouteReference &previousRoute)
{
    CGnTraceScope trace(&traceAddConversions);
    if (!rawRoute.isValid()) {
        GN_ASSERT(&traceAddConversions, GnError, 619, textRawRoute, (textEmpty));
        return;
    }
    for (int i = 0; i < m_conversions.count(); i++) {
        if (m_conversions[i].m_rawRouteId == rawRoute->m_path.getRouteId()) {
            if (m_conversions[i].m_rawRouteId == rawRoute->m_path.getRouteId())
                GN_ASSERT(&traceAddConversions, GnError, 628, textConversionUnknown,
                          (textConversionExists, rawRoute->m_path.getRouteId(), i, m_conversions[i].getLevel()));
            return;
        }
    }
    m_conversions.reserve(m_conversions.count() + gdb->m_levelAmount);
    int commonAmount = -1;
    for (int level = 0; level < gdb->m_levelAmount; level++) {
        SGGdbRouteConversion conversion;
        conversion.m_level = level;
        const CGGdbRawPath &path = rawRoute->m_path;
        conversion.m_rawRouteId = path.getRouteId();
        copyKey(conversion.m_key, key);
        conversion.m_startTime = 0;
        if (isGrowing(&path))
            conversion.m_startTime = getMilliseconds() + 6000;
        if (previousRoute.isValid() && rawRoute != previousRoute) {
            if (commonAmount < 0)
                commonAmount = getCommonPointAmount(rawRoute.operator->(), previousRoute.operator->());
            CGGdbConvertedRouteReference route(getConvertedRoute(previousRoute.operator->(), level));
            if (route.isValid() && commonAmount > 0) {
                int lastRawPoint = previousRoute->m_path.m_points.count() - commonAmount;
                int lastPoint = 0;
                if (findConvertedPoint(route.operator->(), lastRawPoint, &lastPoint, &lastRawPoint)) {
                    if (lastRawPoint < previousRoute->m_path.getLastPoint()
                        && lastPoint < route->getLineAmount()) {
                        int offset = rawRoute->m_path.m_points.count() - previousRoute->m_path.m_points.count();
                        conversion.m_reusedRoute = route;
                        conversion.m_firstRawPoint = lastRawPoint + offset;
                        conversion.m_lastRawPoint = previousRoute->m_path.getLastPoint() + offset;
                        conversion.m_firstPoint = lastPoint;
                        conversion.m_lastPoint = route->getLineAmount();
                        conversion.m_rawOffset = offset;
                        GN_TRACE(&traceAddConversions, 64,
                                 (textRouteReused, level, lastRawPoint, previousRoute->m_path.getLastPoint(),
                                  lastPoint, route->getLineAmount(), route->getLineAmount(), conversion.m_firstRawPoint,
                                  conversion.m_lastRawPoint, rawRoute->m_path.getLastPoint(), offset));
                    }
                }
            }
        }
        m_conversions.insert(m_conversions.count(), 1, &conversion);
    }
}
