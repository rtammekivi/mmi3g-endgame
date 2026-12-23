/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN11CGdbLineRefC1Ev=0x08cadd54 _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN18CHeapObjectPointerD1Ev=0x08cc48ec _ZN16CGdbTileGeometryC1EPK12CGdbTileData=0x092533f0 _ZN16CGdbTileGeometryD1Ev=0x09250d14 abs=0x0804cdac */
#include "CGdb.h"
#include "CGdbRefFinder.h"
#include "CGdbRouteMatcher.h"
#include "CGdbTileElement.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceMatchPosition __asm__("d_0981fba8");
extern const char s_empty[] __asm__("s_0981f3fc");
extern const char s_false[] __asm__("s_0981f570");
extern const char s_zero[] __asm__("s_0981f954");
extern const char s_firstLineIndex[] __asm__("s_0981f958");
extern const char s_lastLineIndex[] __asm__("s_0981f98c");
extern const char s_elemMForm[] __asm__("s_0981f9c0");
extern const char s_newDistance[] __asm__("s_0981f9f0");
extern const char s_highPrecisionFailed[] __asm__("s_0981fa04");

int absolute(int value) __asm__("abs");
int limit(int value, int minimum, int maximum) __asm__("FUN_08cb3368");
int getElementName(const TGdbBagElement *element, const CGdbElementBag::Elements *elements, int isLong,
                   char *name, int maximum, char *type) __asm__("FUN_0924f74c");

static inline int getMinimum(int first, int second)
{
    if (first < second)
        return first;
    return second;
}

static inline int getMaximum(int first, int second)
{
    if (first > second)
        return first;
    return second;
}

int CGdb::matchPosition(const TGdbRefFinderLine &line, short level, int &x, int &y, short &direction, char *name,
                        int loadAndWait, CGdbLineRefCache *cache, TGdbPosition *precise)
{
    enum { MaximumReferences = 200, MaximumNameLength = 80, FormLine = 1, TypeInaccessible = 10 };

    CGnTraceScope trace(&traceMatchPosition);
    if (!getLevel(level))
        return 0;
    if (name)
        *name = 0;
    CGdbLineRef references[MaximumReferences];
    int amount = findGdbReferences(this, line, level, references, MaximumReferences, loadAndWait, cache);
    if (amount > MaximumReferences)
        amount = MaximumReferences;
    else if (amount < 0)
        return 0;
    else if (amount == 0)
        return 0;
    int oldX = x;
    int oldY = y;
    short oldDirection = direction;
    int bestDistance = (absolute(line.m_x1 - line.m_x2) + absolute(line.m_y1 - line.m_y2)) * 5 + 1000;
    for (int index = 0; index < amount; index++) {
        const CGdbLineRef &reference = references[index];
        if (reference.isRawRouteReference()) {
            GN_ASSERT(&traceMatchPosition, GnError, 1771, s_zero, (s_empty));
            int left = getMinimum(line.m_x1, line.m_x2);
            int right = getMaximum(line.m_x1, line.m_x2);
            int nearestX = limit(oldX, left, right);
            int bottom = getMinimum(line.m_y1, line.m_y2);
            int top = getMaximum(line.m_y1, line.m_y2);
            int nearestY = limit(oldY, bottom, top);
            int distance = absolute(nearestX - oldX) + absolute(nearestY - oldY);
            if (distance < bestDistance) {
                bestDistance = distance;
                x = nearestX;
                y = nearestY;
                direction = oldDirection;
            }
            continue;
        }
        CGdbTilePointer tile = getTileForId(reference.getTileId(), loadAndWait, 0);
        if (!tile.isValid() || tile->m_type == TypeInaccessible)
            return 0;
        CGdbElementBagPointer bag = tile->getElementBag(1);
        if (!bag.isValid())
            return 0;
        int elementIndex = reference.getElementIndex();
        const CGdbElementBag::Elements &elements = ((CGdbElementBag *)bag.m_object)->m_elements;
        if (elementIndex < elements.getFirstLineIndex() || elementIndex > elements.getLastLineIndex()) {
            if (!(elementIndex >= elements.getFirstLineIndex()))
                GN_ASSERT(&traceMatchPosition, GnError, 1819, s_firstLineIndex, (s_empty));
            if (!(elementIndex <= ((CGdbElementBag *)bag.m_object)->m_elements.getLastLineIndex()))
                GN_ASSERT(&traceMatchPosition, GnError, 1820, s_lastLineIndex, (s_empty));
            return 0;
        }
        const TGdbBagElement *element = elements.getElement(elementIndex);
        if (((const TGdbTileElement *)element)->m_form != FormLine) {
            GN_ASSERT(&traceMatchPosition, GnError, 1827, s_elemMForm, (s_empty));
            return 0;
        }
        CGdbTileGeometry geometry(&tile->m_data);
        geometry.setElement(element);
        geometry.start();
        int nearestX = oldX;
        int nearestY = oldY;
        CGdbDirection nearestDirection;
        nearestDirection.m_angle = oldDirection;
        int nodeIndex;
        int distance = geometry.findNearestNode(reference.getFirstPoint(), reference.getLastPoint(), nearestX, nearestY, nearestDirection.m_angle, nodeIndex);
        if (!(distance >= 0))
            GN_ASSERT(&traceMatchPosition, GnError, 1842, s_newDistance, (s_empty));
        if (distance < 0)
            continue;
        if (distance < bestDistance) {
            bestDistance = distance;
            x = nearestX;
            y = nearestY;
            direction = nearestDirection.m_angle;
            if (precise) {
                if (!geometry.findPrecisePosition(x, y, nodeIndex, &precise->m_x, &precise->m_y)) {
                    GN_ASSERT(&traceMatchPosition, GnError, 1858, s_false, (s_highPrecisionFailed));
                    precise->m_x = 0;
                    precise->m_y = 0;
                }
            }
            if (name) {
                char type = 0;
                const CGdbElementBag::Elements &nameElements = ((CGdbElementBag *)bag.m_object)->m_elements;
                if (!getElementName(element, &nameElements, hasLongNames(), name, MaximumNameLength, &type))
                    *name = 0;
            }
        }
    }
    direction = 360 - direction;
    if (direction > 359)
        direction -= 360;
    else if (direction < 0)
        direction += 360;
    if (x == 0 && y == 0)
        return 0;
    return 1;
}
