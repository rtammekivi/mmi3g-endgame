/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN22CGdbElementPointReaderC1EPK14SGdbTileHeader=0x092533f0 _ZN22CGdbElementPointReaderD1Ev=0x09250d14 */
#include "CGdbElementPointReader.h"
#include "CGdbRouteTileAccessor.h"

extern const CGnTraceContext tracePoints __asm__("d_099f4238");
extern const char s_elementInRange[] __asm__("s_099f3e90");
extern const char s_elementOutOfRange[] __asm__("s_099f3eb4");
extern const char s_success[] __asm__("s_099f3f48");
extern const char s_false[] __asm__("s_099f3f80");
extern const char s_noNextPoint[] __asm__("s_099f4008");
extern const char s_noRoutePoint[] __asm__("s_099f4028");
extern const char s_notImplemented[] __asm__("s_099f4054");

enum { NoPoint = 0xffff, BlockSize = 100 };

unsigned short CGdbRouteTileAccessor::copyPoints(unsigned elementIndex, unsigned short first, unsigned,
                                                 IPointsReceiver &receiver) const
{
    CGnTraceScope trace(&tracePoints);
    unsigned short count = 0;
    if (elementIndex < m_numberOfElements) {
        const SGdbRouteLine *line = m_routeTile->getLine(elementIndex);
        if (line->hasElement()) {
            const SGdbTileElement *element = m_elements->getElement(line->m_element);
            CGdbElementPointReader reader(static_cast<const SGdbTileHeader *>(m_tile));
            reader.open(element);
            unsigned short from = line->m_from;
            unsigned short to = line->m_to;
            if (from <= to) {
                from += first;
                if (from > to)
                    return 0;
                int x = 0;
                int y = 0;
                if (from) {
                    reader.skipPoints(from - 1);
                    int success = reader.nextPoint(x, y);
                    if (!success)
                        GN_ASSERT(&tracePoints, GnError, 394, s_success, (s_noNextPoint));
                }
                unsigned short index = from;
                unsigned short start = line->isStartMoved() ? line->m_from : NoPoint;
                unsigned short end = line->isEndMoved() ? line->m_to : NoPoint;
                int isAdded = 1;
                while (isAdded && reader.nextPoint(x, y) && index <= to) {
                    if (index == start) {
                        int routeX;
                        int routeY;
                        int success = m_routeTile->getPoint(line->m_firstPoint, &routeX, &routeY);
                        if (!success)
                            GN_ASSERT(&tracePoints, GnError, 407, s_success, (s_noRoutePoint));
                        isAdded = receiver.addPoint(first + count, routeX, routeY, reader.getAngle());
                    } else if (index == end) {
                        unsigned short point = line->m_firstPoint;
                        if (start != NoPoint)
                            point++;
                        int routeX;
                        int routeY;
                        int success = m_routeTile->getPoint(point, &routeX, &routeY);
                        if (!success)
                            GN_ASSERT(&tracePoints, GnError, 420, s_success, (s_noRoutePoint));
                        isAdded = receiver.addPoint(first + count, routeX, routeY, reader.getAngle());
                    } else {
                        isAdded = receiver.addPoint(first + count, x, y, reader.getAngle());
                    }
                    if (isAdded) {
                        count++;
                        index++;
                    }
                }
            } else if (first <= from && from - first >= to) {
                from -= first;
                int end = from + 1;
                int isAdded = 1;
                if (end > to) {
                    do {
                        int xs[BlockSize];
                        int ys[BlockSize];
                        short angles[BlockSize];
                        int size = BlockSize;
                        int start = end - BlockSize;
                        if (start < to) {
                            size += start - to;
                            start = to;
                        }
                        reader.restart();
                        int x = 0;
                        int y = 0;
                        if (start > 0) {
                            reader.skipPoints(start - 1);
                            int success = reader.nextPoint(x, y);
                            if (!success)
                                GN_ASSERT(&tracePoints, GnError, 466, s_success, (s_noNextPoint));
                        }
                        int i;
                        for (i = 0; i < size; i++) {
                            if (!reader.nextPoint(x, y)) {
                                GN_ASSERT(&tracePoints, GnError, 475, s_false, (s_noNextPoint));
                                size = i;
                                break;
                            }
                            xs[i] = x;
                            ys[i] = y;
                            angles[i] = reader.getAngle();
                        }
                        i = size - 1;
                        if (first == 0 && end > from && line->isStartMoved()) {
                            int routeX;
                            int routeY;
                            int success = m_routeTile->getPoint(line->m_firstPoint, &routeX, &routeY);
                            if (!success)
                                GN_ASSERT(&tracePoints, GnError, 496, s_success, (s_noRoutePoint));
                            isAdded = receiver.addPoint(first + count, routeX, routeY, static_cast<short>(0));
                            if (!isAdded)
                                break;
                            count++;
                            i--;
                        }
                        for (; i >= 0; i--) {
                            if (i == 0 && start + size + first - 1 == line->m_from && line->isEndMoved()) {
                                unsigned short point = line->m_firstPoint;
                                if (line->isStartMoved())
                                    point++;
                                int routeX;
                                int routeY;
                                int success = m_routeTile->getPoint(point, &routeX, &routeY);
                                if (!success)
                                    GN_ASSERT(&tracePoints, GnError, 519, s_success, (s_noRoutePoint));
                                isAdded = receiver.addPoint(first + count, routeX, routeY, static_cast<short>(0));
                            } else {
                                isAdded = receiver.addPoint(first + count, xs[i], ys[i], angles[i]);
                            }
                            if (!isAdded)
                                break;
                            count++;
                        }
                    } while ((end -= BlockSize) > to && isAdded);
                }
            }
        } else if (line->m_element == SGdbRouteLine::RouteVectors) {
            if (first <= line->m_last) {
                count = line->m_last - first + 1;
                for (unsigned short i = 0; i < count; i++) {
                    const SGdbRouteVector &vector = m_route->getVector(line->m_first + first + i);
                    if (!receiver.addPoint(first + i, vector.m_x, vector.m_y, static_cast<short>(0))) {
                        count = i;
                        break;
                    }
                }
            }
        } else if (line->m_element == SGdbRouteLine::RoutePoints) {
            unsigned to = line->m_to;
            if (first < to) {
                count = to - first;
                for (unsigned short i = 0; i < count; i++) {
                    int x;
                    int y;
                    int success = m_routeTile->getPoint(line->m_firstPoint + first + i, &x, &y);
                    if (!success)
                        GN_ASSERT(&tracePoints, GnError, 566, s_success, (s_noRoutePoint));
                    if (!receiver.addPoint(first + i, x, y, static_cast<short>(0))) {
                        count = i;
                        break;
                    }
                }
            }
        } else {
            GN_ASSERT(&tracePoints, GnWarning, 578, s_false, (s_notImplemented));
        }
    } else {
        GN_ASSERT(&tracePoints, GnError, 583, s_elementInRange,
                  (s_elementOutOfRange, elementIndex, m_numberOfElements));
    }
    return count;
}
