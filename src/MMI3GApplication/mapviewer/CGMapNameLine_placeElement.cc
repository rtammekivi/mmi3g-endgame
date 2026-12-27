/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CGNamingTileDataPtrC1Ev=0x0925a5d0 _ZN19CGNamingTileDataPtrD1Ev=0x0925a654 _ZN20SGMapNameLineElementC1Ev=0x09295c6c _ZN20SGMapNameLineElementD1Ev=0x092946ec _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdlPv=0x0807e414 memcpy=0x08049910 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 */
#define MAPNAME_FILE "s_09a00120"
#include "CGMapNameLine.h"
#include "CGMapNamePlaces.h"
#include "CGMapNameTiles.h"

void projectLine(CGMapNameContext *view, int *count) __asm__("FUN_09295a80");
int distanceToRect(const SGMapNamePoint &point, const SGMapNamePoint &origin, int width, int height) __asm__("FUN_0929fbaa");

static inline unsigned short pointCount(const CGNamingTileDataPtr &tile, unsigned short shape)
{
    return tile.geometry()->pointCount(shape);
}

static inline unsigned short readLine(const CGNamingTileDataPtr &tile, unsigned short shape, unsigned short count, SGMapNameShapePoint *points)
{
    return readPoints(tile.geometry(), shape, 0, 0, count, points);
}

