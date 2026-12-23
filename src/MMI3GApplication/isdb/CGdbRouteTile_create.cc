/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _ZN18CHeapObjectPointerC2EP11CHeapObject=0x08cc48a0 _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN19CGdbRawRoutePointerC1Ev=0x08c90248 _ZN13CGdbRouteTileC1Ej=0x08cb75e4 _ZN24CGdbRoutePartDescriptionC1Ev=0x08cb7570 _ZN24CGdbRoutePartDescriptionD1Ev=0x08cb7598 _ZN19CGdbRouteKnotKillerD1Ev=0x08cba8ac _ZN19CGdbRouteKnotKillerC1EiijPK19CGdbRawRoutePointerPP20TGdbRouteContentLinejRK18TGdbRouteRectanglei=0x08cba878 */
#include "CGdbRouteTile.h"
#include "CGdbRouteMatcher.h"
#include "CGdbRouteTileContent.h"
#include "CGdbRouteTileCreator.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceCreate __asm__("d_098215d4");
extern const char textTilePtr[] __asm__("s_098214ec");
extern const char textTilePointerIsNull[] __asm__("s_098214f4");
extern const char textRawRouteNotAvailable[] __asm__("s_0982150c");
extern const char textRawRoute[] __asm__("s_0982153c");
extern const char textBagNotAvailable[] __asm__("s_09821548");
extern const char textBagPtr[] __asm__("s_09821574");
extern const char textLineOverflow[] __asm__("s_0982157c");
extern const char textNumLines[] __asm__("s_09821590");

extern CGdbRouteTileCreator routeTileCreator __asm__("d_09d0afa8");

void addRoutePart(const CGdbRoutePartDescription &part, const CGdbElementBagPointer &bag) __asm__("FUN_08cb8174");

static inline CGdbRouteTileContent &getContent(CGdbRouteTile *tile)
{
    return *(CGdbRouteTileContent *)&tile->m_header;
}

CGdbRouteTilePointer CGdbRouteTile::create(const CRouteIdentifier &identifier, const CGdbTilePointer &tilePtr,
                                           CGdbRouteAdministration &administration, CGdbRouteMatcher &matcher, CGdb *gdb)
{
    CGnTraceScope trace(&traceCreate);
    if (!tilePtr.isValid())
        GN_ASSERT(&traceCreate, GnError, 75, textTilePtr, (textTilePointerIsNull));
    if (!tilePtr.isValid())
        return CGdbRouteTilePointer();
    CGdbRawRoutePointer rawRoute;
    administration.GetRawRoute(identifier, rawRoute);
    if (!rawRoute.isValid())
        GN_ASSERT(&traceCreate, GnError, 86, textRawRoute, (textRawRouteNotAvailable));
    if (!rawRoute.isValid())
        return CGdbRouteTilePointer();
    CGdbElementBagPointer bagPtr = tilePtr->getElementBag(1);
    if (!bagPtr.isValid())
        GN_ASSERT(&traceCreate, GnError, 96, textBagPtr, (textBagNotAvailable));
    if (!bagPtr.isValid())
        return CGdbRouteTilePointer();
    CHeapLock lock(routeTileCreator.m_mutex);
    CGnTraceNull debug;
    routeTileCreator.clear();
    matcher.startRouteDrawing(identifier, administration, tilePtr->getLevel(), 1);
    matcher.setVisibleBox(tilePtr->m_data.getLeft(), tilePtr->m_data.getBottom(), tilePtr->m_data.getRight(),
                          tilePtr->m_data.getTop());
    int isComplete = matcher.isRouteComplete();
    CGdbRoutePartDescription part;
    matcher.setTile(tilePtr, bagPtr);
    for (int isFound = matcher.getFirstRoutePart(part); isFound; isFound = matcher.getNextRoutePart(part))
        addRoutePart(part, bagPtr);
    matcher.clearTile();
    int currentPoint = -1;
    for (int isFound = matcher.getFirstUnconvertedRoutePart(part); isFound;
         isFound = matcher.getNextUnconvertedRoutePart(part)) {
        if (currentPoint < 0 && (part.m_40 < 8 || part.m_40 > 9))
            currentPoint = (unsigned short)part.m_firstRawRouteIndex;
        addRoutePart(part, bagPtr);
    }
    matcher.finishRouteDrawing();
    TGdbRouteRectangle rectangle;
    rectangle.m_left = tilePtr->m_data.getLeft();
    rectangle.m_bottom = tilePtr->m_data.getBottom();
    rectangle.m_right = tilePtr->m_data.getRight();
    rectangle.m_top = tilePtr->m_data.getTop();
    CGdbRouteKnotKiller knotKiller(tilePtr->getLevel(), tilePtr->m_gdb->m_levelAmount - 1,
                                   tilePtr->m_gdb->getLevel(tilePtr->getLevel())->m_48, &rawRoute,
                                   (TGdbRouteContentLine **)&routeTileCreator.m_lines, routeTileCreator.m_lineAmount, rectangle, 1);
    knotKiller.slimRoute();
    unsigned numLines = routeTileCreator.m_lineAmount + routeTileCreator.m_hasExtraVectorAtStart;
    if (!(numLines < 65536))
        GN_ASSERT(&traceCreate, GnError, 181, textNumLines, (textLineOverflow, numLines));
    CGnTraceNull debug2;
    unsigned size = (numLines * 4 + routeTileCreator.m_pointAmount) * 4;
    CGdbRouteTile *tile = new (gdb->m_management, size) CGdbRouteTile(tilePtr->getId());
    if (tile) {
        TGdbRouteTileLine *lines = (TGdbRouteTileLine *)(tile + 1);
        getContent(tile).setLineArray((TGdbRouteContentLine *)lines, numLines);
        if (routeTileCreator.m_hasExtraVectorAtStart)
            *lines++ = routeTileCreator.m_extraLine;
        unsigned index;
        for (index = 0; index < routeTileCreator.m_lineAmount; index++)
            lines[index] = routeTileCreator.m_lines[index];
        if (routeTileCreator.m_pointAmount) {
            int *points = (int *)(lines + routeTileCreator.m_lineAmount);
            for (index = 0; index < routeTileCreator.m_pointAmount; index++)
                points[index] = routeTileCreator.m_points[index];
            getContent(tile).setPointArray(points, routeTileCreator.m_pointAmount / 2);
        }
        getContent(tile).setRawRouteRange(routeTileCreator.m_firstRawRouteIndex, routeTileCreator.m_lastRawRouteIndex);
        TGdbRouteTileBox box;
        box.m_left = tilePtr->m_data.getLeft();
        box.m_bottom = tilePtr->m_data.getBottom();
        box.m_right = tilePtr->m_data.getRight();
        box.m_top = tilePtr->m_data.getTop();
        getContent(tile).setBox(box);
        if (currentPoint >= 0)
            getContent(tile).setCurrentPoint(currentPoint);
        getContent(tile).setIsComplete(isComplete);
    }
    return CGdbRouteTilePointer(tile);
}
