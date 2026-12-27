/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN18CHeapObjectPointerC2ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC1ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC2EP11CHeapObject=0x08cc48a0 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointer=0x08cc48b4 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuei=0x08cc48cc _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN18CHeapObjectPointerD1Ev=0x08cc4900 _ZN11CDataBufferC1Ei=0x0924b5dc _ZN11CDataBufferD1Ev=0x0924b5ec _ZN14CBlockIteratorC1EPKvj=0x080b625e _ZN22CHeapObjectBasePointerC1Ev=0x080b8be0 _ZN22CHeapObjectBasePointerD1Ev=0x080b8bec _ZN17CGdbRefTableEntryC1Ev=0x08cb7080 _ZN17CGdbRefTableEntryD1Ev=0x08cb709c memset=0x0804b7cc memcpy=0x08049910 sprintf=0x0804bf58 strcpy=0x08048cd0 _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _ZN17CGdbRoutePositionC1Ev=0x08cc2860 _ZN21CGdbCoordinateRectSetC1Ev=0x08cae8e8 _ZN19CGdbRawRoutePointerC1Ev=0x08c90248 _ZN20CGdbConvRoutePointerC1Ev=0x08c901b4 _ZN24CGdbConvRouteRefIteratorC1Ev=0x08cbf568 _ZN16CGdbLineRefCacheC1Ei=0x08cad804 _ZN11CGdbLineRefC1Ev=0x08cadd54 _ZN13CGdbRefFinderC1ERK17TGdbRefFinderLinesP11CGdbLineRefiP4CGdbP16CGdbLineRefCache=0x08cb6540 _ZN16CGdbRouteMatcherC1EP4CGdb=0x08cb8a7c */
#include "CGdbRouteMatcher.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceStartRouteDrawing __asm__("d_0982222c");
extern const CGnTraceContext traceFinishRouteDrawing __asm__("d_09822238");
extern const CGnTraceContext traceTileBag __asm__("d_09822244");
extern const CGnTraceContext traceTileWait __asm__("d_09822250");
extern const CGnTraceContext traceTileElementBag __asm__("d_0982225c");
extern const CGnTraceContext traceFindRaw __asm__("d_09822280");
extern const CGnTraceContext traceRawElement __asm__("d_0982228c");
extern const CGnTraceContext traceRawElementPos __asm__("d_09822298");
extern const CGnTraceContext traceCurrentRaw __asm__("d_098222a4");
extern const CGnTraceContext traceCurrentType __asm__("d_098222b0");
extern const CGnTraceContext traceCurrentStreet __asm__("d_098222bc");
extern const CGnTraceContext traceCurrentTile __asm__("d_098222c8");
extern const CGnTraceContext traceNextTile __asm__("d_09822304");
extern const CGnTraceContext traceNextPart __asm__("d_09822310");
extern const char s_routePointerGetUseReference0[] __asm__("s_09821a98");
extern const char s_invalidRoutePointer[] __asm__("s_09821ac0");
extern const char s_mIteratorGetRouteGetUseReference1[] __asm__("s_09821b00");
extern const char s_bagPtrCGdbTileElementBagPointerBagPtrMBagPtr[] __asm__("s_09821b64");
extern const char s_invalidBagPointer[] __asm__("s_09821ba0");
extern const char s_mWaitForData[] __asm__("s_09821bb4");
extern const char s_invalidWaitForData[] __asm__("s_09821bc4");
extern const char s_bagPtr[] __asm__("s_09821bdc");
extern const char s_mNumberOfCurrentReferences1MNumberOfCurrentReferences2[] __asm__("s_09821cb0");
extern const char s_invalidCoordinates[] __asm__("s_09821cf8");
extern const char s_mRawRoute[] __asm__("s_09821dbc");
extern const char s_noRawRoute[] __asm__("s_09821dc8");
extern const char s_rawRoutePos0RawRoutePosMRawRouteGetVectorAmount[] __asm__("s_09821dd8");
extern const char s_invalidThings[] __asm__("s_09821e18");
extern const char s_rpdMRoutePartTypeGdbRoutePartTypeRawLayer1Rpd[] __asm__("s_09821e60");
extern const char s_noTileIdAssigned[] __asm__("s_09821ec8");
extern const char s_mGdbLevel0MIteratorM[] __asm__("s_09821edc");
extern const char s_invalidStreetData[] __asm__("s_09821f48");
extern const char s_mTilePtrMIteratorMAkt[] __asm__("s_09821f5c");
extern const char s_invalidTileLink[] __asm__("s_09821fa8");
extern const char s_mTilePtr[] __asm__("s_09822100");
extern const char s_tilePointerNotSet[] __asm__("s_09822158");
extern const char s_rpdMBagRpdMX1[] __asm__("s_09822170");
extern const char s_yetAnotherWeirdAssertionYAWA[] __asm__("s_098221ac");

