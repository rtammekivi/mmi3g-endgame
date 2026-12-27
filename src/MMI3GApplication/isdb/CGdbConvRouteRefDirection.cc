/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN18CHeapObjectPointerD1Ev=0x08cc48ec _ZN16CGdbTileGeometryC1EPK12CGdbTileData=0x092533f0 _ZN16CGdbTileGeometryD1Ev=0x09250d14 __sdivsi3_i4=0x08048e3c */
#include "CGdb.h"
#include "CGdbConvRouteRefIterator.h"
#include "CGdbRouteMatcher.h"
#include "CGdbTileElement.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceAccess __asm__("d_09824f70");
extern const CGnTraceContext traceCurrent __asm__("d_09824f7c");
extern const CGnTraceContext traceGap __asm__("d_09824f88");
extern const CGnTraceContext tracePreviousBag __asm__("d_09824f94");
extern const CGnTraceContext tracePreviousNode __asm__("d_09824fa0");
extern const CGnTraceContext tracePreviousFirst __asm__("d_09824fac");
extern const CGnTraceContext tracePreviousLast __asm__("d_09824fb8");
extern const CGnTraceContext traceCurrentBag __asm__("d_09824fc4");
extern const CGnTraceContext traceDistance __asm__("d_09824fd0");
extern const CGnTraceContext traceFirst __asm__("d_09824fdc");
extern const CGnTraceContext traceLast __asm__("d_09824fe8");
extern const CGnTraceContext traceEqual __asm__("d_09824ff4");
extern const CGnTraceContext traceSegment __asm__("d_09825000");
extern const CGnTraceContext traceSegmentEqual __asm__("d_0982500c");
extern const CGnTraceContext traceNearest __asm__("d_09825018");
extern const char s_isInRoute[] __asm__("s_09824c5c");
extern const char s_invalidArrayAccess[] __asm__("s_09824ca4");
extern const char s_aktpos[] __asm__("s_09824cbc");
extern const char s_invalidCurrentPosition[] __asm__("s_09824cc4");
extern const char s_false[] __asm__("s_09824ce0");
extern const char s_routeConversionGap[] __asm__("s_09824ce8");
extern const char s_prevBag[] __asm__("s_09824d00");
extern const char s_canNotFetchElementBag[] __asm__("s_09824d08");
extern const char s_isNodeOfPrevious[] __asm__("s_09824d24");
extern const char s_invalidPreviousNode[] __asm__("s_09824d5c");
extern const char s_ok[] __asm__("s_09824d74");
extern const char s_canNotAccessNextPointer[] __asm__("s_09824d78");
extern const char s_aktBag[] __asm__("s_09824da0");
extern const char s_canNotAccessActiveTileBag[] __asm__("s_09824da8");
extern const char s_distanceInfinite[] __asm__("s_09824dc8");
extern const char s_isFirstExact[] __asm__("s_09824de8");
extern const char s_weirdAssertion[] __asm__("s_09824e30");
extern const char s_isLastExact[] __asm__("s_09824e54");
extern const char s_ebene0[] __asm__("s_09824e98");
extern const char s_weirdAssertion2[] __asm__("s_09824ea4");
extern const char s_unknownDirection[] __asm__("s_09824ec8");
extern const char s_unknownDirection2[] __asm__("s_09824edc");
extern const char s_canNotAccessIteratorNext[] __asm__("s_09824ef0");

int isSameLine(const CGdbLineRef &first, const CGdbLineRef &second) __asm__("FUN_08cbf524");
int absValue(int value) __asm__("FUN_0804cdac");
int getSegmentDistance(int x, int y, int x1, int y1, int x2, int y2) __asm__("FUN_08cbf82c");

static inline int isInfinite(int distance) { return distance == 0x7fffffff; }

static inline const CGdbElementBag::Elements &getElements(const CGdbElementBagPointer &bag)
{
    return ((CGdbElementBag *)bag.m_object)->m_elements;
}

