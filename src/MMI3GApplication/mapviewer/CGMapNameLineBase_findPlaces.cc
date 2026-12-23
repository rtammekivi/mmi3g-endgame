/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CGNamingTileDataPtrD1Ev=0x0925a654 */
#define MAPNAME_FILE "d_09a00094"
#include "CGMapNameStreetSign.h"
#include "CGMapNameTiles.h"

struct SGMapNamePlaces {
    enum { MaxCount = 3 };

    int count() const { return m_count; }

    unsigned long long m_tiles[MaxCount];
    unsigned short m_shapes[MaxCount];
    int m_elements[MaxCount];
    unsigned m_sizes[MaxCount];
    unsigned m_distances[MaxCount];
    unsigned short m_count;
};

static inline void readLimits(const CGNamingTileDataPtr &tile, int shape, SGMapNameShapeLimits &limits)
{
    tile.geometry()->limits(shape, limits);
}

int CGMapNameLineBase::findPlaces(CGMapNameContext *const view, CGMapNameTileSource *const source, SGMapNamePlaces *const places,
                                  int isMostCentral)
{
    places->m_count = 0;
    places->m_sizes[0] = 0;
    SGMapNameSection *section = m_sections;
    if (!isMostCentral) {
        while (section && places->m_count < SGMapNamePlaces::MaxCount) {
            if (isOverlapping(view->bufferRect(), section->m_from.x(), section->m_from.y(), section->m_to.x(), section->m_to.y())) {
                CGNamingTileDataPtr tile = source->tile(section->m_tile);
                if (tile.isValid()) {
                    unsigned short shape = source->indexOf(section->m_tile, section->m_element, 0);
                    SGMapNameShapeLimits limits;
                    SGMapNameShapeInfo info;
                    tile.geometry()->describe(shape, info);
                    if (isShown(info, view)) {
                        readLimits(tile, shape, limits);
                        if (isOverlapping(view->bufferRect(), limits.m_left, limits.m_top, limits.m_right, limits.m_bottom)) {
                            places->m_tiles[places->m_count] = section->m_tile;
                            places->m_elements[places->m_count] = section->m_element;
                            places->m_shapes[places->m_count] = shape;
                            places->m_count++;
                        }
                    }
                }
            }
            section = section->m_next;
        }
    } else {
        SGMapNamePoint size;
        view->displaySize(size);
        int centerX = size.x() / 2;
        int centerY = size.y() / 2;
        while (section) {
            if (isOverlapping(view->bufferRect(), section->m_from.x(), section->m_from.y(), section->m_to.x(), section->m_to.y())) {
                CGNamingTileDataPtr tile = source->tile(section->m_tile);
                if (tile.isValid()) {
                    unsigned short shape = source->indexOf(section->m_tile, section->m_element, 0);
                    SGMapNameShapeLimits limits;
                    SGMapNameShapeInfo info;
                    tile.geometry()->describe(shape, info);
                    if (isShown(info, view)) {
                        readLimits(tile, shape, limits);
                        if (isOverlapping(view->bufferRect(), limits.m_left, limits.m_top, limits.m_right, limits.m_bottom)) {
                            unsigned width = limits.m_right - limits.m_left;
                            unsigned height = limits.m_bottom - limits.m_top;
                            unsigned distance = 0xffffffff;
                            SGMapNamePoint points[5] = {
                                SGMapNamePoint((limits.m_left + limits.m_right) / 2, (limits.m_top + limits.m_bottom) / 2),
                                SGMapNamePoint(limits.m_right, limits.m_bottom),
                                SGMapNamePoint(limits.m_right, limits.m_top),
                                SGMapNamePoint(limits.m_left, limits.m_top),
                                SGMapNamePoint(limits.m_left, limits.m_bottom),
                            };
                            for (int i = 4; i >= 0; i--) {
                                view->toBuffer(points[i]);
                                int x = points[i].x() - centerX;
                                int y = points[i].y() - centerY;
                                if (x < 0)
                                    x = -x;
                                if (y < 0)
                                    y = -y;
                                if (x > y) {
                                    if ((unsigned)x < distance)
                                        distance = x;
                                } else {
                                    if ((unsigned)y < distance)
                                        distance = y;
                                }
                            }
                            if (height > width)
                                width = height;
                            short position = 0;
                            if (places->m_count == 0) {
                                places->m_sizes[0] = width;
                                places->m_tiles[0] = section->m_tile;
                                places->m_elements[0] = section->m_element;
                                places->m_shapes[0] = shape;
                                places->m_distances[0] = distance;
                                places->m_count = 1;
                            } else {
                                int limit = SGMapNamePlaces::MaxCount - 1;
                                while (position <= limit && position < places->m_count && distance > places->m_distances[position])
                                    position++;
                                if (position <= limit) {
                                    int i = places->m_count - 1;
                                    if (i >= limit)
                                        i = limit - 1;
                                    for (; i >= position; i--) {
                                        places->m_tiles[i + 1] = places->m_tiles[i];
                                        places->m_shapes[i + 1] = places->m_shapes[i];
                                        places->m_elements[i + 1] = places->m_elements[i];
                                        places->m_sizes[i + 1] = places->m_sizes[i];
                                        places->m_distances[i + 1] = places->m_distances[i];
                                    }
                                    places->m_sizes[position] = width;
                                    places->m_distances[position] = distance;
                                    places->m_tiles[position] = section->m_tile;
                                    places->m_elements[position] = section->m_element;
                                    places->m_shapes[position] = shape;
                                    if (places->count() < limit + 1)
                                        places->m_count++;
                                    if (places->m_count > SGMapNamePlaces::MaxCount)
                                        hbAssertFailed(290, mapNameFile);
                                }
                            }
                        }
                    }
                }
            }
            section = section->m_next;
        }
    }
    return places->m_count != 0;
}