static inline int isNoneOf(const CGdbElementBagPointer &bag, const CGdbElementBagPointer &first,
                           const CGdbElementBagPointer &second)
{
    return !(bag == first || bag == second);
}

static inline int isLastVector(const CGdbRoutePosition *position, const CGdbRawRouteData &data)
{
    int rawPos = position->m_rawPos;
    int last = data.getVectorAmount() - 1;
    return rawPos >= last - 1 && position->m_x == data.getVector(last).m_x &&
           position->m_y == data.getVector(last).m_y;
}

void CGdbRouteMatcher::startRouteDrawing(const CRouteIdentifier &identifier, CGdbRouteAdministration &administration,
                                         int level, int waitForData)
{
    CGnTraceScope trace(&traceStartRouteDrawing);
    CGdbConvRoutePointer route;
    m_level = level;
    m_waitForData = waitForData;
    m_visibleBox.m_left = 0;
    m_visibleBox.m_bottom = 0;
    m_visibleBox.m_right = 0;
    m_visibleBox.m_top = 0;
    administration.GetRawRoute(identifier, m_rawRoute);
    if (!m_rawRoute.isValid())
        return;
    route = m_rawRoute->getConvRoute(level);
    if (!route.isValid()) {
        if (!m_emptyRoute.isValid())
            m_emptyRoute = CGdbConvRoute::create(2, m_gdb);
        route = m_emptyRoute;
    }
    m_iterator.setRoute(route, m_rawRoute->m_data.getVectorAmount() - 1);
    if (!route.isValid()) {
        m_rawRoute = CGdbRawRoutePointer();
        return;
    }
    if (((CGdbConvRoute *)route.m_object)->m_44 != 0)
        GN_ASSERT(&traceStartRouteDrawing, GnError, 135, s_routePointerGetUseReference0, (s_invalidRoutePointer));
    ((CGdbConvRoute *)route.m_object)->m_44++;
    if (m_rawRoute->m_hasLastPosition) {
        m_lastRawPos = m_rawRoute->getLastPosition(m_lastX, m_lastY);
    } else {
        m_lastX = 0;
        m_lastRawPos = -1;
        m_lastY = 0;
    }
    if (m_useLastPosition && m_lastRawPos >= 0 && (m_lastX | m_lastY)) {
        m_start.set(m_lastRawPos, m_rawRoute->m_data.m_id, m_lastX, m_lastY);
        m_start.setTolerance(0);
        m_startId = 0;
        m_startPosition = &m_start;
    } else {
        if (m_startPosition)
            m_startId = 0;
        else
            m_startId = m_rawRoute->m_data.getStartId();
        if (!m_startPosition || (m_startPosition->m_rawPos <= 0 && m_startPosition->m_x == m_rawRoute->m_data.getVectors()->m_x &&
                                 m_startPosition->m_y == m_rawRoute->m_data.getVectors()->m_y)) {
            m_start.set(0, m_rawRoute->m_data.m_id, m_rawRoute->m_data.getEntryPosition());
            m_startPosition = &m_start;
        }
    }
    if (m_endPosition)
        m_destinationId = 0;
    else
        m_destinationId = m_rawRoute->m_data.getDestinationId();
    if (!m_endPosition || isLastVector(m_endPosition, m_rawRoute->m_data)) {
        int last = m_rawRoute->m_data.getVectorAmount() - 2;
        int rawRouteId = m_rawRoute->m_data.m_id;
        const TGdbRoutePosition &exit = m_rawRoute->m_data.getExitPosition();
        m_end.set(last, rawRouteId, exit);
        m_endPosition = &m_end;
    } else if (m_endPosition->m_rawPos <= 0) {
        m_startId = 0;
    }
    if (m_endPosition && !m_endPosition->findOnRoute(route))
        m_endPosition = 0;
    if (m_startPosition && !m_startPosition->findOnRoute(route))
        m_startPosition = 0;
    m_convertedTiles.clear();
    m_unconvertedTiles.clear();
    m_cache.clear();
    m_lastRawVector = 0;
}