int CGdbConvRouteRefIterator::calculateDirection(CGdb *gdb, int level, const CGdbRawRoutePointer *rawRoute,
                                                 int loadAndWait)
{
    enum { Infinite = 0x7fffffff, YawaVersion = 32, FlagToLastPoint = 1 };

    if (!rawRoute->isValid())
        return 0;
    if (!(m_route.isValid() && m_pos >= 0 && m_pos < getRoute()->getTotalNumberOfReferences())) {
        GN_LIGHT_ASSERT(m_route.isValid() && m_pos >= 0 && m_pos < getRoute()->getTotalNumberOfReferences(), &traceAccess, GnError, 623, s_isInRoute, (s_invalidArrayAccess));
        return 0;
    }
    CGdbLineRef *current = getRoute()->getWritableSorted(m_pos);
    GN_LIGHT_ASSERT(current, &traceCurrent, GnError, 629, s_aktpos, (s_invalidCurrentPosition));
    if (!current)
        return 0;
    if (!current->isGdbLineReference() || current->hasDirection())
        return 0;
    int position = getRoute()->getUnsortedPosition(current);
    int x[2], y[2];
    int amount = 0;
    bool isPrecise = false;
    x[1] = y[1] = 0;
    x[0] = y[0] = 0;
    bool isNodeSearch;
    const CGdbLineRef *previous = 0;
    if (position == 0) {
        const TGdbRawRouteVector &vector = (*rawRoute)->m_data.getVector(0);
        x[0] = vector.m_x;
        y[0] = vector.m_y;
        amount = 1;
        if (level == 0) {
            isPrecise = true;
            isNodeSearch = true;
        } else {
            isNodeSearch = false;
            isPrecise = false;
        }
    } else {
        previous = getRoute()->getUnsortedPredecessor(current);
        if (previous->isGdbLineReference()) {
            isNodeSearch = true;
            if (previous->getRawRoutePos() + (unsigned short)previous->getRawRouteCount() <= current->getRawRoutePos()) {
                const TGdbRawRouteVector &vector = (*rawRoute)->m_data.getVector(current->getRawRoutePos());
                x[0] = vector.m_x;
                y[0] = vector.m_y;
                amount = 1;
                if (previous->getRawRoutePos() + (unsigned short)previous->getRawRouteCount() < current->getRawRoutePos()) {
                    GN_LIGHT_ASSERT(0, &traceGap, GnError, 715, s_false, (s_routeConversionGap));
                    if (isSameLine(*previous, *current) && previous->hasDirection()) {
                        if (previous->isForward())
                            current->setDirection(1);
                        else
                            current->setDirection(0);
                        return 1;
                    }
                }
                isPrecise = level == 0 && current->getTileId() == previous->getTileId() &&
                            previous->getRawRoutePos() + (unsigned short)previous->getRawRouteCount() == current->getRawRoutePos();
            } else {
                CGdbTilePointer tile = gdb->getTileForId(previous->getTileId(), loadAndWait, 0);
                if (tile.isValid()) {
                    CGdbElementBagPointer bag = tile->getElementBag(1);
                    GN_LIGHT_ASSERT(bag.isValid(), &tracePreviousBag, GnError, 748, s_prevBag, (s_canNotFetchElementBag));
                    if (bag.isValid()) {
                        int node1 = -1;
                        int node2 = -1;
                        const TGdbTileElement *element = (const TGdbTileElement *)getElements(bag).getElement(previous->getElementIndex());
                        if (!previous->hasDirection()) {
                            node1 = previous->getFirstPoint();
                            if (previous->getFlags() & FlagToLastPoint)
                                node2 = element->m_pointAmount - 1;
                            else
                                node2 = previous->getLastPoint();
                        } else if (previous->isForward()) {
                            if (previous->getFlags() & FlagToLastPoint)
                                node1 = element->m_pointAmount - 1;
                            else
                                node1 = previous->getLastPoint();
                        } else {
                            node1 = previous->getFirstPoint();
                        }
                        GN_LIGHT_ASSERT(node1 >= 0 && node1 < element->m_pointAmount, &tracePreviousNode, GnError, 774, s_isNodeOfPrevious, (s_invalidPreviousNode));
                        CGdbTileGeometry geometry(&tile->m_data);
                        geometry.setElement((const TGdbBagElement *)element);
                        int nodeX = 0;
                        int nodeY = 0;
                        while (node1 >= 0) {
                            int isOk = geometry.getNextPoint(nodeX, nodeY);
                            if (!isOk) {
                                GN_LIGHT_ASSERT(isOk, &tracePreviousFirst, GnError, 784, s_ok, (s_canNotAccessNextPointer));
                                return 0;
                            }
                            node1--;
                            node2--;
                        }
                        x[0] = nodeX;
                        y[0] = nodeY;
                        amount = 1;
                        if (node2 >= 0) {
                            while (node2 >= 0) {
                                int isOk = geometry.getNextPoint(nodeX, nodeY);
                                if (!isOk) {
                                    GN_LIGHT_ASSERT(isOk, &tracePreviousLast, GnError, 803, s_ok, (s_canNotAccessNextPointer));
                                    return 0;
                                }
                                node2--;
                            }
                            x[1] = nodeX;
                            y[1] = nodeY;
                            amount = 2;
                        }
                        isPrecise = level == 0 && current->getTileId() == previous->getTileId();
                    }
                }
            }
        } else {
            int index = current->getRawRoutePos();
            const TGdbRawRouteVector &vector = (*rawRoute)->m_data.getVector(index);
            x[0] = vector.m_x;
            y[0] = vector.m_y;
            amount = 1;
            if (level == 0) {
                isPrecise = true;
                isNodeSearch = true;
            } else {
                isNodeSearch = false;
            }
        }
    }
    if (amount == 0)
        return 0;
    CGdbTilePointer tile = gdb->getTileForId(current->getTileId(), loadAndWait, 0);
    if (!tile.isValid())
        return 0;
    CGdbElementBagPointer bag = tile->getElementBag(1);
    if (!bag.isValid()) {
        GN_LIGHT_ASSERT(bag.isValid(), &traceCurrentBag, GnError, 867, s_aktBag, (s_canNotAccessActiveTileBag));
        return 0;
    }
    const TGdbTileElement *element = (const TGdbTileElement *)getElements(bag).getElement(current->getElementIndex());
    int firstNode = current->getFirstPoint();
    int lastNode = current->getLastPoint();
    if (lastNode < 0)
        lastNode = element->m_pointAmount - 1;
    if (firstNode == lastNode) {
        if (previous && previous->isGdbLineReference() && previous->hasDirection()) {
            if (previous->isForward())
                current->setDirection(1);
            else
                current->setDirection(0);
            CGdbLineRef::operator=(*current);
            return 1;
        }
        return 1;
    }
    if (isNodeSearch) {
        int lastDistance = Infinite;
        int firstDistance = Infinite;
        CGdbTileGeometry geometry(&tile->m_data);
        geometry.setElement((const TGdbBagElement *)element);
        int nodeX = 0;
        int nodeY = 0;
        while (geometry.getNextPoint(nodeX, nodeY)) {
            if (geometry.m_pointIndex == firstNode) {
                int distance = absValue(x[0] - nodeX) + absValue(y[0] - nodeY);
                if (amount == 1) {
                    firstDistance = distance;
                } else {
                    firstDistance = absValue(x[1] - nodeX) + absValue(y[1] - nodeY);
                    if (firstDistance > distance)
                        firstDistance = distance;
                }
            } else if (geometry.m_pointIndex == lastNode) {
                int distance = absValue(x[0] - nodeX) + absValue(y[0] - nodeY);
                if (amount == 1) {
                    lastDistance = distance;
                } else {
                    lastDistance = absValue(x[1] - nodeX) + absValue(y[1] - nodeY);
                    if (lastDistance > distance)
                        lastDistance = distance;
                }
            }
        }
        if (isInfinite(firstDistance) | isInfinite(lastDistance)) {
            GN_LIGHT_ASSERT(0, &traceDistance, GnError, 947, s_false, (s_distanceInfinite));
            return 0;
        }
        if (firstDistance < lastDistance) {
            GN_LIGHT_ASSERT(firstDistance == 0 || !isPrecise || gdb->m_904 < YawaVersion, &traceFirst, GnError, 960, s_isFirstExact, (s_weirdAssertion));
            current->setDirection(1);
        } else if (firstDistance > lastDistance) {
            GN_LIGHT_ASSERT(lastDistance == 0 || !isPrecise || gdb->m_904 < YawaVersion, &traceLast, GnError, 965, s_isLastExact, (s_weirdAssertion));
            current->setDirection(0);
        } else {
            GN_LIGHT_ASSERT(level > 0, &traceEqual, GnError, 971, s_ebene0, (s_weirdAssertion2));
            return 0;
        }
        CGdbLineRef::operator=(*current);
        return 1;
    }
    if (position + 1 < getRoute()->getTotalNumberOfReferences()) {
        const CGdbLineRef *next = getRoute()->getUnsortedSuccessor(current);
        if (next && next->isGdbLineReference()) {
            int end = current->getRawRoutePos() + (unsigned short)current->getRawRouteCount();
            int start = end - 1;
            if ((unsigned short)current->getRawRouteCount() == 1)
                start = end;
            const TGdbRawRouteVector &startVector = (*rawRoute)->m_data.getVector(start);
            const TGdbRawRouteVector &endVector = (*rawRoute)->m_data.getVector(end);
            int firstDistance = Infinite;
            int lastDistance = Infinite;
            CGdbTileGeometry geometry(&tile->m_data);
            geometry.setElement((const TGdbBagElement *)element);
            int nodeX = 0;
            int nodeY = 0;
            while (geometry.getNextPoint(nodeX, nodeY)) {
                if (geometry.m_pointIndex == firstNode)
                    firstDistance = getSegmentDistance(nodeX, nodeY, startVector.m_x, startVector.m_y, endVector.m_x, endVector.m_y);
                else if (geometry.m_pointIndex == lastNode)
                    lastDistance = getSegmentDistance(nodeX, nodeY, startVector.m_x, startVector.m_y, endVector.m_x, endVector.m_y);
            }
            if (isInfinite(firstDistance) | isInfinite(lastDistance)) {
                GN_LIGHT_ASSERT(0, &traceSegment, GnError, 1043, s_false, (s_unknownDirection));
                return 0;
            }
            if (firstDistance < lastDistance) {
                current->setDirection(0);
            } else if (firstDistance > lastDistance) {
                current->setDirection(1);
            } else {
                GN_LIGHT_ASSERT(level > 0, &traceSegmentEqual, GnError, 1058, s_ebene0, (s_unknownDirection2));
                return 0;
            }
            CGdbLineRef::operator=(*current);
            return 1;
        }
    }
    const TGdbRawRouteVector &startVector = (*rawRoute)->m_data.getVector(current->getRawRoutePos());
    const TGdbRawRouteVector &endVector = (*rawRoute)->m_data.getVector(current->getRawRoutePos() + (unsigned short)current->getRawRouteCount());
    CGdbTileGeometry geometry(&tile->m_data);
    geometry.setElement((const TGdbBagElement *)element);
    int startIndex = -1;
    int endIndex = -1;
    int startX = startVector.m_x;
    int startY = startVector.m_y;
    int endX = endVector.m_x;
    int endY = endVector.m_y;
    short startDirection = -1;
    short endDirection = -1;
    geometry.findNearestNode(firstNode, lastNode, startX, startY, startDirection, startIndex);
    geometry.findNearestNode(firstNode, lastNode, endX, endY, endDirection, endIndex);
    if (startIndex < endIndex) {
        current->setDirection(1);
    } else if (startIndex > endIndex) {
        current->setDirection(0);
    } else {
        geometry.restart();
        int nodeX = 0;
        int nodeY = 0;
        for (int i = 0; i <= startIndex; i++) {
            int isOk = geometry.getNextPoint(nodeX, nodeY);
            if (!isOk) {
                GN_LIGHT_ASSERT(isOk, &traceNearest, GnError, 1113, s_ok, (s_canNotAccessIteratorNext));
                return 0;
            }
        }
        if (absValue(startX - nodeX) + absValue(startY - nodeY) <= absValue(endX - nodeX) + absValue(endY - nodeY))
            current->setDirection(1);
        else
            current->setDirection(0);
    }
    CGdbLineRef::operator=(*current);
    return 1;
}

