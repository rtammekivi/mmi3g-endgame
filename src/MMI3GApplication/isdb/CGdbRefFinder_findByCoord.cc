/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN18CHeapObjectPointerD1Ev=0x08cc48ec _ZN16CGdbTileGeometryC1EPK12CGdbTileData=0x092533f0 _ZN16CGdbTileGeometryD1Ev=0x09250d14 */
#include "CGdb.h"
#include "CGdbRefFinder.h"
#include "CGdbRouteMatcher.h"
#include "CGdbTileElement.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceFindByCoord __asm__("d_09820d3c");
extern const char s_bags[] __asm__("s_09820c10");
extern const char s_noBags[] __asm__("s_09820c20");
extern const char s_notLineTrain[] __asm__("s_09820c54");
extern const char s_elemForm[] __asm__("s_09820c74");
extern const char s_notALineTrain[] __asm__("s_09820ca4");
extern const char s_elem1Form[] __asm__("s_09820cc0");
extern const char s_unknownForm[] __asm__("s_09820cf4");
extern const char s_elem2Form[] __asm__("s_09820d08");

static inline int hasOption(int options, int option) { return options & option; }
static inline int isNegative(int value) { return value < 0; }
static inline int isFound(int point) { return point >= 0; }
static inline int isEqual(int first, int second) { return first == second; }
static inline int isAtMost(int value, int limit) { return value <= limit; }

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

static inline const CGdbElementBag::Elements &getElements(const CGdbElementBagPointer &bag)
{
    return ((CGdbElementBag *)bag.m_object)->m_elements;
}

static inline void setLineReference(CGdbRefFinder *finder, int slot, const CGdbTilePointer &tile, int element,
                                    int firstPoint, int lastPoint)
{
    finder->m_references[slot].clear();
    if (firstPoint < lastPoint) {
        finder->m_references[slot].setGdbLineReference(tile->getId(), element, firstPoint, lastPoint);
        finder->m_references[slot].setDirection(1);
    } else {
        finder->m_references[slot].setGdbLineReference(tile->getId(), element, lastPoint, firstPoint);
        finder->m_references[slot].setDirection(0);
    }
}

