/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
#include "CGdbRoutePosition.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceFindOnRoute __asm__("d_0982651c");
extern const char s_first[] __asm__("s_0982617c");
extern const char s_canNotFetchUnsortedRoute[] __asm__("s_09826184");
extern const char s_endStart1EndStart2[] __asm__("s_098261bc");
extern const char s_xACVectorLinkError[] __asm__("s_098261a4");

static inline const CGdbConvRoute *getRoute(const CGdbConvRoutePointer &route)
{
    return (const CGdbConvRoute *)route.m_object;
}

static inline int isSameTile(const CGdbLineRef *first, const CGdbLineRef *second)
{
    return first->getTileId() == second->getTileId();
}

bool CGdbRoutePosition::isOnRoute(const CGdbConvRoutePointer &route) const
{
    return m_rawPos >= 0 && route.isValid() && getRoute(route)->isForRawRoute(m_rawRouteId);
}

bool CGdbRoutePosition::findOnRoute(const CGdbConvRoutePointer &route)
{
    CGnTraceScope trace(&traceFindOnRoute);
    if (!isOnRoute(route))
        return false;
    int first;
    int last;
    if (!getRoute(route)->findReferencesForRawPos(m_rawPos, first, last)) {
        if (!getRoute(route)->m_isComplete) {
            int amount = getRoute(route)->getTotalNumberOfReferences();
            if (!amount || m_rawPos >= getRoute(route)->getUnsorted(amount - 1)->getNextRawRoutePos()) {
                m_firstReference = getRoute(route)->getTotalNumberOfReferences();
                m_lastReference = getRoute(route)->getTotalNumberOfReferences();
                m_referenceIndex = -1;
                m_nodeIndex = -1;
                m_isRawRoute = 1;
                return true;
            }
        }
        return false;
    }
    m_firstReference = first;
    m_lastReference = last;
    const CGdbLineRef *reference = getRoute(route)->getUnsorted(first);
    if (!reference)
        GN_ASSERT(&traceFindOnRoute, GnError, 120, s_first, (s_canNotFetchUnsortedRoute));
    if (!reference)
        return false;
    m_isRawRoute = reference->isRawRouteReference();
    if (m_isRawRoute) {
        if (!(last == first + 1 || (last >= first + 2 && getRoute(route)->getUnsorted(first + 1)->isRawRouteReference() &&
                                    !isSameTile(getRoute(route)->getUnsorted(first + 1), reference))))
            GN_ASSERT(&traceFindOnRoute, GnError, 132, s_endStart1EndStart2, (s_xACVectorLinkError));
        m_referenceIndex = -1;
        m_nodeIndex = -1;
    } else {
        if (last == first + 1)
            m_referenceIndex = 0;
        else
            m_referenceIndex = -1;
        if (last == first + 1 && reference->getLastPoint() == reference->getFirstPoint() + 1)
            m_nodeIndex = reference->getFirstPoint();
        else
            m_nodeIndex = -1;
    }
    return true;
}