static inline int isEqual(int first, int second) { return first == second; }

int getSegmentDistance(const int x, const int y, int x1, int y1, int x2, int y2)
{
    if (isEqual(x1, x2) & isEqual(y1, y2))
        return absValue(x - x1) + absValue(y - y1);
    if (absValue(x1 - x2) > absValue(y1 - y2)) {
        int firstX = x1;
        int firstY = y1;
        int lastX = x2;
        int lastY = y2;
        if (x1 > x2) {
            firstX = x2;
            firstY = y2;
            lastX = x1;
            lastY = y1;
        }
        if (x <= firstX)
            return absValue(x - firstX) + absValue(y - firstY);
        if (x >= lastX)
            return absValue(x - lastX) + absValue(y - lastY);
        return absValue(y1 + (y2 - y1) * (x - x1) / (x2 - x1) - y);
    } else {
        int firstX = x1;
        int firstY = y1;
        int lastX = x2;
        int lastY = y2;
        if (y1 > y2) {
            firstX = x2;
            firstY = y2;
            lastX = x1;
            lastY = y1;
        }
        if (y <= firstY)
            return absValue(x - firstX) + absValue(y - firstY);
        if (y >= lastY)
            return absValue(x - lastX) + absValue(y - lastY);
        return absValue(x1 + (x2 - x1) * (y - y1) / (y2 - y1) - x);
    }
}
