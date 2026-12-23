/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-builtin -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CGMapNameRectC1Ev=0x080bbd60 _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 memcpy=0x08049910 */
#define MAPNAME_FILE "s_09a00120"
#include "CHBTrace.h"
#include "CGMapNameLine.h"
#include "CGMapNamePlaces.h"
#include "CGMapNameTiles.h"

extern "C" void *memcpy(void *to, const void *from, unsigned int n);

extern const CHBTraceInfo tracePlaceAlong __asm__("d_09d85c5c");
extern const char placeFormat[] __asm__("s_09a0027c");
extern SGMapNameLetter lineLetters[] __asm__("d_09d85f8c");

const char *lineNameText(const unsigned *name) __asm__("FUN_09294698");
int pathLength(const SGMapNamePoint *points, int count) __asm__("FUN_09294c30");

static inline int difference(int a, int b)
{
    return a > b ? a - b : b - a;
}

static inline int both(int a, int b)
{
    return a & b;
}

static inline CGMapCollision *collisionOf(const CGMapNameContext *view)
{
    return view->m_collision;
}

static inline void setY(SGMapNamePoint &point, int y)
{
    point.m_y = y;
}

static inline void setX(SGMapNamePoint &point, int x)
{
    point.m_x = x;
}

static inline int isAbove(int a, int b)
{
    return a > b;
}

static inline int isAtLeast(int a, int b)
{
    return a >= b;
}

static inline int isOverlapped(const CGMapNameRect &area, const CGMapNameRect &bounds)
{
    return bounds.overlaps(area);
}

static inline void copyLetters(SGMapNameLineElement *to, const SGMapNameLetter *from, unsigned count)
{
    if (count)
        memcpy(to->m_letters, from, count * sizeof(SGMapNameLetter));
}

inline int CGMapNameLine::areLettersShown(CGMapNameContext *view)
{
    if (view->isPerspective())
        return 1;
    int i;
    for (i = m_text->m_length - 1; i >= 0; i--) {
        if (isOverlapped(view->m_displayRect, CGMapNameRect(lineLetters[i].m_offset, SGMapNameSize(lineLetters[i].m_width, lineLetters[i].m_height))))
            break;
    }
    return i >= 0;
}