int CGdbRefFinder::findByCoord(int options, int &referenceAmount)
{
    enum { FormLine = 1 };

    CGnTraceScope trace(&traceFindByCoord);
    referenceAmount = 0;
    if (m_cache && m_maximumReferences > 1) {
        int amount = m_cache->getItem(m_line.m_twid | (m_line.m_isOdd == 1), m_references);
        referenceAmount = amount;
        if (amount > 0)
            return ResultByCoord;
    }
    int loadAndWait = hasOption(options, OptionWaitForData) != 0;
    CGdbTilePointer tile1 = m_gdb->getTileAtPosition(m_level, m_line.m_x1, m_line.m_y1, loadAndWait);
    CGdbTilePointer tile2 = m_gdb->getTileAtPosition(m_level, m_line.m_x2, m_line.m_y2, loadAndWait);
    if (!tile1.isValid() || !tile2.isValid()) {
        referenceAmount = 0;
        return ResultTileMissing;
    }
    CGdbElementBagPointer bag1 = tile1->getElementBag(1);
    CGdbElementBagPointer bag2 = tile2->getElementBag(1);
    if (!(bag1.isValid() && bag2.isValid()))
        GN_ASSERT(&traceFindByCoord, GnError, 149, s_bags, (s_noBags));
    if (!bag1.isValid() || !bag2.isValid()) {
        referenceAmount = 0;
        return ResultBagMissing;
    }
    if (m_references) {
        for (int index = 0; index < m_maximumReferences; index++)
            m_references[index].clear();
    }
    int found = 0;
    if (bag1 == bag2) {
        int left = getMinimum(m_line.m_x1, m_line.m_x2);
        int right = getMaximum(m_line.m_x1, m_line.m_x2);
        int bottom = getMinimum(m_line.m_y1, m_line.m_y2);
        int top = getMaximum(m_line.m_y1, m_line.m_y2);
        for (int index = getElements(bag1).getFirstLineIndex(); index < getElements(bag1).getFirstAreaIndex(); index++) {
            const TGdbTileElement *element = (const TGdbTileElement *)getElements(bag1).getElement(index);
            if (element->m_form != FormLine)
                GN_ASSERT(&traceFindByCoord, GnError, 178, s_elemForm, (s_notLineTrain));
            if (element->isPassable() && left >= element->getLeft() && right <= element->getRight()
                && bottom >= element->getBottom() && top <= element->getTop()) {
                CGdbTileGeometry geometry(&tile1->m_data);
                int point1 = -1;
                int point2 = -1;

                int x;
                int y;
                geometry.setElement((const TGdbBagElement *)element);
                geometry.start();
                for (int point = 0; geometry.getNextPoint(x, y) && (isNegative(point1) | isNegative(point2)); point++) {
                    if (x == m_line.m_x1 && y == m_line.m_y1)
                        point1 = point;
                    if (x == m_line.m_x2 && y == m_line.m_y2)
                        point2 = point;
                }
                if (isFound(point1) & isFound(point2)) {
                    found++;
                    referenceAmount = 1;
                    if (m_maximumReferences > 0 && m_references)
                        setLineReference(this, 0, tile1, index, point1, point2);
                    if (hasOption(options, OptionMetaRoute))
                        break;
                }
            }
        }
    } else {
        for (int index = getElements(bag1).getFirstLineIndex(); index < getElements(bag1).getFirstAreaIndex(); index++) {
            const TGdbTileElement *element = (const TGdbTileElement *)getElements(bag1).getElement(index);
            if (element->m_form != FormLine)
                GN_ASSERT(&traceFindByCoord, GnError, 240, s_elem1Form, (s_notALineTrain));
            if (element->isPassable() && m_line.m_x1 >= element->getLeft() && m_line.m_x1 <= element->getRight()
                && m_line.m_y1 >= element->getBottom() && m_line.m_y1 <= element->getTop()) {
                CGdbTileGeometry geometry1(&tile1->m_data);
                CGdbTileGeometry geometry2(&tile2->m_data);
                geometry1.setElement((const TGdbBagElement *)element);
                geometry1.start();
                int point1 = -1;
                int border1 = -1;
                int borderX = 0;
                int borderY = 0;
                int x;
                int y;
                for (int point = 0; geometry1.getNextPoint(x, y) && (isNegative(point1) | isNegative(border1)); point++) {
                    if (x == m_line.m_x1 && y == m_line.m_y1)
                        point1 = point;
                    const CGdbTileData &data = tile2->m_data;
                    if (x >= data.getLeft() && x <= data.getRight() && y >= data.getBottom() && y <= data.getTop()) {
                        border1 = point;
                        borderX = x;
                        borderY = y;
                    }
                }
                if (isFound(point1) & isFound(border1)) {
                    for (int index2 = getElements(bag2).getFirstLineIndex(); index2 < getElements(bag2).getFirstAreaIndex(); index2++) {
                        const TGdbTileElement *element2 = (const TGdbTileElement *)getElements(bag2).getElement(index2);
                        if (element2->m_form != FormLine)
                            GN_ASSERT(&traceFindByCoord, GnError, 289, s_elem2Form, (s_unknownForm));
                        if (element2->isPassable() && m_line.m_x2 >= element2->getLeft() && m_line.m_x2 <= element2->getRight()
                            && m_line.m_y2 >= element2->getBottom() && m_line.m_y2 <= element2->getTop()) {
                            geometry2.setElement((const TGdbBagElement *)element2);
                            geometry2.start();
                            int point2 = -1;
                            int border2 = -1;
                            for (int point = 0; geometry2.getNextPoint(x, y) && (isNegative(point2) | isNegative(border2)); point++) {
                                if (x == m_line.m_x2 && y == m_line.m_y2)
                                    point2 = point;
                                if (x == borderX && y == borderY)
                                    border2 = point;
                            }
                            if (isFound(point2) & isFound(border2)) {
                                found++;
                                referenceAmount = 2;
                                if (m_maximumReferences > 0 && m_references)
                                    setLineReference(this, 0, tile1, index, point1, border1);
                                if (m_maximumReferences > 1 && m_references)
                                    setLineReference(this, 1, tile2, index2, border2, point2);
                                if (hasOption(options, OptionMetaRoute))
                                    goto finished;
                            }
                        }
                    }
                }
            }
        }
    }
finished:
    int result = ResultByCoord;
    if (!found)
        result += ResultNotFound;
    else if (found > 1)
        result = ResultByCoord | ResultAmbiguous;
    if (referenceAmount > m_maximumReferences)
        result |= ResultTooMany;
    if (m_cache && (isAtMost(referenceAmount, 2) & isEqual(found, 1)))
        m_cache->addItem(m_line.m_twid | (m_line.m_isOdd == 1), m_references, referenceAmount);
    return result;
}
