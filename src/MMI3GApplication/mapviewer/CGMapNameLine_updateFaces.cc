/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CGNamingTileDataPtrD1Ev=0x0925a654 _ZN20SGMapNameLineElementC1Ev=0x09295c6c _ZN20SGMapNameLineElementD1Ev=0x092946ec _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c memset=0x0804b7cc __fpscr_values=0x09a61230 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 */
#define MAPNAME_FILE "s_09a00120"
#include "CHBTrace.h"
#include "CGMapNameLine.h"
#include "CGMapNamePlaces.h"
#include "CGMapNameTiles.h"

extern const CHBTraceInfo traceUpdateFaces __asm__("d_09d85c20");
extern const char textUpdateFaces[] __asm__("s_09a00180");
extern const char textFound[] __asm__("s_09a00240");

const char *lineNameText(const unsigned *name) __asm__("FUN_09294698");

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

void CGMapNameLine::updateFaces(CGMapNameContext *const view, CGMapNameTileSource *const source)
{
    CHBTrace trace(&traceUpdateFaces);
    if (trace.isEnabled(8))
        trace.info(textUpdateFaces, this, lineNameText(m_text->name()));
    SGMapNamePlaces places;
    if (m_text->m_length && findPlaces(view, source, &places, 1)) {
        SGMapNamePoint size;
        view->displaySize(size);
        int i = 0;
        while (i < places.m_count && !m_elements) {
            CGNamingTileDataPtr tile = source->tile(places.m_tiles[i]);
            if (tile.isValid()) {
                pthread_mutex_lock(&lineBufferMutex);
                allocateLineBuffers(pointCount(tile, places.m_shapes[i]));
                if (lineGeoPoints) {
                    int count = readLine(tile, places.m_shapes[i], lineBufferSize, lineGeoPoints);
                    if (count > 1) {
                        int isFound = 0;
                        m_elements = new SGMapNameLineElement;
                        if (m_elements) {
                            m_elements->m_letters = new SGMapNameLetter[m_text->m_length];
                            if (m_elements->m_letters) {
                                int j = 0;
                                int bestLength = 0;
                                int bestIndex = 0;
                                bool isBestVisible = false;
                                linePositions[0].m_x = lineGeoPoints[0].x();
                                linePositions[0].m_y = lineGeoPoints[0].y();
                                view->toBuffer(linePositions[0]);
                                for (; j < count - 2; j++) {
                                    linePositions[j + 1].m_x = lineGeoPoints[j + 1].x();
                                    linePositions[j + 1].m_y = lineGeoPoints[j + 1].y();
                                    view->toBuffer(linePositions[j + 1]);
                                    int length = lineGeoPoints[j].x() - lineGeoPoints[j + 1].x();
                                    int height = lineGeoPoints[j].y() - lineGeoPoints[j + 1].y();
                                    length = length < 0 ? -length : length;
                                    height = height < 0 ? -height : height;
                                    if (height > length)
                                        length = height;
                                    bool isVisible = (linePositions[j].x() >= 0 && linePositions[j].x() < size.x() && linePositions[j].y() >= 0
                                                        && linePositions[j].y() < size.y())
                                                        || (linePositions[j + 1].x() >= 0 && linePositions[j + 1].x() < size.x() && linePositions[j + 1].y() >= 0
                                                        && linePositions[j + 1].y() < size.y());
                                    if ((length > bestLength && (!isBestVisible || isVisible)) || (!isBestVisible && isVisible)) {
                                        if (!isBestVisible)
                                            isBestVisible = isVisible;
                                        bestLength = length;
                                        bestIndex = j;
                                    }
                                }
                                int middle = (count - 1) / 2;
                                int candidates[4] = {bestIndex, bestIndex == middle ? -1 : middle};
                                candidates[2] = -(both(count > 2, bestIndex != 0) ^ 1);
                                candidates[3] = count > 3 && bestIndex != count - 2 ? count - 2 : -1;
                                for (unsigned k = 0; !isFound && k < 4; k++) {
                                    int index = candidates[k];
                                    if (index >= 0) {
                                        const CGMapNameRect &area = view->bufferRect();
                                        SGMapNamePoint corner(lineGeoPoints[index].m_x, lineGeoPoints[index].m_y);
                                        if (area.contains(corner)) {
                                            linePositions[index] = SGMapNamePoint(lineGeoPoints[index].m_x, lineGeoPoints[index].m_y);
                                            view->toDisplay(linePositions[index]);
                                            linePositions[index + 1] = SGMapNamePoint(lineGeoPoints[index + 1].m_x, lineGeoPoints[index + 1].m_y);
                                            view->toDisplay(linePositions[index + 1]);
                                            if (placeCentered(view, m_elements, (int)view->m_collision, linePositions[index], linePositions[index + 1])) {
                                                m_elements->m_20.m_x = lineGeoPoints[index].x();
                                                m_elements->m_20.m_y = lineGeoPoints[index].y();
                                                m_elements->m_28.m_x = lineGeoPoints[index + 1].x();
                                                m_elements->m_28.m_y = lineGeoPoints[index + 1].y();
                                                m_elements->m_anchor.m_x = lineGeoPoints[index + 1].x() - lineGeoPoints[index].x();
                                                m_elements->m_anchor.m_y = lineGeoPoints[index + 1].y() - lineGeoPoints[index].y();
                                                updateScale(view);
                                                isFound = 1;
                                                trace.info(textFound, places.m_shapes[i]);
                                            }
                                        }
                                    }
                                }
                            }
                            if (!isFound) {
                                delete m_elements;
                                m_elements = 0;
                            }
                        }
                    }
                }
                pthread_mutex_unlock(&lineBufferMutex);
            }
            i++;
        }
    }
}
