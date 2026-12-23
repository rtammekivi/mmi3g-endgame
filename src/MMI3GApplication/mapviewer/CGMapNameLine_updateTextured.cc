/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CGNamingTileDataPtrD1Ev=0x0925a654 _ZN20SGMapNameLineElementC1Ev=0x09295c6c _ZN20SGMapNameLineElementD1Ev=0x092946ec _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 */
#define MAPNAME_FILE "s_09a00120"
#include "CHBTrace.h"
#include "CGMapNameLine.h"
#include "CGMapNameTiles.h"

class CGMapNameLineCandidate {
public:
    int m_element;
    unsigned long long m_tile;
    SGMapNamePoint m_from;
    SGMapNamePoint m_to;
    CGMapNameLineCandidate *m_next;
};

extern const CHBTraceInfo traceUpdateTextured __asm__("d_09d85c08");

static inline SGMapNamePoint operator-(const SGMapNamePoint &point, const SGMapNameSize &size)
{
    return SGMapNamePoint(point.m_x - size.m_width, point.m_y - size.m_height);
}

static inline int both(int a, int b)
{
    return a & b;
}

static inline unsigned short pointCount(const CGNamingTileDataPtr &tile, unsigned short shape)
{
    return tile.geometry()->pointCount(shape);
}

static inline unsigned short readLine(const CGNamingTileDataPtr &tile, unsigned short shape, unsigned short count, SGMapNameShapePoint *points)
{
    return readPoints(tile.geometry(), shape, 0, 0, count, points);
}

static inline void setX(SGMapNamePoint &point, int x)
{
    point.m_x = x;
}

static inline void setY(SGMapNamePoint &point, int y)
{
    point.m_y = y;
}

void CGMapNameLine::updateTextured(CGMapNameContext *const view, CGMapNameTileSource *const source)
{
    CHBTrace trace(&traceUpdateTextured);
    CGMapStyleLineName *style = m_style;
    if (style) {
        CGMapNameLineCandidate *section = m_candidates;
        SGMapNameSize size;
        SGMapNamePoint textAnchor;
        SGMapNamePoint anchor;
        style->textExtent((SGMapNamePoint *)&size, &textAnchor, &anchor);
        SGMapNameLetter *letters = 0;
        if (m_mode == 0) {
            letters = new SGMapNameLetter[m_text->m_length];
            if (!letters || !style->layoutText(m_text->name(), letters, 0)) {
                delete[] letters;
                return;
            }
        }
        while (section && !m_elements) {
            if (isOverlapping(view->bufferRect(), section->m_from.x(), section->m_from.y(), section->m_to.x(), section->m_to.y())) {
                CGNamingTileDataPtr tile = source->tile(section->m_tile);
                if (tile.isValid()) {
                    SGMapNameShapeLimits limits;
                    SGMapNamePoint geoCenter;
                    SGMapNamePoint center;
                    SGMapNameShapeInfo info;
                    unsigned short shape = source->indexOf(section->m_tile, section->m_element, 0);
                    tile.geometry()->describe(shape, info);
                    if (isShown((const SGMapStreetClass *)&info, view)) {
                        tile.geometry()->limits(shape, limits);
                        if (isOverlapping(view->bufferRect(), limits.m_left, limits.m_top, limits.m_right, limits.m_bottom)) {
                            int count = tile.geometry()->pointCount(shape) & 0xffff;
                            pthread_mutex_lock(&lineBufferMutex);
                            allocateLineBuffers(count);
                            if (both(lineGeoPoints != 0, count != 0) && lineBufferSize >= (unsigned)count) {
                                count = readLine(tile, shape, lineBufferSize, lineGeoPoints);
                                unsigned middle = (unsigned)count / 2;
                                int vertex = middle;
                                int step = 1;
                                setX(linePositions[vertex], lineGeoPoints[vertex].m_x);
                                setY(linePositions[vertex], lineGeoPoints[vertex].m_y);
                                view->toDisplay(linePositions[vertex]);
                                count--;
                                while (count > 0) {
                                    if (step > 0) {
                                        linePositions[vertex - 1].m_x = lineGeoPoints[vertex - 1].m_x;
                                        linePositions[vertex - 1].m_y = lineGeoPoints[vertex - 1].m_y;
                                        view->toDisplay(linePositions[vertex - 1]);
                                    } else {
                                        setX(linePositions[vertex], lineGeoPoints[vertex].m_x);
                                        setY(linePositions[vertex], lineGeoPoints[vertex].m_y);
                                        view->toDisplay(linePositions[vertex]);
                                    }
                                    geoCenter.m_x = (lineGeoPoints[vertex].m_x + lineGeoPoints[vertex - 1].m_x) / 2;
                                    geoCenter.m_y = (lineGeoPoints[vertex].m_y + lineGeoPoints[vertex - 1].m_y) / 2;
                                    center.m_x = (linePositions[vertex].x() + linePositions[vertex - 1].x()) / 2;
                                    center.m_y = (linePositions[vertex].y() + linePositions[vertex - 1].y()) / 2;
                                    if (m_mode == 0) {
                                        if (moveLetters(view, center, size, textAnchor, anchor, m_elements, letters)) {
                                            m_elements->m_20 = geoCenter;
                                            m_elements->m_tile = section->m_tile;
                                            m_elements->m_element = shape;
                                            break;
                                        }
                                    } else {
                                        int offset = 0;
                                        if (size.m_width && size.m_height)
                                            offset = anchor.m_y - textAnchor.m_y;
                                        offset -= m_36;
                                        if (view->bufferRect().contains(geoCenter)) {
                                            const SGMapNameSize &textSize = m_textSize;
                                            int half = textSize.m_width / 2;
                                            if (view->m_collision->check(center.x() - half, center.y() - textSize.height() - offset, center.x() + half,
                                                     center.m_y - offset, m_type, -1, -1, 0, 0, 0)
                                                     != CGMapCollision::ResultOccupied) {
                                                m_elements = new SGMapNameLineElement;
                                                if (m_elements) {
                                                    m_elements->m_20 = geoCenter;
                                                    m_elements->m_tile = section->m_tile;
                                                    m_elements->m_element = shape;
                                                    m_elements->m_bounds = CGMapNameRect(center - SGMapNameSize(textSize.m_width / 2, textSize.m_height), textSize);
                                                    m_elements->m_center = center;
                                                    if (m_mode == 1)
                                                        updateScale(view);
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                    vertex += step;
                                    if (step < 0)
                                        step = 1 - step;
                                    else
                                        step = ~step;
                                    count--;
                                }
                            }
                            pthread_mutex_unlock(&lineBufferMutex);
                        }
                    }
                }
            }
            section = section->m_next;
        }
        delete[] letters;
    }
}