void CGdbRouteMatcher::finishRouteDrawing()
{
    CGnTraceScope trace(&traceFinishRouteDrawing);
    if (m_iterator.getRoutePointer().isValid()) {
        if (((CGdbConvRoute *)m_iterator.getRoutePointer().m_object)->m_44 != 1)
            GN_ASSERT(&traceFinishRouteDrawing, GnError, 241, s_mIteratorGetRouteGetUseReference1, (s_invalidRoutePointer));
        ((CGdbConvRoute *)m_iterator.getRoutePointer().m_object)->m_44--;
        m_iterator.getRoutePointer() = CGdbConvRoutePointer();
    }
    m_rawRoute = CGdbRawRoutePointer();
    m_startPosition = 0;
    m_endPosition = 0;
}

void CGdbRouteMatcher::setTile(const CGdbTilePointer &tile, const CGdbElementBagPointer &bag)
{
    if (!tile->hasExternalData())
        m_convertedTiles.add(tile->m_data.getLeft(), tile->m_data.getBottom(), tile->m_data.getRight(), tile->m_data.getTop());
    m_tile = tile;
    m_bag = bag;
    m_referenceAmount = 0;
    m_nextReference = -1;
    m_currentReference = -1;
}

void CGdbRouteMatcher::clearTile()
{
    m_tile = CGdbTilePointer();
    m_bag = CGdbElementBagPointer();
}

int CGdbRouteMatcher::isVisible(int x1, int y1, int x2, int y2, int margin) const
{
    if (m_visibleBox.m_left < m_visibleBox.m_right && m_visibleBox.m_bottom < m_visibleBox.m_top) {
        if ((x1 < m_visibleBox.m_left - margin && x2 < m_visibleBox.m_left - margin) ||
            (x1 >= m_visibleBox.m_right + margin && x2 >= m_visibleBox.m_right + margin) ||
            (y1 < m_visibleBox.m_bottom - margin && y2 < m_visibleBox.m_bottom - margin) ||
            (y1 >= m_visibleBox.m_top + margin && y2 >= m_visibleBox.m_top + margin))
            return 0;
    }
    return 1;
}

int CGdbRouteMatcher::getTileBagAndElement(const CGdbLineRef &reference, CGdbTilePointer &tile,
                                           CGdbElementBagPointer &bag, const TGdbBagElement *&element)
{
    element = 0;
    if (m_tile.isValid() && m_tile->getId() == reference.getTileId()) {
        tile = m_tile;
        bag = m_bag;
        if (isNoneOf(bag, CGdbElementBagPointer(), m_bag))
            GN_LIGHT_ASSERT(false, &traceTileBag, GnError, 660, s_bagPtrCGdbTileElementBagPointerBagPtrMBagPtr, (s_invalidBagPointer));
    } else {
        tile = m_gdb->getTileForId(reference.getTileId(), m_waitForData, 0);
        if (!tile.isValid()) {
            GN_LIGHT_ASSERT(!m_waitForData, &traceTileWait, GnError, 668, s_mWaitForData, (s_invalidWaitForData));
            return 0;
        }
        bag = tile->getElementBag(1);
        GN_LIGHT_ASSERT(bag.isValid(), &traceTileElementBag, GnError, 673, s_bagPtr, (s_invalidBagPointer));
        if (!bag.isValid())
            return 0;
    }
    element = ((CGdbElementBag *)bag.m_object)->m_elements.getElement(reference.getElementIndex());
    return element != 0;
}

