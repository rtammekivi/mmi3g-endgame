/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CGNamingTileDataPtrC1ERKS_=0x0925a604 _ZN19CGNamingTileDataPtrD1Ev=0x0925a654 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameHit.h"
#include "CGMapNameCollection.h"
#include "CGMapNameManager.h"

class CGMapProjection {
public:
    virtual void projection0();
    virtual void projection1();
    virtual void toBuffer(SGMapNamePoint &point);
};

int isInTriangles(const SGMapNameShapePoint *vertices, unsigned count, int x, int y) __asm__("FUN_092593e8");
int isInWideTriangles(const SGMapNameShapePoint *vertices, unsigned count, int x, int y, int width) __asm__("FUN_09259678");
extern const char s_099fee48[] __asm__("d_099fee48");

static inline unsigned short readLine(const CGNamingTileDataPtr &tile, unsigned short shape, unsigned short count, SGMapNameShapePoint *points)
{
    return readPoints(tile.geometry(), shape, 0, 0, count, points);
}

void CGMapNameManager::collectShapes(CGMapProjection *const projection, CGMapNameContext *view, CGMapObjectSelection &selection, int width,
                                     const SGMapNamePoint &position, const SGMapNamePoint &geoPosition)
{
    SGMapNameShapeLimits limits;
    for (int i = m_tiles->count() - 1; i >= 0; i--) {
        if (m_tiles->bounds(i).contains(SGMapNamePoint(selection.m_0[0], selection.m_0[1]))) {
            CGNamingTileDataPtr tile(m_tiles->data(i));
            int first = tile.geometry()->firstElement(5);
            int last = tile.geometry()->lastElement(5);
            for (int element = first; element < last; element++) {
                tile.geometry()->limits((unsigned short)element, limits);
                if (selection.m_0[0] >= limits.m_left && selection.m_0[1] >= limits.m_top && selection.m_0[0] <= limits.m_right
                    && selection.m_0[1] <= limits.m_bottom) {
                    pthread_mutex_lock(&lineBufferMutex);
                    allocateLineBuffers((unsigned short)tile.geometry()->pointCount((unsigned short)element));
                    if (lineGeoPoints) {
                        unsigned short count = readLine(tile, (unsigned short)element, lineBufferSize, lineGeoPoints);
                        int isHit = 0;
                        if (!width) {
                            isHit = isInTriangles(lineGeoPoints, count, selection.m_0[0], selection.m_0[1]);
                        } else {
                            if (count > lineBufferSize)
                                count = lineBufferSize;
                            for (unsigned short j = 0; j < count; j++) {
                                SGMapNamePoint point(lineGeoPoints[j].m_x, lineGeoPoints[j].m_y);
                                projection->toBuffer(point);
                                lineGeoPoints[j].m_x = point.m_x;
                                lineGeoPoints[j].m_y = point.m_y;
                            }
                            isHit = isInWideTriangles(lineGeoPoints, count, position.x(), position.y(), width);
                        }
                        if (isHit) {
                            SGMapNameShapeInfo info;
                            char text[100];
                            text[0] = 0;
                            unsigned short subClass;
                            const CGNamingTileDataPtr &data = tile;
                            int flags = m_1588 ? 8 : 0;
                            data.geometry()->classify((unsigned short)element, 0, flags, 100, (int)text, &subClass, 0);
                            tile.geometry()->describe((unsigned short)element, info);
                            CGMapNameHit hit(s_099fee48);
                            hit.m_type = 5;
                            hit.m_name = CHBString(text);
                            hit.m_id = info.m_class;
                            hit.m_element = element;
                            hit.m_longitude = geoPosition.m_x;
                            hit.m_latitude = geoPosition.m_y;
                            hit.m_tile = m_tiles->id(i);
                            selection.add(hit);
                        }
                    }
                    pthread_mutex_unlock(&lineBufferMutex);
                }
            }
        }
    }
}