int CGMapNameLine::placeAlong(CGMapNameContext *const view, int pointCount, unsigned shape, unsigned long long tile,
                              SGMapNameLineElement *const element, int changes, const SGMapNameLineStyle *places, unsigned char placeCount,
                              CGMapNameLineFilter *filter, int isForced, int mode)
{
    CHBTrace trace(&tracePlaceAlong);
    if (trace.isEnabled(8))
        trace.info(placeFormat, lineNameText(m_text->name()), id());
    bool isPlaced = false;
    if (both(element->m_letters != 0, places != 0) && m_style) {
        if (m_flag2) {
            unsigned length = pathLength(linePositions, pointCount);
            SGMapNamePoint start(&element->m_20);
            SGMapNamePoint end(&element->m_28);
            SGMapNamePoint from = start;
            SGMapNamePoint to = end;
            if (element->m_tile == tile && element->m_element == shape) {
                view->toDisplay(from);
                view->toDisplay(to);
                if (view->isPerspective() && !(changes & 6)) {
                    int width = to.x() - from.x();
                    int height = to.y() - from.y();
                    if (isAbove(width - element->m_36.x(), 5) || !isAtLeast(width - element->m_36.x(), -5)
                        || isAbove(height - element->m_36.y(), 5) || !isAtLeast(height - element->m_36.y(), -5)) {
                        element->m_36.set(width, height);
                        isForced = 1;
                    } else {
                        to = SGMapNamePoint(from.x() + element->m_36.x(), from.y() + element->m_36.y());
                    }
                } else {
                    element->m_36.m_x = to.x() - from.x();
                    element->m_36.m_y = to.y() - from.y();
                }
            } else {
                int longest = 0;
                int last = 0;
                int i = places[0].m_8 + 1;
                isForced = 1;
                int first = 0;
                for (; i < pointCount && i <= places[0].m_12; i++) {
                    int width = difference(linePositions[i].x(), linePositions[i - 1].x());
                    int height = difference(linePositions[i].y(), linePositions[i - 1].y());
                    int size = height >= width ? height : width;
                    if (size > longest) {
                        first = i - 1;
                        longest = size;
                        last = i;
                    }
                }
                from = linePositions[first];
                to = linePositions[last];
                start.m_x = lineGeoPoints[first].m_x;
                start.m_y = lineGeoPoints[first].m_y;
                end.m_x = lineGeoPoints[last].m_x;
                end.m_y = lineGeoPoints[last].m_y;
                setX(element->m_36, to.x() - from.x());
                element->m_70 = view->rotation();
                element->m_36.m_x = to.x() - from.x();
                setY(element->m_36, to.y() - from.y());
            }
            if ((unsigned)m_textSize.width() <= length) {
                const CGMapNameRect &displayRect = view->m_displayRect;
                for (unsigned char i = 0; !isPlaced && i < placeCount; i++) {
                    int isForward = places[i].m_0;
                    CGMapNameRect rect;
                    SGMapNamePoint left = from;
                    SGMapNamePoint right = to;
                    if (isForced ? from.x() > to.x() : !isForward) {
                        left = to;
                        right = from;
                        isForward = 0;
                    } else {
                        isForward = 1;
                    }
                    if (m_style->layoutPath(left, right, m_text->name(), lineLetters, collisionOf(view), places[i].m_4, &element->m_bounds, 0)) {
                        if (!displayRect.intersected(element->m_bounds).m_size.isEmpty()) {
                            if (!filter || filter->isFree(element->m_bounds, m_type, 0)) {
                                copyLetters(element, lineLetters, m_text->m_length);
                                isPlaced = true;
                                element->m_style = places[i];
                                element->m_style.m_0 = isForward;
                                element->m_tile = tile;
                                element->m_element = shape;
                                element->m_20 = start;
                                element->m_28 = end;
                                if (isForced)
                                    element->m_70 = view->rotation();
                            }
                        }
                    }
                }
            }
        } else {
            unsigned length = pathLength(linePositions, pointCount);
            unsigned rotated = 0xffffffff;
            if ((unsigned)m_textSize.width() <= length) {
                int best = 0x7fffffff;
                for (unsigned char i = 0; i < placeCount; i++) {
                    CGMapNameRect rect;
                    int end = places[i].m_12 + 1;
                    if (end > pointCount)
                        end = pointCount;
                    end -= places[i].m_8;
                    if (m_style->layoutPath(&linePositions[places[i].m_8], end, m_text->name(), lineLetters, collisionOf(view),
                                            places[i].m_0, places[i].m_4, &element->m_bounds, 0)) {
                        if (areLettersShown(view) != 1)
                            continue;
                        int isFree = 1;
                        if (filter)
                            isFree = filter->isFree(element->m_bounds, m_type, 0);
                        int penalty = 0;
                        if (isForced)
                            penalty = m_style->countRotated(lineLetters, m_text->m_length, &rotated, mode);
                        if (!isFree)
                            continue;
                        if (penalty < best) {
                            copyLetters(element, lineLetters, m_text->m_length);
                            element->m_style = places[i];
                            element->m_tile = tile;
                            element->m_element = shape;
                            if (isForced)
                                element->m_70 = view->rotation();
                            else
                                rotated = 0;
                            best = penalty;
                            if (!penalty)
                                break;
                        }
                    }
                }
                isPlaced = rotated <= m_text->m_length / 2;
            }
        }
        if (isPlaced && m_style->m_fonts->isRotated()) {
            for (int i = m_text->m_length - 1; i >= 0; i--) {
                element->m_letters[i].m_8 = element->m_letters[i].m_offset;
                element->m_letters[i].m_48 = element->m_letters[i].m_44;
                view->context5(element->m_letters[i].m_8);
            }
        }
    }
    return isPlaced;
}