int CGdbRouteMatcher::findRawRouteElementByCoord(int rawRoutePos, int isMetaRoute, CGdbRoutePartDescription &part)
{
    TGdbRawRouteVector &first = m_rawRoute->m_data.getWritableVector(rawRoutePos);
    TGdbRawRouteVector &second = m_rawRoute->m_data.getWritableVector(rawRoutePos + 1);
    unsigned twid = first.m_twid;
    if (!twid)
        return 0;
    if (!isVisible(first.m_x, first.m_y, second.m_x, second.m_y, 1))
        return 0;
    TGdbRefFinderLine line;
    line.m_isOdd = twid & 1;
    line.m_twid = twid & ~1;
    line.m_x1 = first.m_x;
    line.m_y1 = first.m_y;
    line.m_x2 = second.m_x;
    line.m_y2 = second.m_y;
    CGdbRefFinder finder(line, m_level, m_references, 2, m_gdb, &m_cache);
    int options = 0;
    if (isMetaRoute)
        options = 4;
    if (m_waitForData)
        options |= 1;
    if (finder.findByCoord(options, m_referenceAmount) & CGdbRefFinder::ResultError)
        return 0;
    GN_LIGHT_ASSERT(m_referenceAmount == 1 || m_referenceAmount == 2, &traceFindRaw, GnError, 519, s_mNumberOfCurrentReferences1MNumberOfCurrentReferences2, (s_invalidCoordinates));
    m_references[0].setRawRouteRange(rawRoutePos, 1);
    m_references[1].setRawRouteRange(rawRoutePos, 1);
    m_currentReference = 0;
    if (!getElementFromReference(m_references[0], part, 1))
        return 0;
    if (m_referenceAmount > 1)
        m_nextReference = 1;
    part.m_40 = 6;
    return 1;
}

int CGdbRouteMatcher::clipRoutePart(CGdbRoutePartDescription &part)
{
    if (m_startPosition) {
        int result = m_startPosition->checkRoutePart(part, *this, m_iterator.getRoutePointer(),
                                                     m_iterator.getCurrentUnsortedPosition(), m_iterator.getCurrentRawPos(),
                                                     m_iterator.getNextPosition(), m_references, m_referenceAmount,
                                                     m_currentReference, 1);
        if (result < 0)
            return 0;
        if (result == 0 && m_startPosition->m_nodeIndex >= 0)
            part.clipStartPoint(m_startPosition->m_nodeIndex, m_startPosition->m_matchedX, m_startPosition->m_matchedY);
    }
    if (m_endPosition) {
        int result = m_endPosition->checkRoutePart(part, *this, m_iterator.getRoutePointer(),
                                                   m_iterator.getCurrentUnsortedPosition(), m_iterator.getCurrentRawPos(),
                                                   m_iterator.getNextPosition(), m_references, m_referenceAmount,
                                                   m_currentReference, -1);
        if (result > 0)
            return 0;
        if (result == 0 && m_endPosition->m_nodeIndex >= 0)
            part.clipEndPoint(m_endPosition->m_nodeIndex, m_endPosition->m_matchedX, m_endPosition->m_matchedY);
    }
    return 1;
}

void CGdbRouteMatcher::getElementFromRawRoute(int rawRoutePos, CGdbRoutePartDescription &part)
{
    if (!m_rawRoute.isValid()) {
        GN_LIGHT_ASSERT(m_rawRoute.isValid(), &traceRawElement, GnError, 1130, s_mRawRoute, (s_noRawRoute));
        return;
    }
    GN_LIGHT_ASSERT(rawRoutePos >= 0 && rawRoutePos < m_rawRoute->m_data.getVectorAmount() - 1, &traceRawElementPos, GnError, 1134, s_rawRoutePos0RawRoutePosMRawRouteGetVectorAmount, (s_invalidThings));
    const TGdbRawRouteVector &first = m_rawRoute->m_data.getVector(rawRoutePos);
    const TGdbRawRouteVector &second = m_rawRoute->m_data.getVector(rawRoutePos + 1);
    part.m_bagElement = 0;
    part.m_tile.clear();
    part.m_bag.clear();
    part.m_nodeStart = 0;
    part.m_nodeEnd = 1;
    part.m_x1 = first.m_x;
    part.m_y1 = first.m_y;
    part.m_x2 = second.m_x;
    part.m_y2 = second.m_y;
    part.m_40 = 1;
    part.m_isStartClipped = 0;
    part.m_isEndClipped = 0;
    part.m_direction = 1;
    part.m_firstRawRouteIndex = rawRoutePos;
    part.m_numberOfRawRouteVectors = 1;
}