void CGMapNameLine::placeElement(CGMapNameContext *const view, CGMapNameTileSource *const source, CGMapNameLineFilter *filter)
{
    enum { AlignLeft, AlignCenter, AlignRight };
    enum { StyleCount = 6 };
    CGNamingTileDataPtr tile;
    if (m_style && m_text->m_length) {
        if (m_style->m_font && m_style->m_font->isFramed()) {
            updateTextured(view, source);
        } else {
            SGMapNamePlaces places;
            if (findPlaces(view, source, &places, 0)) {
                for (int i = 0; i < places.m_count && !m_elements; i++) {
                    if (((tile = source->tile(places.m_tiles[i])).isValid() && source) != 0) {
                        pthread_mutex_lock(&lineBufferMutex);
                        int count = pointCount(tile, places.m_shapes[i]);
                        allocateLineBuffers(count);
                        if (lineGeoPoints && linePositions) {
                            count = readLine(tile, places.m_shapes[i], lineBufferSize, lineGeoPoints);
                            if ((unsigned)count > lineBufferSize)
                                count = lineBufferSize;
                            if (count > 1) {
                                m_elements = new SGMapNameLineElement;
                                if (m_elements) {
                                    m_elements->m_letters = new SGMapNameLetter[m_text->m_length];
                                    projectLine(view, &count);
                                    int isForward = linePositions[count - 1].x() - linePositions[0].x() > 0;
                                    SGMapNameLineStyle styles[2 * StyleCount] = {
                                        SGMapNameLineStyle(isForward, AlignCenter, 0, count - 1),
                                        SGMapNameLineStyle(isForward, isForward ? AlignLeft : AlignRight, 0, count - 1),
                                        SGMapNameLineStyle(isForward, isForward ? AlignRight : AlignLeft, 0, count - 1),
                                        SGMapNameLineStyle(isForward ^ 1, AlignCenter, 0, count - 1),
                                        SGMapNameLineStyle(isForward ^ 1, isForward ? AlignRight : AlignLeft, 0, count - 1),
                                        SGMapNameLineStyle(isForward ^ 1, isForward ? AlignLeft : AlignRight, 0, count - 1),
                                        SGMapNameLineStyle(isForward, AlignCenter, 0, count - 1),
                                        SGMapNameLineStyle(isForward, isForward ? AlignLeft : AlignRight, 0, count - 1),
                                        SGMapNameLineStyle(isForward, isForward ? AlignRight : AlignLeft, 0, count - 1),
                                        SGMapNameLineStyle(isForward ^ 1, AlignCenter, 0, count - 1),
                                        SGMapNameLineStyle(isForward ^ 1, isForward ? AlignRight : AlignLeft, 0, count - 1),
                                        SGMapNameLineStyle(isForward ^ 1, isForward ? AlignLeft : AlignRight, 0, count - 1),
                                    };
                                    int width = linePositions[count - 1].x() - linePositions[0].x();
                                    int height = linePositions[count - 1].y() - linePositions[0].y();
                                    int isPartial = 0;
                                    if (width < 0)
                                        width = -width;
                                    if (height < 0)
                                        height = -height;
                                    SGMapNamePoint size;
                                    view->displaySize(size);
                                    if (width > size.x() || height > size.y()) {
                                        isPartial = 1;
                                        int last = count - 1;
                                        int first = 0;
                                        bool isFound = false;
                                        for (int j = last; j >= 0; j--) {
                                            if (view->m_displayRect.contains(linePositions[j])) {
                                                if (!isFound) {
                                                    isFound = true;
                                                    last = j;
                                                }
                                            } else if (isFound) {
                                                first = j;
                                                if (j + 1 != last)
                                                    first = j + 1;
                                                break;
                                            }
                                        }
                                        width = linePositions[first].x() - linePositions[last].x();
                                        height = linePositions[first].y() - linePositions[last].y();
                                        if (width < 0)
                                            width = -width;
                                        if (height < 0)
                                            height = -height;
                                        int isFirstMoved = 0;
                                        int isLastMoved = 0;
                                        while ((first > 0 || last < count - 1) && width < m_textSize.width() / 2 && height < m_textSize.width() / 2) {
                                            if (first > 0) {
                                                if (last < count - 1) {
                                                    SGMapNamePoint from(lineGeoPoints[first].m_x, lineGeoPoints[first].m_y);
                                                    SGMapNamePoint to(lineGeoPoints[last].m_x, lineGeoPoints[last].m_y);
                                                    view->toBuffer(from);
                                                    view->toBuffer(to);
                                                    int firstDistance = distanceToRect(from, SGMapNamePoint(), size.x(), size.y());
                                                    int lastDistance = distanceToRect(to, SGMapNamePoint(), size.x(), size.y());
                                                    if (firstDistance < lastDistance) {
                                                        isFirstMoved = 1;
                                                        first--;
                                                    } else {
                                                        isLastMoved = 1;
                                                        last++;
                                                    }
                                                } else {
                                                    isFirstMoved = 1;
                                                    first--;
                                                }
                                            } else {
                                                isLastMoved = 1;
                                                last++;
                                                if (last >= count)
                                                    hbAssertFailed(816, mapNameFile);
                                            }
                                            width = linePositions[first].x() - linePositions[last].x();
                                            height = linePositions[first].y() - linePositions[last].y();
                                        }
                                        if (isFirstMoved) {
                                            styles[0] = SGMapNameLineStyle(isForward, isForward ? AlignRight : AlignLeft, first, last);
                                            styles[1] = SGMapNameLineStyle(isForward ^ 1, isForward ? AlignLeft : AlignRight, first, last);
                                            styles[2] = SGMapNameLineStyle(isForward, AlignCenter, first, last);
                                            styles[3] = SGMapNameLineStyle(isForward ^ 1, AlignCenter, first, last);
                                            styles[4] = SGMapNameLineStyle(isForward, isForward ? AlignLeft : AlignRight, first, last);
                                            styles[5] = SGMapNameLineStyle(isForward ^ 1, isForward ? AlignRight : AlignLeft, first, last);
                                        } else if (isLastMoved) {
                                            styles[0] = SGMapNameLineStyle(isForward, isForward ? AlignLeft : AlignRight, first, last);
                                            styles[1] = SGMapNameLineStyle(isForward ^ 1, isForward ? AlignRight : AlignLeft, first, last);
                                            styles[2] = SGMapNameLineStyle(isForward, AlignCenter, first, last);
                                            styles[3] = SGMapNameLineStyle(isForward ^ 1, AlignCenter, first, last);
                                            styles[4] = SGMapNameLineStyle(isForward, isForward ? AlignRight : AlignLeft, first, last);
                                            styles[5] = SGMapNameLineStyle(isForward ^ 1, isForward ? AlignLeft : AlignRight, first, last);
                                        } else {
                                            styles[0].m_8 = first;
                                            styles[0].m_12 = last;
                                            styles[1].m_8 = first;
                                            styles[1].m_12 = last;
                                            styles[2].m_8 = first;
                                            styles[2].m_12 = last;
                                            styles[3].m_8 = first;
                                            styles[3].m_12 = last;
                                            styles[4].m_8 = first;
                                            styles[4].m_12 = last;
                                            styles[5].m_8 = first;
                                            styles[5].m_12 = last;
                                        }
                                    }
                                    if (!placeAlong(view, count, places.m_shapes[i], places.m_tiles[i], m_elements, -1, isPartial ? styles : &styles[StyleCount],
                                                    isPartial && m_flag2 ? 2 * StyleCount : StyleCount, filter, 1, 0)) {
                                        delete m_elements;
                                        m_elements = 0;
                                    }
                                }
                            }
                        }
                        pthread_mutex_unlock(&lineBufferMutex);
                    }
                }
            }
        }
    }
}