int CGdbRouteMatcher::getCurrentElementInTile(CGdbRoutePartDescription &part)
{
    if (!m_rawRoute.isValid()) {
        GN_LIGHT_ASSERT(m_rawRoute.isValid(), &traceCurrentRaw, GnError, 385, s_mRawRoute, (s_noRawRoute));
        return 0;
    }
    if (m_iterator.isRawRouteReference()) {
        int rawRoutePos = m_iterator.getCurrentRawPos();
        if (m_level == 0 && m_iterator.needsCoordinateSearch() &&
            findRawRouteElementByCoord(rawRoutePos, m_iterator.isMetaRoute(), part))
            return 1;
        getElementFromRawRoute(rawRoutePos, part);
        if (m_iterator.isMetaRoute()) {
            part.m_40 = 5;
        } else if (m_iterator.isRawRouteReference() && m_iterator.isRawRouteCountUnknown() && m_iterator.getTileId() == -1) {
            GN_LIGHT_ASSERT(part.m_40 == 1 || part.m_40 == 2, &traceCurrentType, GnError, 416, s_rpdMRoutePartTypeGdbRoutePartTypeRawLayer1Rpd, (s_noTileIdAssigned));
        } else {
            GN_LIGHT_ASSERT(m_level > 0 || m_iterator.isUnresolvable() || (part.m_x1 == part.m_x2 && part.m_y1 == part.m_y2),
                            &traceCurrentStreet, GnError, 422, s_mGdbLevel0MIteratorM, (s_invalidStreetData));
            part.m_40 = 3;
        }
        if (rawRoutePos == m_rawRoute->m_data.getVectorAmount() - 2) {
            part.m_x2 = m_rawRoute->m_data.getExitPosition().m_matched.m_x;
            part.m_y2 = m_rawRoute->m_data.getExitPosition().m_matched.m_y;
        }
    } else {
        GN_LIGHT_ASSERT(m_tile.isValid() && m_iterator.getTileId() == m_tile->getId(), &traceCurrentTile, GnError, 435, s_mTilePtrMIteratorMAkt, (s_invalidTileLink));
        if (!getElementFromReference(m_iterator, part, 1))
            return 0;
    }
    return 1;
}

int CGdbRouteMatcher::getNextRoutePart(CGdbRoutePartDescription &part)
{
    do {
        if (m_nextReference >= 0) {
            m_currentReference = m_nextReference;
            if (!getElementFromReference(m_references[m_nextReference], part, 1))
                return 0;
            part.m_40 = 6;
            if (++m_nextReference >= m_referenceAmount)
                m_nextReference = -1;
        } else {
            if (!m_iterator.moveToNext(m_tile.isValid() ? m_tile->getId() : -1))
                return 0;
            if (!getCurrentElementInTile(part))
                return 0;
            if (!m_tile.isValid() && m_endPosition && m_iterator.getCurrentRawPos() > m_endPosition->m_rawPos)
                return 0;
        }
    } while (!clipRoutePart(part));
    return 1;
}

int CGdbRouteMatcher::getFirstRoutePart(CGdbRoutePartDescription &part)
{
    CGnTraceNull enter, tile, route, position, reference;
    if (!m_rawRoute.isValid() || !m_iterator.getRoutePointer().isValid())
        return 0;
    if (!m_iterator.findFirst(m_tile->getId()))
        return 0;
    if (!((CGdbConvRoute *)m_iterator.getRoutePointer().m_object)->isForRawRoute(m_rawRoute->m_data.m_id))
        return 0;
    m_referenceAmount = 0;
    m_nextReference = -1;
    m_currentReference = -1;
    if (!getCurrentElementInTile(part))
        return 0;
    if (clipRoutePart(part))
        return 1;
    return getNextRoutePart(part);
}

int CGdbRouteMatcher::getNextUnconvertedRoutePart(CGdbRoutePartDescription &part)
{
    for (;;) {
        if (!m_rawRoute.isValid())
            return 0;
        GN_LIGHT_ASSERT(!m_tile.isValid(), &traceNextTile, GnError, 772, s_mTilePtr, (s_tilePointerNotSet));
        if (!m_endState && !getNextRoutePart(part))
            return getEndRoutePart(part);
        if (m_endState || !skipRawRouteElementsByCoordBoundings(part))
            return getEndRoutePart(part);
        GN_LIGHT_ASSERT(part.m_bag.isValid() || ((part.m_x1 || part.m_y1) && (part.m_x2 || part.m_y2)), &traceNextPart, GnError, 783, s_rpdMBagRpdMX1, (s_yetAnotherWeirdAssertionYAWA));
        if (clipRoutePart(part) && (part.m_bag.isValid() || isVisible(part.m_x1, part.m_y1, part.m_x2, part.m_y2, 1)))
            return 1;
    }
}

CGdbRouteMatcher::CGdbRouteMatcher(CGdb *gdb)
    : m_gdb(gdb), m_cache(150)
{
    m_level = 0;
    m_tile = CGdbTilePointer();
    m_bag = CGdbElementBagPointer();
    m_waitForData = 1;
    m_24 = 1;
    m_useLastPosition = 0;
    m_lastRawVector = 0;
    m_referenceAmount = 0;
    m_nextReference = -1;
    m_currentReference = -1;
    m_lastX = 0;
    m_lastY = 0;
    m_startPosition = 0;
    m_endPosition = 0;
    m_visibleBox.m_left = 0;
    m_visibleBox.m_bottom = 0;
    m_visibleBox.m_right = 0;
    m_visibleBox.m_top = 0;
    m_lastRawVector = 0;
    m_visibleBlock = 0;
    m_lastRawPos = 0;
    m_endState = 0;
    m_startId = 0;
    m_destinationId = 0;
}

extern const CGnTraceContext traceFirstRaw __asm__("d_0982231c");
extern const CGnTraceContext traceFirstPart __asm__("d_09822328");
extern const char s_false[] __asm__("s_09821c1c");
extern const char s_noRawVectorsFoundAtAll[] __asm__("s_0982220c");

int CGdbRouteMatcher::getFirstUnconvertedRoutePart(CGdbRoutePartDescription &part)
{
    CGdbConvRoutePointer route(m_iterator.getRoutePointer());
    if (!m_rawRoute.isValid() || !route.isValid())
        return 0;
    if (!((CGdbConvRoute *)route.m_object)->isForRawRoute(m_rawRoute->m_data.m_id))
        return 0;
    m_tile = CGdbTilePointer();
    CGnTraceNull enter, tile, position, reference, amount;
    m_lastRawVector = m_rawRoute->m_data.getVectorAmount() - 1;
    m_endState = 0;
    m_visibleBlock = -1;
    m_iterator.setRawVectorAmount(m_lastRawVector);
    m_referenceAmount = 0;
    m_nextReference = -1;
    m_currentReference = -1;
    if (m_unconvertedTiles.isEmpty()) {
        if (!m_iterator.moveToRest())
            return getEndRoutePart(part);
    } else if (!m_iterator.moveToFirst()) {
        GN_LIGHT_ASSERT(false, &traceFirstRaw, GnError, 736, s_false, (s_noRawVectorsFoundAtAll));
        return getEndRoutePart(part);
    }
    if (!getCurrentElementInTile(part))
        return 0;
    GN_LIGHT_ASSERT(part.m_bag.isValid() || ((part.m_x1 || part.m_y1) && (part.m_x2 || part.m_y2)), &traceFirstPart, GnError, 746, s_rpdMBagRpdMX1, (s_yetAnotherWeirdAssertionYAWA));
    if (!skipRawRouteElementsByCoordBoundings(part) || !clipRoutePart(part) || !(part.m_bag.isValid() || isVisible(part.m_x1, part.m_y1, part.m_x2, part.m_y2, 1)))
        return getNextUnconvertedRoutePart(part);
    return 1;
}
